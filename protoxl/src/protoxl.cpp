#include <ap_int.h>
#include <hls_stream.h>
#include <hls_vector.h>
#include <hls_burst_maxi.h>
#include <stdint.h>
#include "serialize.h"

using byte = ap_uint<8>;
using u16 = ap_uint<16>;
using u32 = ap_uint<32>;
using u64 = ap_uint<64>;

// Data Structures
struct FieldRec {
    byte present;
    byte ftype;
    byte varint_type;
    u16 field_num;
    u32 len;
    u64 d0;
    u64 d1;
    bool is_start;
    bool is_end;
    bool is_packed;
    bool is_eos; 
    // Levels to close after this record; consumed by close_expander.
    ap_uint<CLOSE_LEVELS_BITS> close_levels;
};

struct EncodedField {
    byte key_val_buf[20];
    ap_uint<5> key_val_len;
    bool is_len_delim;
    u32 str_len;
    bool is_start;
    bool is_end;
    bool is_eos; 
};

struct CompactMergedData {
    ap_uint<1> present;
    ap_uint<3> ftype; 
    ap_uint<1> is_start;
    ap_uint<1> is_end;
    ap_uint<1> is_len_delim;
    u32 len;                 
    ap_uint<5> key_val_len;   
    ap_uint<160> key_val_buf; 
    hls::vector<byte,16> chunk;
    ap_uint<1> is_eos;
};

struct CompactMergedDataExt {
    ap_uint<1> is_valid;
    CompactMergedData data;
};

struct OutputData {
    bool is_end;
    hls::vector<byte,16> output;
};

// Helper Functions
u32 zigzag32(ap_int<32> val) { return (val << 1) ^ (val >> 31); }
u64 zigzag64(ap_int<64> val) { return (val << 1) ^ (val >> 63); }

static ap_uint<5> get_varint_len(u64 val) {
    #pragma HLS INLINE
    if (val < (1ULL << 7)) return 1;
    if (val < (1ULL << 14)) return 2;
    if (val < (1ULL << 21)) return 3;
    if (val < (1ULL << 28)) return 4;
    if (val < (1ULL << 35)) return 5;
    if (val < (1ULL << 42)) return 6;
    if (val < (1ULL << 49)) return 7;
    if (val < (1ULL << 56)) return 8;
    if (val < (1ULL << 63)) return 9;
    return 10;
}

// Stage 0: PIR Loader
// Reads 64 block flags per 512-bit access, then fetches the run of consecutive
// ready blocks with one 512-bit burst. Data is only requested after its flag is seen.
// Flags and data share one AXI master (HOST[0] allows at most 15 masters), so manual
// bursts are used: the next flag word is requested right behind the data burst and its
// response arrives with the last data beat instead of one host round trip later.
void pir_loader(
    hls::burst_maxi<ap_uint<512>> in,
    hls::burst_maxi<ap_uint<512>> block_flags,
    hls::stream<ap_uint<512>> &beat_stream,
    hls::stream<bool> &blk_ctrl,
    u32 flag_offset,
    u32 iter_beats,
    u32 iter
) {
    u32 word_base = (flag_offset * iter) >> 6;  // flag_offset is a multiple of 64
    u64 iter_base = (u64)iter_beats * iter;
    u32 b = 0;
    bool done = false;

    block_flags.read_request(word_base, 1);

POLL_LOOP:
    while (!done) {
        ap_uint<512> w = block_flags.read();
        ap_uint<6> lane = b & (FLAGS_PER_WORD - 1);

        ap_uint<FLAGS_PER_WORD> ready = 0, last = 0;
    SCAN_LOOP:
        for (int k = 0; k < FLAGS_PER_WORD; k++) {
#pragma HLS UNROLL
            byte s = w.range(8 * k + 7, 8 * k);
            ready[k] = (s == 1);
            last[k] = (s == 2);
        }
        ready >>= lane;
        last >>= lane;

        // n = trailing ones of ready = popcount(lowest_zero - 1)
        ap_uint<FLAGS_PER_WORD> not_ready = ~ready;
        ap_uint<FLAGS_PER_WORD> run_mask = (not_ready & (~not_ready + 1)) - 1;
        ap_uint<7> n = 0;
    COUNT_LOOP:
        for (int k = 0; k < FLAGS_PER_WORD; k++) {
#pragma HLS UNROLL
            n += run_mask[k];
        }
        bool eos = (n < FLAGS_PER_WORD) && last[n];

        u32 total = (u32)n * BEATS_PER_BLK;
        if (n > 0) in.read_request(iter_base + (u64)b * BEATS_PER_BLK, total);
        b += n;
        if (!eos) block_flags.read_request(word_base + (b >> 6), 1);

    FETCH_LOOP:
        for (u32 j = 0; j < total; j++) {
#pragma HLS PIPELINE II=1
            if ((j & (BEATS_PER_BLK - 1)) == 0) blk_ctrl.write(false);
            beat_stream.write(in.read());
        }

        if (eos) {
            blk_ctrl.write(true);
            done = true;
        }
    }
}

// Stage 1: Read Block
// Splits each 512-bit beat into four 16-byte PIR fields (one field per cycle).
void pir_reader(
    hls::stream<ap_uint<512>> &beat_stream,
    hls::stream<bool> &blk_ctrl,
    hls::stream<FieldRec> &rec_stream,
    hls::stream<hls::vector<byte,16>> &len_stream_re
) {
    hls::vector<byte,16> tmp_vec16;
    u32 count = 0;
    ap_uint<2> state = 0;
    ap_uint<CLOSE_LEVELS_BITS> pending_close = 0;
    FieldRec fr1;

    bool status_eos = false;

    while ( !status_eos ) {

        status_eos = blk_ctrl.read();

        if( status_eos ) {
            FieldRec dummy_fr;
            dummy_fr.present = 0;
            dummy_fr.close_levels = 0;
            dummy_fr.is_eos = true; 
            hls::vector<byte,16> dummy_vec;
            for(int k=0; k<16; k++) dummy_vec[k] = 0;

            rec_stream.write(dummy_fr);
            len_stream_re.write(dummy_vec);
        }
        else {

        ap_uint<512> beat = 0;

        READ_LOOP:
        for (u32 i = 0; i < FIELDS_PER_BLK; ++i) {
#pragma HLS PIPELINE II=1

            if ((i & (FIELDS_PER_BEAT - 1)) == 0) beat = beat_stream.read();
            else beat >>= 128;

            byte buf16[16];
#pragma HLS ARRAY_PARTITION variable=buf16 complete

            for (int j = 0; j < 16; j++) {
#pragma HLS UNROLL
                buf16[j] = beat.range(8 * j + 7, 8 * j);
            }

            u32 header = (u32)buf16[0] | ((u32)buf16[1] << 8) | ((u32)buf16[2] << 16) | ((u32)buf16[3] << 24);

            fr1.present     = (byte)(header & 0x01);
            fr1.ftype       = (byte)((header >> 1) & 0x07);
            fr1.varint_type = (byte)((header >> 4) & 0x0F);
            fr1.field_num   = (u16)((header >> 8) & 0xFFFF);
            fr1.is_start    = (bool)((header >> 24) & 0x01);
            fr1.is_end      = (bool)((header >> 25) & 0x01);
            fr1.is_packed   = (bool)((header >> 26) & 0x01);	
            fr1.close_levels = (ap_uint<CLOSE_LEVELS_BITS>)((header >> CLOSE_LEVELS_SHIFT) & MAX_CLOSE_LEVELS);
            fr1.is_eos      = false;

            fr1.len = ((u32)buf16[4]) | ((u32)buf16[5] << 8) | ((u32)buf16[6] << 16) | ((u32)buf16[7] << 24);
            fr1.d0 = ((u32)buf16[8])  | ((u32)buf16[9] << 8)  | ((u32)buf16[10] << 16) | ((u32)buf16[11] << 24);
            fr1.d1 = ((u32)buf16[12]) | ((u32)buf16[13] << 8) | ((u32)buf16[14] << 16) | ((u32)buf16[15] << 24);
            
            if (fr1.present == 1 && fr1.is_start == false && fr1.is_end == false) {
                if ((fr1.ftype == 0 || fr1.ftype == 1 || fr1.ftype == 5) && fr1.d0 == 0 && fr1.d1 == 0) {
                    fr1.present = 0;
                }
            }

            switch (state) {
                case 0: { 
                    for (int k = 0; k < 16; k++) {
#pragma HLS UNROLL
                        tmp_vec16[k] = 0;
                    }
                    if (fr1.present == 0) state = 0;
                    else if (fr1.ftype == 2 && fr1.len > 0) { state = 1; count = (fr1.len + 15) >> 4; } 
                    else if (fr1.is_packed && fr1.len > 0) { state = 1; count = (fr1.len + 1) >> 1; } 
                    else state = 0; 
                    // a close on a len-delimited field fires after its payload run
                    if (state == 1) { pending_close = fr1.close_levels; fr1.close_levels = 0; }
                    break;
                }
                case 1: { 
                    fr1.present = 0; fr1.ftype = 0; fr1.is_start = false; fr1.is_end = false;
                    fr1.is_packed = false; fr1.field_num = 0; fr1.len = 0; 
                    fr1.close_levels = 0;
                    for (int k = 0; k < 16; k++) {
#pragma HLS UNROLL
                        tmp_vec16[k] = buf16[k];
                    }
                    count--;
                    if (count == 0) { state = 0; fr1.close_levels = pending_close; pending_close = 0; }
                    else state = 1;
                    break;
                }
                case 2: break; 
            }

            rec_stream.write(fr1);
            len_stream_re.write(tmp_vec16);
        }

        } // else
    }
}

// Remove END PIR 
void close_expander(
    hls::stream<FieldRec> &in_rec,
    hls::stream<hls::vector<byte,16>> &in_len,
    hls::stream<FieldRec> &out_rec,
    hls::stream<hls::vector<byte,16>> &out_len
) {
    ap_uint<CLOSE_LEVELS_BITS> pending = 0;

EXPAND_LOOP:
    while (true) {
#pragma HLS PIPELINE II=1
        if (pending > 0) {
            FieldRec fe;
            fe.present     = 1;
            fe.ftype       = 2;
            fe.varint_type = 0;
            fe.field_num   = 0;
            fe.len         = 0;
            fe.d0          = 0;
            fe.d1          = 0;
            fe.is_start    = false;
            fe.is_end      = true;
            fe.is_packed   = false;
            fe.is_eos      = false;
            fe.close_levels = 0;

            hls::vector<byte,16> zero_vec;
            for (int k = 0; k < 16; k++) {
#pragma HLS UNROLL
                zero_vec[k] = 0;
            }

            out_rec.write(fe);
            out_len.write(zero_vec);
            pending--;
        }
        else {
            FieldRec fr = in_rec.read();
            hls::vector<byte,16> chunk = in_len.read();

            pending = fr.close_levels;
            fr.close_levels = 0;

            out_rec.write(fr);
            out_len.write(chunk);

            if (fr.is_eos) break;
        }
    }
}

// Stage 2: Encode Logic
EncodedField encode_field(FieldRec fr) {
    #pragma HLS INLINE 
    EncodedField ef;
    u32 wire_type = 0;
    u64 key = 0;
    u64 val_raw = 0;
    bool is_len_delim = false;
    bool is_fixed = false;

    bool is_packed_chunk = (fr.ftype == 8); 
    bool is_dual = (fr.len == 2);
    bool is_fixed32 = (is_packed_chunk && fr.varint_type == 7);
    bool is_fixed64 = (is_packed_chunk && fr.varint_type == 8);

    if (is_packed_chunk) {
        key = fr.d0;       
        val_raw = fr.d1;   
        is_fixed = is_fixed32 || is_fixed64;
    } 
    else {
        if (fr.is_start)         wire_type = 2;
        else if (fr.ftype == 2)  wire_type = 2;
        else if (fr.ftype == 1)  wire_type = 1;
        else if (fr.ftype == 5)  wire_type = 5;
        else                     wire_type = 0;

        key = ((u64)fr.field_num << 3) | wire_type;
        is_len_delim = (wire_type == 2);
        is_fixed     = (wire_type == 1 || wire_type == 5);
        
        if (fr.is_start) val_raw = 0; 
        else if (is_len_delim) val_raw = (u64)fr.len;
        else if (wire_type == 0) { 
            u64 value64 = (((u64)fr.d1) << 32) | (u64)fr.d0;
            if (fr.varint_type == 2) { 
                 ap_int<32> val32 = (ap_int<32>)fr.d0;
                 if (val32 < 0) val_raw = (u64)((ap_int<64>)val32); 
                 else val_raw = (u64)val32;
            }
            else if (fr.varint_type == 4) val_raw = zigzag32((ap_int<32>)value64);
            else if (fr.varint_type == 5) val_raw = zigzag64((ap_int<64>)value64);
            else val_raw = value64;
        } 
        else if (wire_type == 1) val_raw = (((u64)fr.d1) << 32) | fr.d0;
        else if (wire_type == 5) val_raw = fr.d0;
    }
   
    ap_uint<5> key_len = 0;
    ap_uint<5> val_len = 0;

    if (is_packed_chunk) {
        if (is_fixed32) { key_len = 4; val_len = is_dual ? 4 : 0; } 
        else if (is_fixed64) { key_len = 8; val_len = is_dual ? 8 : 0; } 
        else { key_len = get_varint_len(key); val_len = is_dual ? get_varint_len(val_raw) : ap_uint<5>(0); }
    } else {
        key_len = get_varint_len(key);
        if (fr.is_start) val_len = 0; 
        else if (is_fixed) val_len = (wire_type == 1) ? 8 : 4;
        else val_len = get_varint_len(val_raw);
    }
    
    ap_uint<5> total_len = key_len + val_len;

    ap_uint<80> key_encoded = 0; 
    if (is_packed_chunk && is_fixed) {
        for (int i = 0; i < 8; i++) {
            #pragma HLS UNROLL
            if (i < key_len) key_encoded.range(i*8 + 7, i*8) = (key >> (i * 8)) & 0xFF;
        }
    } else {
        for (int i = 0; i < 10; i++) {
            #pragma HLS UNROLL
            if (i < key_len) {
                ap_uint<7> chunk = (key >> (i * 7)) & 0x7F;
                bool is_last = (i == key_len - 1);
                key_encoded.range(i*8 + 7, i*8) = chunk | (is_last ? 0 : 0x80);
            }
        }
    }

    ap_uint<80> val_encoded = 0;
    bool do_encode_val = is_packed_chunk ? is_dual : (!fr.is_start);
    
    if (do_encode_val) { 
        if (is_fixed) {
            for (int i = 0; i < 8; i++) {
                #pragma HLS UNROLL
                if (i < val_len) val_encoded.range(i*8 + 7, i*8) = (val_raw >> (i * 8)) & 0xFF;
            }
        } else {
            for (int i = 0; i < 10; i++) {
                #pragma HLS UNROLL
                if (i < val_len) {
                    ap_uint<7> chunk = (val_raw >> (i * 7)) & 0x7F;
                    bool is_last = (i == val_len - 1);
                    val_encoded.range(i*8 + 7, i*8) = chunk | (is_last ? 0 : 0x80);
                }
            }
        }
    }

    ap_uint<160> buffer = key_encoded;
    ap_uint<160> val_shifted = (ap_uint<160>)val_encoded; 
    val_shifted = val_shifted << (key_len * 8); 
    buffer |= val_shifted;

    for (int i = 0; i < 20; i++) {
        #pragma HLS UNROLL
        ef.key_val_buf[i] = buffer.range(i*8 + 7, i*8);
    }

    ef.key_val_len  = total_len;
    ef.is_len_delim = is_len_delim; 
    ef.str_len      = (is_packed_chunk || fr.is_start) ? (u32)0 : (u32)fr.len; 
    ef.is_start     = is_packed_chunk ? false : fr.is_start;
    ef.is_end       = is_packed_chunk ? false : fr.is_end;
    ef.is_eos       = false;

    return ef;
}

// Stage 2: Encode Block Wrapper
void encode_block_wrapper(
    hls::stream<FieldRec> &rec_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<FieldRec> &pass_stream,
    hls::stream<hls::vector<byte,16>> &len_stream_in,  
    hls::stream<hls::vector<byte,16>> &len_stream_out
) {
    u32 packed_elements_left = 0;
    byte packed_varint_type = 0;
    
    ENCODE_LOOP:
    while (true) {
    #pragma HLS PIPELINE II=1 style=stp
        FieldRec fr = rec_stream.read();
        hls::vector<byte,16> payload = len_stream_in.read();
        
        if (fr.is_eos) {
            EncodedField ef_dummy; 
            ef_dummy.is_eos = true;
            for(int i=0; i<20; i++) ef_dummy.key_val_buf[i] = 0;
            encoded_stream.write(ef_dummy);
            pass_stream.write(fr);
            len_stream_out.write(payload);
            break; 
        }

        EncodedField ef;

        if (fr.present == 1 && fr.is_start == 1 && fr.is_packed) {	
            packed_elements_left = fr.len;
            if (fr.ftype == 1) packed_varint_type = 8;
            else if (fr.ftype == 5) packed_varint_type = 7;
            else packed_varint_type = fr.varint_type;
            
            fr.ftype = 2;
            ef = encode_field(fr);
        }
        else if (packed_elements_left > 0) {
            bool is_dual = (packed_elements_left >= 2);
            u64 val_A = ((u64)payload[0]) | ((u64)payload[1]<<8) | ((u64)payload[2]<<16) | ((u64)payload[3]<<24) |
                        ((u64)payload[4]<<32) | ((u64)payload[5]<<40) | ((u64)payload[6]<<48) | ((u64)payload[7]<<56);
            u64 val_B = 0;
            if (is_dual) {
                val_B = ((u64)payload[8]) | ((u64)payload[9]<<8) | ((u64)payload[10]<<16) | ((u64)payload[11]<<24) |
                        ((u64)payload[12]<<32) | ((u64)payload[13]<<40) | ((u64)payload[14]<<48) | ((u64)payload[15]<<56);
            }

            if (packed_varint_type == 4) { 
                val_A = zigzag32((ap_int<32>)val_A);
                if (is_dual) val_B = zigzag32((ap_int<32>)val_B);
            } else if (packed_varint_type == 5) { 
                val_A = zigzag64((ap_int<64>)val_A);
                if (is_dual) val_B = zigzag64((ap_int<64>)val_B);
            } else if (packed_varint_type == 2) { 
                ap_int<32> a32 = (ap_int<32>)val_A;
                val_A = (a32 < 0) ? (u64)((ap_int<64>)a32) : (u64)a32;
                if (is_dual) {
                    ap_int<32> b32 = (ap_int<32>)val_B;
                    val_B = (b32 < 0) ? (u64)((ap_int<64>)b32) : (u64)b32;
                }
            }

            fr.ftype = 8; 
            fr.varint_type = packed_varint_type;
            fr.len = is_dual ? 2 : 1;
            fr.d0 = val_A; fr.d1 = val_B;

            ef = encode_field(fr);

            fr.present = 1; fr.ftype = 0; fr.is_start = false; fr.is_end = false;
            packed_elements_left -= (is_dual ? 2 : 1);
        }
        else if (fr.present == 0) {
            ef.key_val_len = 0; ef.str_len = 0; 
            ef.is_len_delim = false; ef.is_start = false; ef.is_end = false; ef.is_eos = false;
            for(int i=0; i<20; i++) { 
                #pragma HLS UNROLL 
                ef.key_val_buf[i] = 0; 
            }
        } 
        else {
            ef = encode_field(fr);
        }
       
        encoded_stream.write(ef);
        pass_stream.write(fr);
        len_stream_out.write(payload);
    }
}

// Stage 3-1: Stack Process
void length_resolver(
    hls::stream<FieldRec> &pass_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<hls::vector<byte,16>> &len_stream, 
    hls::stream<CompactMergedData> &merged_stream,
    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT]
) {
#pragma HLS INLINE off

    sublen_type size_accum_stack[MAX_STACK_DEPTH]; 
    ap_uint<5> key_len_stack[MAX_STACK_DEPTH];     
#pragma HLS ARRAY_PARTITION variable=size_accum_stack complete
#pragma HLS ARRAY_PARTITION variable=key_len_stack complete

    ap_uint<4> stack_ptr = 0;
    sublen_type running_accum = 0; 

PROCESS_LOOP:
    while (true) {
#pragma HLS PIPELINE II=1

        FieldRec in_fr = pass_stream.read();
        EncodedField in_ef = encoded_stream.read();
        hls::vector<byte,16> in_chunk = len_stream.read();

        CompactMergedData cm_data;
        cm_data.present      = (ap_uint<1>)in_fr.present;
        cm_data.ftype        = (ap_uint<3>)in_fr.ftype;
        cm_data.is_start     = (ap_uint<1>)in_ef.is_start;
        cm_data.is_end       = (ap_uint<1>)in_ef.is_end;
        cm_data.is_len_delim = (ap_uint<1>)in_ef.is_len_delim;
        cm_data.len          = in_fr.len;
        cm_data.key_val_len  = in_ef.key_val_len;
        cm_data.chunk        = in_chunk;
        cm_data.is_eos       = (ap_uint<1>)in_fr.is_eos;

        ap_uint<160> buf_flat = 0;
        for(int b=0; b<20; b++) {
            #pragma HLS UNROLL
            buf_flat.range(b*8+7, b*8) = in_ef.key_val_buf[b];
        }
        cm_data.key_val_buf = buf_flat;

        merged_stream.write(cm_data);
   
        if (in_fr.is_eos) break;

        if (in_fr.present == 0 && !in_ef.is_end) continue;

        sublen_type current_item_size = in_ef.key_val_len;
        if (in_ef.is_len_delim && !in_ef.is_start) {
            current_item_size += (u32)in_fr.len; 
        }

        if (in_ef.is_start) {
            if (stack_ptr < MAX_STACK_DEPTH - 1) {
                size_accum_stack[stack_ptr] = running_accum;
                stack_ptr++;
                key_len_stack[stack_ptr] = in_ef.key_val_len;
                running_accum = 0; 
            }
        } 
        else if (in_ef.is_end) {
            if (stack_ptr > 0) {
                sublen_type nested_payload_size = running_accum;
                sublen_type my_key_len = key_len_stack[stack_ptr];

                STACK_PROCESS_SWITCH(stack_ptr, nested_payload_size, len_streams)

                stack_ptr--;
                sublen_type my_varint_len = get_varint_len(nested_payload_size);
                sublen_type total_nested_size = my_key_len + my_varint_len + nested_payload_size;
                running_accum = size_accum_stack[stack_ptr] + total_nested_size;
            }
        } 
        else {
            running_accum += current_item_size;
        }
    }
}

// Stage 3-1: Internal Write FIFO

void int_wfifo(
	hls::stream<CompactMergedData> & int_wstream,
	hls::stream<CompactMergedData> & int_stream,
	hls::stream<ap_uint<1>> & type_stream,
	hls::stream<CompactMergedDataExt> & ext_wstream,
	hls::stream<ap_uint<1>> & ext_wfifo_done
){
	ap_uint<2> state = 0;
	//0: int_fifo, 1: ext_fifo, 2: ext_fifo_zero_padding
	bool stream_data_valid = false;
	CompactMergedData stream_data;
	bool int_stream_full = false;
	ap_uint<LEFBL> ext_num = 0;

	bool eos_seen = false;
	bool loop_done = false;

INT_WFIFO_LOOP:
	while(loop_done== false){
#pragma HLS PIPELINE II=1
		
		if( state == 2 || (state == 1 && stream_data_valid == true ) ){
			if( stream_data_valid == true && stream_data.is_eos == true ){
				eos_seen = true;
			}

			CompactMergedDataExt stream_data_ext;
			stream_data_ext.data = stream_data;
			if( state == 1 && stream_data_valid == true ){
				stream_data_ext.is_valid = 1;
				type_stream.write(1);
				stream_data_valid = false;
			}
			else{ // state == 2, or state == 1 without valid data
				stream_data_ext.is_valid = 0;
			}
			ext_wstream.write(stream_data_ext);
			ext_num++;

			if( ext_num == EXT_FIFO_BURSTLEN ){
				ext_num = 0;
				state = 0;
			}
			else if( stream_data.is_end == true || stream_data.is_eos == true ){
				state = 2;
			}
		}
		//nothing happends when state == 1 && stream_data_valid == false
		else if( state == 0 ){
			if( eos_seen == true || ( stream_data_valid == true && stream_data.is_eos == true ) ){
				if( stream_data_valid == true ){
					// forwarding end-of-stream record if not already done so
					int_stream.write(stream_data); 
					type_stream.write(0);
				}
				loop_done = true;
			}
			else if( int_stream_full == true && stream_data_valid == true ){
				ext_wfifo_done.write(0);
				state = 1;
			}
			else if( stream_data_valid == true ){
				int_stream.write(stream_data);
				type_stream.write(0);
				stream_data_valid = false;
			}
		}

		if( stream_data_valid == false && eos_seen == false ){
			bool read_success = int_wstream.read_nb(stream_data);
			if( read_success == true ){
				stream_data_valid = true;
			}
		}

		if( int_stream.full() ){
			int_stream_full = true;
		}
		else{
			int_stream_full = false;
		}
	}
	ext_wfifo_done.write(1);
}

// Stage 3-1: Internal Read FIFO

void int_rfifo(
	hls::stream<CompactMergedData> & int_rstream,
	hls::stream<CompactMergedData> & int_stream,
	hls::stream<ap_uint<1>> & type_stream,
	hls::stream<CompactMergedData> & ext_rstream
){
	bool loop_done = false;

INT_RFIFO_LOOP:
	while(loop_done == false){
#pragma HLS pipeline II=1
		if( !type_stream.empty() ){
			ap_uint<1> type = type_stream.read();
			CompactMergedData stream_data;

			if( type == 0 ){
				stream_data = int_stream.read();
			}
			else{
				stream_data = ext_rstream.read();
			}
			int_rstream.write(stream_data);
			// EOS is forwarded downstream too

			if( stream_data.is_eos == 1 ){
				loop_done = true;
			}
		}
	}
}

// Stage 3-1: External Write FIFO

void ext_wfifo(
	ap_uint<512>* ext_write,
	hls::stream<CompactMergedDataExt> & ext_wstream,
	hls::stream<ap_uint<LEFBL>> & ext_len,
	hls::stream<ap_uint<1>> & ext_wfifo_done
){
	ap_uint<LEFBN> wptr = 0;

	bool loop_done = false;
	while(loop_done == false){
		ap_uint<1> loop_done_temp = false;
		bool loop_done_valid = ext_wfifo_done.read_nb(loop_done_temp);
		if( loop_done_valid == true ){
			if( loop_done_temp == 1 ){
				loop_done = true;
			}
			else{
				ap_uint<LEFBL> valid_num = 0;
EXT_WFIFO_LOOP:
				for( int i = 0; i < EXT_FIFO_BURSTLEN; i++ ){
#pragma HLS pipeline II=1
					CompactMergedDataExt stream_data = ext_wstream.read();

					ap_uint<512> ext_data = (
						ap_uint<180>(0),       // Zero-padding
						stream_data.data.is_eos,        // 1 bit
						// 16*8 = 128 bits
						stream_data.data.chunk[15], stream_data.data.chunk[14], stream_data.data.chunk[13], stream_data.data.chunk[12],
						stream_data.data.chunk[11], stream_data.data.chunk[10], stream_data.data.chunk[9],  stream_data.data.chunk[8],
						stream_data.data.chunk[7],  stream_data.data.chunk[6],  stream_data.data.chunk[5],  stream_data.data.chunk[4],
						stream_data.data.chunk[3],  stream_data.data.chunk[2],  stream_data.data.chunk[1],  stream_data.data.chunk[0],
						stream_data.data.key_val_buf,   // 160 bits
						stream_data.data.key_val_len,   // 4 bits
						stream_data.data.len,           // 32 bits
						stream_data.data.is_len_delim,  // 1 bit
						stream_data.data.is_end,        // 1 bit
						stream_data.data.is_start,      // 1 bit
						stream_data.data.ftype,         // 3 bits
						stream_data.data.present        // 1 bit
					);
					ext_write[EXT_FIFO_BURSTLEN*wptr+i] = ext_data;

					if( stream_data.is_valid == 1 ){
						valid_num++;
					}
				}
				ext_len.write(valid_num);
				wptr++;
			}
		}
	}
	ext_len.write(0); //loop_done
}

// Stage 3-1: External Read FIFO

void ext_rfifo(
	ap_uint<512>* ext_read,
	hls::stream<CompactMergedData> & ext_rstream,
	hls::stream<ap_uint<LEFBL>> & ext_len
){
	ap_uint<LEFBN> rptr = 0;

	bool loop_done = false;
	while(loop_done == false){
		ap_uint<LEFBL> valid_num;
		bool ext_len_valid = ext_len.read_nb(valid_num);
		if( ext_len_valid == true ){
			if( valid_num == 0 ){
				loop_done = true;
			}
			else{
EXT_RFIFO_LOOP:
				for( int i = 0; i < EXT_FIFO_BURSTLEN; i++ ){
#pragma HLS pipeline II=1
					ap_uint<512> ext_data = ext_read[EXT_FIFO_BURSTLEN*rptr+i];

					CompactMergedData stream_data;
					stream_data.present      = ext_data(0, 0);
					stream_data.ftype        = ext_data(3, 1);
					stream_data.is_start     = ext_data(4, 4);
					stream_data.is_end       = ext_data(5, 5);
					stream_data.is_len_delim = ext_data(6, 6);
					stream_data.len          = ext_data(38, 7);
					stream_data.key_val_len  = ext_data(43, 39);
					stream_data.key_val_buf  = ext_data(203, 44);
					stream_data.chunk[0]     = ext_data(211, 204);
					stream_data.chunk[1]     = ext_data(219, 212);
					stream_data.chunk[2]     = ext_data(227, 220);
					stream_data.chunk[3]     = ext_data(235, 228);
					stream_data.chunk[4]     = ext_data(243, 236);
					stream_data.chunk[5]     = ext_data(251, 244);
					stream_data.chunk[6]     = ext_data(259, 252);
					stream_data.chunk[7]     = ext_data(267, 260);
					stream_data.chunk[8]     = ext_data(275, 268);
					stream_data.chunk[9]     = ext_data(283, 276);
					stream_data.chunk[10]    = ext_data(291, 284);
					stream_data.chunk[11]    = ext_data(299, 292);
					stream_data.chunk[12]    = ext_data(307, 300);
					stream_data.chunk[13]    = ext_data(315, 308);
					stream_data.chunk[14]    = ext_data(323, 316);
					stream_data.chunk[15]    = ext_data(331, 324);
					stream_data.is_eos       = ext_data(332, 332);

					if( i < valid_num ){
						ext_rstream.write(stream_data);
					}
				}
				rptr++;
			}
		}
	}
}

// Stage 3-2: Stack Flush
void length_injector(
    hls::stream<CompactMergedData> &merged_stream,
    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT],
    hls::stream<FieldRec> &out_fr_stream,
    hls::stream<EncodedField> &out_ef_stream,
    hls::stream<hls::vector<byte,16>> &out_len_stream
) {
#pragma HLS INLINE off 

    ap_uint<4> stack_ptr = 0;

FLUSH_LOOP:
    while (true) {
#pragma HLS PIPELINE II=1

        CompactMergedData cm_data = merged_stream.read();
        
        FieldRec fr;
        EncodedField ef;
        hls::vector<byte,16> chunk = cm_data.chunk;

        fr.is_eos = cm_data.is_eos;
        if (fr.is_eos) {
            ef.is_eos = true;
            out_fr_stream.write(fr);
            out_ef_stream.write(ef);
            out_len_stream.write(chunk);
            break; 
        }

        fr.present   = (byte)cm_data.present;
        fr.ftype     = (byte)cm_data.ftype;
        fr.is_start  = (bool)cm_data.is_start;
        fr.is_end    = (bool)cm_data.is_end;
        fr.len       = cm_data.len;
        fr.d0 = 0; fr.d1 = 0; fr.field_num = 0; fr.varint_type = 0;

        ef.is_start     = (bool)cm_data.is_start;
        ef.is_end       = (bool)cm_data.is_end;
        ef.is_len_delim = (bool)cm_data.is_len_delim;
        ef.key_val_len  = cm_data.key_val_len;
        ef.is_eos       = false;
        
        for (int b = 0; b < 20; b++) {
            #pragma HLS UNROLL
            ef.key_val_buf[b] = cm_data.key_val_buf.range(b*8+7, b*8);
        }

        if (ef.is_start) {
            if (stack_ptr < MAX_STACK_DEPTH - 1) {
                stack_ptr++;
                sublen_type real_len;
                
                STACK_FLUSH_SWITCH(stack_ptr, real_len, len_streams)
                
                int key_len = ef.key_val_len;
                int new_val_len = get_varint_len(real_len);

                ap_uint<160> key_buf_raw = 0;
                for (int b = 0; b < 20; b++) { 
#pragma HLS UNROLL
                    key_buf_raw.range(b*8+7, b*8) = ef.key_val_buf[b];
                }
                ap_uint<80> key_part = key_buf_raw.range(key_len*8-1, 0);

                ap_uint<80> len_part = 0;
                for (int v = 0; v < 10; v++) { 
#pragma HLS UNROLL
                    ap_uint<7> c = (real_len >> (v * 7)) & 0x7F;
                    bool is_last = (v == new_val_len - 1);
                    byte byte_val = (v < new_val_len) ? (byte)(c | (is_last ? 0 : 0x80)) : (byte)0;
                    len_part.range(v*8+7, v*8) = byte_val;
                }

                ap_uint<160> new_buf = key_part | ((ap_uint<160>)len_part << (key_len * 8));

                for (int b = 0; b < 20; b++) { 
#pragma HLS UNROLL
                    ef.key_val_buf[b] = new_buf.range(b*8+7, b*8);
                }
                ef.key_val_len = key_len + new_val_len;
                ef.str_len = (u32)real_len;
            }
        }
        else if (ef.is_end) {
            if (stack_ptr > 0) stack_ptr--;
        }

        out_fr_stream.write(fr);
        out_ef_stream.write(ef);
        out_len_stream.write(chunk);
    }
}

// Stage 4: Merge Block
void output_packer(
    hls::stream<FieldRec> &fr_stream,
    hls::stream<EncodedField> &ef_stream,
    hls::stream<hls::vector<byte,16>> &len_stream, 
    hls::stream<OutputData> & output_stream
) {
    ap_uint<320> shift_buffer = 0; 
    u32 byte_count = 0;
    hls::vector<byte,16> out_vec_local;
    ap_uint<1> state = 0;
    u32 remaining_len = 0; 

    // Placeholder
    {
        OutputData data;
        data.is_end = false;
        for (int k = 0; k < 16; k++) data.output[k] = 0;
        output_stream.write(data);
    }
    u32 blk_count_total = 1;

MERGE_LOOP:
    while (true) {
#pragma HLS PIPELINE II=1 style=stp

        FieldRec fr = fr_stream.read();
        EncodedField ef = ef_stream.read();
        hls::vector<byte,16> chunk = len_stream.read();
        
        if (fr.is_eos) {
            if (byte_count > 0) {
                 ap_uint<128> out_bits = shift_buffer.range(127, 0);
                 for (int k = 0; k < 16; k++) out_vec_local[k] = out_bits.range(k*8+7, k*8);
                 OutputData data; data.is_end = false; data.output = out_vec_local;
                 output_stream.write(data);
                 blk_count_total++;
            }

            
            u32 pad_blocks = WRITE_BURSTLEN - (blk_count_total % WRITE_BURSTLEN);
            for (u32 i = 0; i < pad_blocks; i++) {
                OutputData pad;
                pad.is_end = true; 
                for(int k = 0; k < 16; k++) pad.output[k] = 0;
                output_stream.write(pad);
            }
            break;
        }

        ap_uint<320> shift_buffer_temp = shift_buffer;

        if (state != 0 || !fr.is_end) {                
            switch(state) {
                case 0: { 
                    for (int j = 0; j < 40; j++) {
                        if (byte_count <= j && j < byte_count + 20) {
                            shift_buffer_temp.range(j*8 + 7, j*8) = ef.key_val_buf[j - byte_count];
                        }
                        else {
                            shift_buffer_temp.range(j*8 + 7, j*8) = shift_buffer.range(j*8 + 7, j*8);
                        }
                    }

                    byte_count += ef.key_val_len;
            
                    if (fr.is_start || fr.present == 0 || fr.ftype == 0) state = 0; 
                    else if (fr.ftype == 2 && fr.len > 0) { state = 1; remaining_len = fr.len; } 
                    else state = 0;
                    break;
                }
                default: { 
                    for (int j = 0; j < 40; j++) {
                        if (byte_count <= j && j < byte_count + 16) {
                            shift_buffer_temp.range(j*8 + 7, j*8) = chunk[j - byte_count];
                        }
                        else {
                            shift_buffer_temp.range(j*8 + 7, j*8) = shift_buffer.range(j*8 + 7, j*8);
                        }
                    }
                   
                    if (remaining_len > 16) { byte_count += 16; remaining_len -= 16; state = 1; }
                    else { byte_count += remaining_len; remaining_len = 0; state = 0; }
                    break;
                }
            }
        }

        if (byte_count >= 16) {
            shift_buffer.range(319, 192) = 0;                           
            shift_buffer.range(191, 0) = shift_buffer_temp.range(319, 128);
        }
        else shift_buffer = shift_buffer_temp;
        
        if (byte_count >= 16) {
            ap_uint<128> out_bits = shift_buffer_temp.range(127, 0); 
            for (int k = 0; k < 16; k++) out_vec_local[k] = out_bits.range(k*8+7, k*8);
        
            OutputData data;
            data.is_end = false;
            data.output = out_vec_local;
            output_stream.write(data);
            blk_count_total++;
            byte_count -= 16;
        } 
    }
}

// Stage 5: Output Memory Write
void wire_format_writer(
    hls::stream<OutputData> & output_stream,
    hls::vector<byte,16>* out_array
) {
    bool loop_end = false;
    int burst_num = 0;
    int valid_num = 0;

    while (loop_end == false) {
OUTPUT_WRITE_LOOP:
        for (u32 i = 0; i < WRITE_BURSTLEN; i++) {
#pragma HLS pipeline II = 1
            OutputData data = output_stream.read();
            out_array[burst_num*WRITE_BURSTLEN + i] = data.output;
            if (data.is_end == false) valid_num++;
            else loop_end = true; 
        }
        burst_num++;
    }

    {
        hls::vector<byte,16> data;
        u32 length_val = valid_num - 1;
        
        data[0] = length_val.range(7, 0);
        data[1] = length_val.range(15, 8);
        data[2] = length_val.range(23, 16);
        data[3] = length_val.range(31, 24);

        for (int k = 4; k < 16; k++) data[k] = 0;
        out_array[0] = data;
    }
}

// Single PE dataflow pipeline
void serialize_single_iter(
    hls::burst_maxi<ap_uint<512>> in_array,  
    hls::vector<byte,16>* out_array, 
    ap_uint<512>* ext_read,
    ap_uint<512>* ext_write,
    hls::burst_maxi<ap_uint<512>> block_flags,  
    u32 flag_offset,
    u32 iter_beats,
	u32 iter
) {
#pragma HLS INLINE off
#pragma HLS DATAFLOW

    hls::stream<ap_uint<512>> beat_stream("beat_stream");
#pragma HLS STREAM variable=beat_stream depth=PIR_BEAT_DEPTH
    hls::stream<bool> blk_ctrl("blk_ctrl");
#pragma HLS STREAM variable=blk_ctrl depth=PIR_CTRL_DEPTH

      hls::stream<FieldRec> rec_stream("rec_stream");
#pragma HLS STREAM variable=rec_stream depth=REC_STREAM_DEPTH
    hls::stream<hls::vector<byte,16>> len_stream_read("len_stream_read");
#pragma HLS STREAM variable=len_stream_read depth=REC_STREAM_DEPTH

    hls::stream<FieldRec> rec_stream_x("rec_stream_x");
#pragma HLS STREAM variable=rec_stream_x depth=REC_STREAM_DEPTH
    hls::stream<hls::vector<byte,16>> len_stream_x("len_stream_x");
#pragma HLS STREAM variable=len_stream_x depth=REC_STREAM_DEPTH

    hls::stream<FieldRec> pass_stream("pass_stream");
#pragma HLS STREAM variable=pass_stream depth=PASS_STREAM_DEPTH
    hls::stream<EncodedField> enc_stream("enc_stream");
#pragma HLS STREAM variable=enc_stream depth=ENC_STREAM_DEPTH
    hls::stream<hls::vector<byte,16>> len_stream_enc("len_stream_enc"); 
#pragma HLS STREAM variable=len_stream_enc depth=ENC_STREAM_DEPTH

    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT];
#pragma HLS STREAM variable=len_streams depth=LEN_STREAMS_DEPTH

    hls::stream<CompactMergedData> int_stream;
#pragma HLS STREAM variable=int_stream depth=MAX_SUBBUF_SIZE
#pragma HLS bind_storage variable=int_stream type=fifo impl=uram
    hls::stream<ap_uint<1>> type_stream;
#pragma HLS STREAM variable=type_stream depth=EXT_FIFO_SIZE
    hls::stream<ap_uint<1>> ext_wfifo_done;
#pragma HLS STREAM variable=ext_wfifo_done depth=2
    hls::stream<CompactMergedData> int_wstream;
#pragma HLS STREAM variable=int_wstream depth=8
    hls::stream<CompactMergedData> int_rstream;
#pragma HLS STREAM variable=int_rstream depth=8
    hls::stream<CompactMergedDataExt> ext_wstream;
#pragma HLS STREAM variable=ext_wstream depth=8
    hls::stream<CompactMergedData> ext_rstream;
#pragma HLS STREAM variable=ext_rstream depth=8
    hls::stream<ap_uint<LEFBL>> ext_len;
#pragma HLS STREAM variable=ext_len depth=EXT_FIFO_LEN_DEPTH

    hls::stream<FieldRec> fr_final("fr_final");
#pragma HLS STREAM variable=fr_final depth=2
    hls::stream<EncodedField> ef_final("ef_final");
#pragma HLS STREAM variable=ef_final depth=2
    hls::stream<hls::vector<byte,16>> len_final("len_final"); 
#pragma HLS STREAM variable=len_final depth=2

    hls::stream<OutputData> output_stream;
#pragma HLS STREAM variable=output_stream depth=WRITE_BUFFER_SIZE

    pir_loader(in_array, block_flags, beat_stream, blk_ctrl, flag_offset, iter_beats, iter);
    pir_reader(beat_stream, blk_ctrl, rec_stream, len_stream_read);
    close_expander(rec_stream, len_stream_read, rec_stream_x, len_stream_x);
    encode_block_wrapper(rec_stream_x, enc_stream, pass_stream, len_stream_x, len_stream_enc);
    length_resolver(pass_stream, enc_stream, len_stream_enc, int_wstream, len_streams);

    int_wfifo(int_wstream, int_stream, type_stream, ext_wstream, ext_wfifo_done);
    int_rfifo(int_rstream, int_stream, type_stream, ext_rstream);
    ext_wfifo(ext_write, ext_wstream, ext_len, ext_wfifo_done);
    ext_rfifo(ext_read, ext_rstream, ext_len);

    length_injector(int_rstream, len_streams, fr_final, ef_final, len_final);
    output_packer(fr_final, ef_final, len_final, output_stream);
      
    wire_format_writer(output_stream, out_array);
}

// Kernel iteration loop

void serialize(
    hls::burst_maxi<ap_uint<512>> in_array,  
    hls::vector<byte,16>* out_array, 
    ap_uint<512>* ext_read,
    ap_uint<512>* ext_write,
    hls::burst_maxi<ap_uint<512>> block_flags,
    u32 flag_offset,
    u32 iter_beats,
    u32 num_iterations
) {
    for (u32 iter = 0; iter < num_iterations; iter++) {
        serialize_single_iter(in_array, out_array, ext_read, ext_write, block_flags, flag_offset, iter_beats, iter);
    }
}

// Kernel entry point
// blk_logsize is kept for interface compatibility; the block size is fixed at BLK_SIZE_LOG.
extern "C" void protoxl(
    hls::burst_maxi<ap_uint<512>> in,  hls::vector<byte,16>* out,  ap_uint<512>* ext_read,  ap_uint<512>* ext_write, hls::burst_maxi<ap_uint<512>> block_flags,
    u32 blk_logsize,
    u32 flag_offset,
    u32 num_iterations,
    u32 iter_beats
) {
    // Port mapping
    #pragma HLS INTERFACE m_axi port=in  bundle=gmem_host channel=0 max_read_burst_length=64 num_read_outstanding=16 latency=128
    #pragma HLS INTERFACE m_axi port=out bundle=gmem_out
    #pragma HLS INTERFACE m_axi port=ext_read  bundle=gmem_ext
    #pragma HLS INTERFACE m_axi port=ext_write bundle=gmem_ext
    #pragma HLS INTERFACE m_axi port=block_flags bundle=gmem_host channel=1

    serialize(in,  out,  ext_read,  ext_write,  block_flags, flag_offset, iter_beats, num_iterations);

}
