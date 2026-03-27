#include <ap_int.h>
#include <hls_stream.h>
#include <hls_vector.h>
#include <stdint.h>
#include "serialize.h"

using byte = ap_uint<8>;
using u16 = ap_uint<16>;
using u32 = ap_uint<32>;
using u64 = ap_uint<64>;


// =========================================================
// Global Constants
// =========================================================

// Reduced buffer size for optimization
const int MAX_SUBBUF_SIZE = 240000;
//const int MAX_SUBBUF_SIZE = 21000;
//const int MAX_SUBBUF_SIZE = 16384;
//const int SUBLEN = 32;
const int SUBLEN = 20;
using sublen_type = ap_uint<SUBLEN>;

const int EXT_FIFO_BURSTLEN = 256;
const int LEFBL = 9; // LOG_EXT_FIFO_BURSTLEN = log(EXT_FIFO_BURSTLEN) + 1
const int EXT_FIFO_BURSTNUM = 1024; // = EXT_FIFO_SIZE/EXT_FIFO_BURSTLEN
const int EXT_FIFO_LEN_DEPTH = 1022; // EXT_FIFO_BURSTNUM - 2
const int LEFBN = 10; // LOG_EXT_FIFO_BURSTNUM = log(EXT_FIFO_BURSTNUM)

#define MAX_STACK_DEPTH 15
#define LEN_STREAM_COUNT (MAX_STACK_DEPTH-1)
const int WRITE_BUFFER_SIZE = WRITE_BURSTLEN * 2;

// =========================================================
// Data Structures
// =========================================================

struct FieldRec {
    byte present;
    byte ftype;
    byte varint_type;
    u16 field_num;
    u32 len;
    u32 d0;
    u32 d1;
    bool is_start;
    bool is_end;
};

struct EncodedField {
    byte key_val_buf[20];
    ap_uint<5> key_val_len;
    bool is_len_delim;
    u32 str_len;
    bool is_start;
    bool is_end;
};


struct CompactMergedData {
    // Flags (Reduced to 1-3 bits)
    ap_uint<1> present;
    ap_uint<3> ftype; 
    ap_uint<1> is_start;
    ap_uint<1> is_end;
    ap_uint<1> is_len_delim;
    
    // Metadata
    u32 len;                 
    
    // Encoded Info
    ap_uint<5> key_val_len;   
    ap_uint<160> key_val_buf; 
    
    // Data Chunk
    hls::vector<byte,16> chunk;
};

struct CompactMergedDataExt {
	ap_uint<1> is_valid;
	CompactMergedData data;
};

struct OutputData {
    bool is_end;
    hls::vector<byte,16> output;
};

// =========================================================
// Helper Functions
// =========================================================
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

// =========================================================
// Stage 1: Read Block
// =========================================================
void read_block(
    hls::vector<byte,16>* field_array,
    hls::stream<FieldRec> &rec_stream,
    hls::stream<hls::vector<byte,16>> &len_stream_re,
    u32 num_fields
) {
    u32 pairs = num_fields;
    u32 vec_idx = 0;
    
    hls::vector<byte,16> tmp_vec16;
    u32 count = 0;
    ap_uint<2> state = 0;
    FieldRec fr1;

READ_LOOP:
    for (u32 i = 0; i < pairs; ++i) {
    #pragma HLS PIPELINE II=1

        byte buf16[16];
        #pragma HLS ARRAY_PARTITION variable=buf16 complete

        for (int j = 0; j < 16; j++) {
        #pragma HLS UNROLL
            buf16[j] = field_array[vec_idx][j];
        }

        // 1. Parse Header (Bytes 0-3)
        // Layout: [Bit 0: Present] [Bit 1-3: Ftype] [Bit 4-7: VarintType] 
        //         [Bit 8-23: FieldNum] [Bit 24: Start] [Bit 25: End]
        u32 header = (u32)buf16[0] | ((u32)buf16[1] << 8) | ((u32)buf16[2] << 16) | ((u32)buf16[3] << 24);

        fr1.present     = (byte)(header & 0x01);
        fr1.ftype       = (byte)((header >> 1) & 0x07);
        fr1.varint_type = (byte)((header >> 4) & 0x0F);
        fr1.field_num   = (u16)((header >> 8) & 0xFFFF);
        fr1.is_start    = (bool)((header >> 24) & 0x01);
        fr1.is_end      = (bool)((header >> 25) & 0x01);

        fr1.len = ((u32)buf16[4])       | 
                  ((u32)buf16[5] << 8)  | 
                  ((u32)buf16[6] << 16) | 
                  ((u32)buf16[7] << 24);

        fr1.d0 = ((u32)buf16[8])  | ((u32)buf16[9] << 8)  | ((u32)buf16[10] << 16) | ((u32)buf16[11] << 24);
        fr1.d1 = ((u32)buf16[12]) | ((u32)buf16[13] << 8) | ((u32)buf16[14] << 16) | ((u32)buf16[15] << 24);

        // State Machine for Data Skipping
        switch (state) {
            case 0: { 
                for (int k = 0; k < 16; k++) {
                    #pragma HLS UNROLL
                    tmp_vec16[k] = 0;
                }
                
                if (fr1.present == 0) {
                    state = 0;
                } 
                else if (fr1.ftype == 2 && fr1.len > 0) {
                    state = 1; 
                    count = (fr1.len + 15) >> 4; // string
                } 
                else if (fr1.ftype == 7 && fr1.len > 0) {
                    state = 1;
                    count = (fr1.len + 1) >> 1;  // Packed Array: 8B+8B
                } 
                else {
                    state = 0; 
                }
                break;
            
            }
            case 1: { // Consuming data chunks
                fr1.present = 0;
                fr1.ftype = 0;
                fr1.is_start = false;
                fr1.is_end = false;
                fr1.field_num = 0;
                fr1.len = 0; 
                for (int k = 0; k < 16; k++) {
                    #pragma HLS UNROLL
                    tmp_vec16[k] = buf16[k];
                }
                count--;
                if (count == 0) state = 0;
                else state = 1;
                break;
            }
            case 2: break; // Idle/Skip
        }
        
        vec_idx++;
        rec_stream.write(fr1);
        len_stream_re.write(tmp_vec16);
    }

}

// =========================================================
// Stage 2: Encode Logic 
// =========================================================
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
    
    // Fixed Type (float, double, fixed32, fixed64) È®ÀÎ
    bool is_fixed32 = (is_packed_chunk && fr.varint_type == 7);
    bool is_fixed64 = (is_packed_chunk && fr.varint_type == 8);

    if (is_packed_chunk) {
        key = fr.d0;       // Data A
        val_raw = fr.d1;   // Data B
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
            u64 value64 = (((u64)fr.d1) << 32) | fr.d0;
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
        if (is_fixed32) {
            key_len = 4;
            val_len = is_dual ? 4 : 0;
        } else if (is_fixed64) {
            key_len = 8;
            val_len = is_dual ? 8 : 0;
        } else {
            key_len = get_varint_len(key);
            val_len = is_dual ? get_varint_len(val_raw) : ap_uint<5>(0);
        }
    } else {
        key_len = get_varint_len(key);
        if (fr.is_start) val_len = 0; 
        else if (is_fixed) val_len = (wire_type == 1) ? 8 : 4;
        else val_len = get_varint_len(val_raw);
    }
    
    ap_uint<5> total_len = key_len + val_len;

    // Encode Key (Data A)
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

    // Encode Value (Data B)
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

    return ef;
}

// =========================================================
// Stage 2: Encode Block Wrapper
// =========================================================
void encode_block_wrapper(
    hls::stream<FieldRec> &rec_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<FieldRec> &pass_stream,
    hls::stream<hls::vector<byte,16>> &len_stream_in,  
    hls::stream<hls::vector<byte,16>> &len_stream_out, 
    u32 num_fields
) {
    u32 pairs = num_fields;
    u32 packed_elements_left = 0;
    byte packed_varint_type = 0;
    
      
    ENCODE_LOOP:
    for (u32 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1 style=stp
        FieldRec fr = rec_stream.read();
        hls::vector<byte,16> payload = len_stream_in.read();
        
        EncodedField ef;

        // 1. Identify packed array Header
        if (fr.present == 1 && fr.is_start == 1 && fr.ftype == 7) {
            packed_elements_left = fr.len;
            ef = encode_field(fr);
        }
         
        // 2. Process packed array Data
        else if (packed_elements_left > 0) {
            
            
            bool is_dual = (packed_elements_left >= 2);
            
            u64 val_A = ((u64)payload[0]) | ((u64)payload[1]<<8) | ((u64)payload[2]<<16) | ((u64)payload[3]<<24) |
                        ((u64)payload[4]<<32) | ((u64)payload[5]<<40) | ((u64)payload[6]<<48) | ((u64)payload[7]<<56);
            
            u64 val_B = 0;
            if (is_dual) {
                val_B = ((u64)payload[8]) | ((u64)payload[9]<<8) | ((u64)payload[10]<<16) | ((u64)payload[11]<<24) |
                        ((u64)payload[12]<<32) | ((u64)payload[13]<<40) | ((u64)payload[14]<<48) | ((u64)payload[15]<<56);
            }

            
            if (packed_varint_type == 4) { // sint32
                val_A = zigzag32((ap_int<32>)val_A);
                if (is_dual) val_B = zigzag32((ap_int<32>)val_B);
            } else if (packed_varint_type == 5) { // sint64
                val_A = zigzag64((ap_int<64>)val_A);
                if (is_dual) val_B = zigzag64((ap_int<64>)val_B);
            } else if (packed_varint_type == 2) { // int32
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
            fr.d0 = val_A;
            fr.d1 = val_B;

            ef = encode_field(fr);

            fr.present = 1; 
            fr.ftype = 0;   
            fr.is_start = false; 
            fr.is_end = false;
            
            packed_elements_left -= (is_dual ? 2 : 1);
        }
        
        // 3. Skip dummy tokens
        else if (fr.present == 0) {
            ef.key_val_len = 0; ef.str_len = 0; 
            ef.is_len_delim = false; ef.is_start = false; ef.is_end = false;
            for(int i=0; i<20; i++) { 
            #pragma HLS UNROLL 
                ef.key_val_buf[i] = 0; 
            }
        } 
        
        // 4. Normal Elements and End Markers (0x90 ~ )
        else {
            ef = encode_field(fr);
        }
        
        encoded_stream.write(ef);
        pass_stream.write(fr);
        len_stream_out.write(payload);
    }
    
}


// =========================================================
// Stage 3-1: Stack Process (Optimized for Timing & Area)
// =========================================================
void stack_process_and_flush(
		hls::stream<FieldRec> &pass_stream,
		hls::stream<EncodedField> &encoded_stream,
		hls::stream<hls::vector<byte,16>> &len_stream, 
		hls::stream<FieldRec> &out_fr_stream,
		hls::stream<EncodedField> &out_ef_stream,
		hls::stream<hls::vector<byte,16>> &out_len_stream,
		u32 num_fields
) {
#pragma HLS INLINE off

	CompactMergedData data_buffer[MAX_SUBBUF_SIZE];
#pragma HLS bind_storage variable=data_buffer type=ram_2p impl=uram

	sublen_type len_buffer[LEN_STREAM_COUNT][512];    
	//#pragma HLS bind_storage variable=len_buffer type=ram_2p impl=bram
	u16 len_wr_ptr[LEN_STREAM_COUNT];
	u16 len_rd_ptr[LEN_STREAM_COUNT];   
#pragma HLS ARRAY_PARTITION variable=len_wr_ptr complete
#pragma HLS ARRAY_PARTITION variable=len_rd_ptr complete 

	for (int i = 0; i < LEN_STREAM_COUNT; i++) {    
#pragma HLS UNROLL    
		len_wr_ptr[i] = 0;
		len_rd_ptr[i] = 0;
	}

	sublen_type size_accum_stack[MAX_STACK_DEPTH]; 
	ap_uint<5> key_len_stack[MAX_STACK_DEPTH];     
#pragma HLS ARRAY_PARTITION variable=size_accum_stack complete
#pragma HLS ARRAY_PARTITION variable=key_len_stack complete

	//ap_uint<4> stack_ptr = 0;
	ap_uint<4> calc_stack_ptr = 0;
	ap_uint<4> flush_stack_ptr = 0;
	u32 read_idx = 0;
	u32 write_idx = 0;
	u32 buf_write_ptr = 0;
	u32 buf_read_ptr = 0;
	ap_uint<1> state = 0; // 0: Calc/Read, 1: Fill/Flush

	// Accumulate in a register to break read-modify-write dependency
	sublen_type running_accum = 0;     

PROCESS_AND_FLUSH_LOOP:
	while(write_idx < num_fields) {
#pragma HLS PIPELINE II=1

		if (state == 0) {
			FieldRec in_fr = pass_stream.read();
			EncodedField in_ef = encoded_stream.read();
			hls::vector<byte,16> in_chunk = len_stream.read();

			CompactMergedData cm_data;
			cm_data.present      = (ap_uint<1>)in_fr.present;
			cm_data.ftype        = (ap_uint<3>)in_fr.ftype;
			cm_data.is_start     = (ap_uint<1>)in_fr.is_start;
			cm_data.is_end       = (ap_uint<1>)in_fr.is_end;
			cm_data.is_len_delim = (ap_uint<1>)in_ef.is_len_delim;
			cm_data.len          = in_fr.len;
			cm_data.key_val_len  = in_ef.key_val_len;
			cm_data.chunk        = in_chunk;

			ap_uint<160> buf_flat = 0;
			for(int b=0; b<20; b++) {
#pragma HLS UNROLL
				buf_flat.range(b*8+7, b*8) = in_ef.key_val_buf[b];
			}
			cm_data.key_val_buf = buf_flat;

			bool was_stack_zero = (calc_stack_ptr == 0);
			bool skip_calc = (in_fr.present == 0 && !in_ef.is_end);            

			if (!skip_calc) {
				sublen_type current_item_size = in_ef.key_val_len;
				if (in_ef.is_len_delim && !in_ef.is_start) {
					current_item_size += (u32)in_fr.len; 
				}

				if (in_ef.is_start) {
					if (calc_stack_ptr < MAX_STACK_DEPTH - 1) {
						size_accum_stack[calc_stack_ptr] = running_accum;
						key_len_stack[calc_stack_ptr] = in_ef.key_val_len;
						calc_stack_ptr++;
						running_accum = 0; 
					}
				} 
				else if (in_ef.is_end) {
					if (calc_stack_ptr > 0) {
						calc_stack_ptr--;
						sublen_type nested_payload_size = running_accum;
						sublen_type my_key_len = key_len_stack[calc_stack_ptr];

						// Push the calculated length to the depth-specific buffer
						len_buffer[calc_stack_ptr][len_wr_ptr[calc_stack_ptr]] = nested_payload_size;
						len_wr_ptr[calc_stack_ptr]++;

						sublen_type my_varint_len = get_varint_len(nested_payload_size);
						sublen_type total_nested_size = my_key_len + my_varint_len + nested_payload_size;
						running_accum = size_accum_stack[calc_stack_ptr] + total_nested_size;
					}
				} 
				else {
					running_accum += current_item_size;
				}
			}

			// Path Router
			if (was_stack_zero && calc_stack_ptr == 0) {
				// Outer field - no buffer needed, write directly to next stage
				out_fr_stream.write(in_fr);
				out_ef_stream.write(in_ef);
				out_len_stream.write(in_chunk);
				write_idx++;
			} 
			else {
				// Inside nested field OR just started/ended one - buffer it
				data_buffer[buf_write_ptr] = cm_data;
				buf_write_ptr++;

				// If we've just exited the outermost nested struct, switch to state 1
				if (calc_stack_ptr == 0) {
					state = 1;
				}
			}

			read_idx++;
			if (read_idx == num_fields && buf_write_ptr > 0 && calc_stack_ptr != 0) {
				state = 1; 
			}

		} else { //state == 1        	        	
			CompactMergedData cm_data = data_buffer[buf_read_ptr];

			FieldRec fr;
			EncodedField ef;
			hls::vector<byte,16> chunk = cm_data.chunk;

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

			for(int b=0; b<20; b++) {
#pragma HLS UNROLL
				ef.key_val_buf[b] = cm_data.key_val_buf.range(b*8+7, b*8);
			}

			// Length Injection Logic
			if (ef.is_start) {
				if (flush_stack_ptr < MAX_STACK_DEPTH - 1) {

					// Pop the calculated length from the depth-specific buffer
					sublen_type real_len = len_buffer[flush_stack_ptr][len_rd_ptr[flush_stack_ptr]];
					len_rd_ptr[flush_stack_ptr]++;
					flush_stack_ptr++;

					int key_len = ef.key_val_len;
					int new_val_len = get_varint_len(real_len);

					ap_uint<160> key_buf_raw = cm_data.key_val_buf;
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

					for(int b=0; b<20; b++) { 
#pragma HLS UNROLL
						ef.key_val_buf[b] = new_buf.range(b*8+7, b*8);
					}
					ef.key_val_len = key_len + new_val_len;
					ef.str_len = (u32)real_len;
				}
			}
			else if (ef.is_end) {
				if (flush_stack_ptr > 0) {
					flush_stack_ptr--;
				}
			}

			out_fr_stream.write(fr);
			out_ef_stream.write(ef);
			out_len_stream.write(chunk);

			write_idx++;
			buf_read_ptr++;

			// Reset buffers and pointers when flush is complete
			if (buf_read_ptr == buf_write_ptr) {
				buf_read_ptr = 0;
				buf_write_ptr = 0;
				flush_stack_ptr = 0; // Natural state should be 0 here anyway

				for (int i = 0; i < LEN_STREAM_COUNT; i++) {
#pragma HLS UNROLL
					len_wr_ptr[i] = 0;
					len_rd_ptr[i] = 0;
				}
				state = 0;
			}
		}
	}
}

// =========================================================
// Stage 4: Merge Block
// =========================================================

void merge_and_write(
    hls::stream<FieldRec> &fr_stream,
    hls::stream<EncodedField> &ef_stream,
    hls::stream<hls::vector<byte,16>> &len_stream, 
    hls::vector<byte,16>* out_array,
    u32 num_fields
) {
#pragma HLS INLINE off

    hls::vector<byte,16> out_buffer[WRITE_BURSTLEN];
    #pragma HLS bind_storage variable=out_buffer type=ram_2p impl=bram

    ap_uint<384> shift_buffer = 0; 
    u32 byte_count = 0;
    ap_uint<2> merge_state = 0;
    u32 remaining_len = 0; 
    
    u32 write_idx = 0;
    u32 buf_idx = 1;
    u32 valid_num = 1;
    u32 burst_num = 0;
    
    ap_uint<1> state = 0; // 0: Pack into BRAM, 1: Flush to HBM Burst
    u32 burst_i = 0;

MERGE_AND_WRITE_LOOP:
    while(write_idx < num_fields || byte_count > 0 || state == 1 || buf_idx > 0) {
    #pragma HLS PIPELINE II=1 style=stp

        if (state == 0) {
            if (write_idx < num_fields) {
                FieldRec fr = fr_stream.read();
                EncodedField ef = ef_stream.read();
                hls::vector<byte,16> chunk = len_stream.read();
                
                if (merge_state == 0 && fr.is_end) {
                    write_idx++;
                    continue; 
                }

                ap_uint<384> shift_buffer_temp = shift_buffer; 
                switch(merge_state) {
                    case 0: { 
                        for(int j = 0; j < 48; j++){
                            if( byte_count <= j && j < byte_count + 20 ){
                                shift_buffer_temp.range(j*8 + 7, j*8) = ef.key_val_buf[j - byte_count];
                            }
                            else{
                                shift_buffer_temp.range(j*8 + 7, j*8) = shift_buffer.range(j*8 + 7, j*8);
                            }
                        }

                        byte_count += ef.key_val_len;

                        if (fr.is_start) { merge_state = 0; }
                        else if (fr.present == 0) { merge_state = 0; }
                        else if (fr.ftype == 0) { merge_state = 0; }
                        else if (fr.ftype == 2 && fr.len > 0) { merge_state = 1; remaining_len = fr.len; }
                        else { merge_state = 0; }
                        break;
                    }
                    case 1: { 
                        for(int j = 0; j < 48; j++){
                            if( byte_count <= j && j < byte_count + 16 ){
                                shift_buffer_temp.range(j*8 + 7, j*8) = chunk[j - byte_count];
                            }
                            else{
                                shift_buffer_temp.range(j*8 + 7, j*8) = shift_buffer.range(j*8 + 7, j*8);
                            }
                        }

                        if( remaining_len > 16 ){
                            byte_count += 16;
                            remaining_len -= 16;
                            merge_state = 1;
                        }
                        else{
                            byte_count += remaining_len;
                            remaining_len = 0;
                            merge_state = 0;
                        }
                        break;
                    }
                    case 2: break;
                }

                if( byte_count >= 16) {
                    shift_buffer.range(383, 256) = 0;
                    shift_buffer.range(255, 0) = shift_buffer_temp.range(383, 128);
                }
                else{
                    shift_buffer = shift_buffer_temp;
                }

                if (byte_count >= 16) {
                    ap_uint<128> out_bits = shift_buffer_temp.range(127, 0); 
                    hls::vector<byte,16> out_vec_local;
                    for(int k=0; k<16; k++) {
                        #pragma HLS UNROLL
                        out_vec_local[k] = out_bits.range(k*8+7, k*8);
                    }

                    out_buffer[buf_idx] = out_vec_local;
                    buf_idx++;
                    valid_num++;

                    byte_count -= 16;
                    
                    if (buf_idx == WRITE_BURSTLEN) {
                        state = 1;
                    }
                }
                write_idx++;
            }
            else if (byte_count > 0) { 
                ap_uint<128> out_bits = shift_buffer.range(127, 0);
                hls::vector<byte,16> out_vec_local;
                for(int k=0; k<16; k++) {
                    #pragma HLS UNROLL
                    out_vec_local[k] = out_bits.range(k*8+7, k*8);
                }

                out_buffer[buf_idx] = out_vec_local;
                buf_idx++;
                valid_num++;
                
                if (byte_count >= 16) byte_count -= 16;
                else byte_count = 0;
                
                shift_buffer.range(383, 256) = 0;
                shift_buffer.range(255, 0) = shift_buffer.range(383, 128);

                if (buf_idx == WRITE_BURSTLEN || byte_count == 0) {
                    state = 1;
                }
            }
            else if (buf_idx > 0) { 
                state = 1;
            }
        } 
        else { // state == 1 (Flush)
            out_array[burst_num * WRITE_BURSTLEN + burst_i] = out_buffer[burst_i];
            burst_i++;

            if (burst_i == WRITE_BURSTLEN) {
                burst_i = 0;
                burst_num++;
                buf_idx = 0;
                state = 0; 
            }
        }
    }

    // Write final length header to out_array[0]
    hls::vector<byte,16> length_data;
    u32 length_val = valid_num - 1;
    
    length_data[0] = length_val.range(7, 0);
    length_data[1] = length_val.range(15, 8);
    length_data[2] = length_val.range(23, 16);
    length_data[3] = length_val.range(31, 24);

    for(int k=4; k<16; k++) {
        #pragma HLS UNROLL
        length_data[k] = 0;
    }
    out_array[0] = length_data;
}


void serialize_single_iter(
    hls::vector<byte,16>* in_array,  
    hls::vector<byte,16>* out_array, 
	//ap_uint<512>* ext_read,
	//ap_uint<512>* ext_write,
    u32 num_fields
) {
#pragma HLS INLINE off

#pragma HLS DATAFLOW

    // 1. Read -> Encode
    hls::stream<FieldRec> rec_stream("rec_stream");
    hls::stream<hls::vector<byte,16>> len_stream_read("len_stream_read");

    // 2. Encode -> Stack Process
    hls::stream<FieldRec> pass_stream("pass_stream");
    hls::stream<EncodedField> enc_stream("enc_stream");
    hls::stream<hls::vector<byte,16>> len_stream_enc("len_stream_enc"); 

    // 3. Stack Process -> Stack Flush
    // [Merged Stream using Optimized Struct]
    //hls::stream<CompactMergedData> merged_stream("merged_stream");
    //#pragma HLS STREAM variable=merged_stream depth=MAX_SUBBUF_SIZE
    //#pragma HLS bind_storage variable=merged_stream type=fifo impl=uram
    
    // 4. Stack Flush -> Merge
    hls::stream<FieldRec> fr_final("fr_final");
    hls::stream<EncodedField> ef_final("ef_final");
    hls::stream<hls::vector<byte,16>> len_final("len_final"); 

    //hls::stream<OutputData> output_stream;
    //#pragma HLS STREAM variable=output_stream depth=WRITE_BUFFER_SIZE

    // --- Execution Pipeline ---

    read_block(in_array, rec_stream, len_stream_read, num_fields);
    encode_block_wrapper(rec_stream, enc_stream, pass_stream, len_stream_read, len_stream_enc, num_fields);
    stack_process_and_flush(pass_stream, enc_stream, len_stream_enc, fr_final, ef_final, len_final, num_fields);
    merge_and_write(fr_final, ef_final, len_final, out_array, num_fields);
}


void serialize(
    hls::vector<byte,16>* in_array,  
    hls::vector<byte,16>* out_array, 
	  //ap_uint<512>* ext_read,
	  //ap_uint<512>* ext_write,
    u32 num_fields,
    u32 num_iterations
) {
    
    for (u32 iter = 0; iter < num_iterations; iter++) {
        serialize_single_iter(in_array, out_array, num_fields);
    }
}
/*
extern "C" void serialize_multipe(
    hls::vector<byte,16>* in0, hls::vector<byte,16>* out0, ap_uint<512>* ext_read0, ap_uint<512>* ext_write0,
    hls::vector<byte,16>* in1, hls::vector<byte,16>* out1, ap_uint<512>* ext_read1, ap_uint<512>* ext_write1,
    hls::vector<byte,16>* in2, hls::vector<byte,16>* out2, ap_uint<512>* ext_read2, ap_uint<512>* ext_write2,
    hls::vector<byte,16>* in3, hls::vector<byte,16>* out3, ap_uint<512>* ext_read3, ap_uint<512>* ext_write3,
    hls::vector<byte,16>* in4, hls::vector<byte,16>* out4, ap_uint<512>* ext_read4, ap_uint<512>* ext_write4,
    hls::vector<byte,16>* in5, hls::vector<byte,16>* out5, ap_uint<512>* ext_read5, ap_uint<512>* ext_write5,
    hls::vector<byte,16>* in6, hls::vector<byte,16>* out6, ap_uint<512>* ext_read6, ap_uint<512>* ext_write6,
    hls::vector<byte,16>* in7, hls::vector<byte,16>* out7, ap_uint<512>* ext_read7, ap_uint<512>* ext_write7,
    hls::vector<byte,16>* in8,  hls::vector<byte,16>* out8,  ap_uint<512>* ext_read8,  ap_uint<512>* ext_write8,
    hls::vector<byte,16>* in9,  hls::vector<byte,16>* out9,  ap_uint<512>* ext_read9,  ap_uint<512>* ext_write9,
    hls::vector<byte,16>* in10, hls::vector<byte,16>* out10, ap_uint<512>* ext_read10, ap_uint<512>* ext_write10,
    hls::vector<byte,16>* in11, hls::vector<byte,16>* out11, ap_uint<512>* ext_read11, ap_uint<512>* ext_write11,
    hls::vector<byte,16>* in12, hls::vector<byte,16>* out12, ap_uint<512>* ext_read12, ap_uint<512>* ext_write12,
    hls::vector<byte,16>* in13, hls::vector<byte,16>* out13, ap_uint<512>* ext_read13, ap_uint<512>* ext_write13,
    hls::vector<byte,16>* in14, hls::vector<byte,16>* out14, ap_uint<512>* ext_read14, ap_uint<512>* ext_write14,
    hls::vector<byte,16>* in15, hls::vector<byte,16>* out15, ap_uint<512>* ext_read15, ap_uint<512>* ext_write15,

    u32 n0, u32 n1, u32 n2, u32 n3, u32 n4, u32 n5, u32 n6, u32 n7,
    u32 n8, u32 n9, u32 n10, u32 n11, u32 n12, u32 n13, u32 n14, u32 n15,
    u32 num_iterations
) {
    #pragma HLS INTERFACE m_axi port=in0  bundle=gmem0
    #pragma HLS INTERFACE m_axi port=out0 bundle=gmem0
    #pragma HLS INTERFACE m_axi port=ext_read0  bundle=gmem1
    #pragma HLS INTERFACE m_axi port=ext_write0 bundle=gmem1
    
    #pragma HLS INTERFACE m_axi port=in1  bundle=gmem2
    #pragma HLS INTERFACE m_axi port=out1 bundle=gmem2
    #pragma HLS INTERFACE m_axi port=ext_read1  bundle=gmem3
    #pragma HLS INTERFACE m_axi port=ext_write1 bundle=gmem3
    
    #pragma HLS INTERFACE m_axi port=in2  bundle=gmem4
    #pragma HLS INTERFACE m_axi port=out2 bundle=gmem4
    #pragma HLS INTERFACE m_axi port=ext_read2  bundle=gmem5
    #pragma HLS INTERFACE m_axi port=ext_write2 bundle=gmem5
    
    #pragma HLS INTERFACE m_axi port=in3  bundle=gmem6
    #pragma HLS INTERFACE m_axi port=out3 bundle=gmem6
    #pragma HLS INTERFACE m_axi port=ext_read3  bundle=gmem7
    #pragma HLS INTERFACE m_axi port=ext_write3 bundle=gmem7
    
    #pragma HLS INTERFACE m_axi port=in4  bundle=gmem8
    #pragma HLS INTERFACE m_axi port=out4 bundle=gmem8
    #pragma HLS INTERFACE m_axi port=ext_read4  bundle=gmem9
    #pragma HLS INTERFACE m_axi port=ext_write4 bundle=gmem9
    
    #pragma HLS INTERFACE m_axi port=in5  bundle=gmem10
    #pragma HLS INTERFACE m_axi port=out5 bundle=gmem10
    #pragma HLS INTERFACE m_axi port=ext_read5  bundle=gmem11
    #pragma HLS INTERFACE m_axi port=ext_write5 bundle=gmem11
    
    #pragma HLS INTERFACE m_axi port=in6  bundle=gmem12
    #pragma HLS INTERFACE m_axi port=out6 bundle=gmem12
    #pragma HLS INTERFACE m_axi port=ext_read6  bundle=gmem13
    #pragma HLS INTERFACE m_axi port=ext_write6 bundle=gmem13
    
    #pragma HLS INTERFACE m_axi port=in7  bundle=gmem14
    #pragma HLS INTERFACE m_axi port=out7 bundle=gmem14
    #pragma HLS INTERFACE m_axi port=ext_read7  bundle=gmem15
    #pragma HLS INTERFACE m_axi port=ext_write7 bundle=gmem15

    #pragma HLS INTERFACE m_axi port=in8  bundle=gmem16
    #pragma HLS INTERFACE m_axi port=out8 bundle=gmem16
    #pragma HLS INTERFACE m_axi port=ext_read8  bundle=gmem17
    #pragma HLS INTERFACE m_axi port=ext_write8 bundle=gmem17

    #pragma HLS INTERFACE m_axi port=in9  bundle=gmem18
    #pragma HLS INTERFACE m_axi port=out9 bundle=gmem18
    #pragma HLS INTERFACE m_axi port=ext_read9  bundle=gmem19
    #pragma HLS INTERFACE m_axi port=ext_write9 bundle=gmem19

    #pragma HLS INTERFACE m_axi port=in10  bundle=gmem20
    #pragma HLS INTERFACE m_axi port=out10 bundle=gmem20
    #pragma HLS INTERFACE m_axi port=ext_read10  bundle=gmem21
    #pragma HLS INTERFACE m_axi port=ext_write10 bundle=gmem21

    #pragma HLS INTERFACE m_axi port=in11  bundle=gmem22
    #pragma HLS INTERFACE m_axi port=out11 bundle=gmem22
    #pragma HLS INTERFACE m_axi port=ext_read11  bundle=gmem23
    #pragma HLS INTERFACE m_axi port=ext_write11 bundle=gmem23

    #pragma HLS INTERFACE m_axi port=in12  bundle=gmem24
    #pragma HLS INTERFACE m_axi port=out12 bundle=gmem24
    #pragma HLS INTERFACE m_axi port=ext_read12  bundle=gmem25
    #pragma HLS INTERFACE m_axi port=ext_write12 bundle=gmem25

    #pragma HLS INTERFACE m_axi port=in13  bundle=gmem26
    #pragma HLS INTERFACE m_axi port=out13 bundle=gmem26
    #pragma HLS INTERFACE m_axi port=ext_read13  bundle=gmem27
    #pragma HLS INTERFACE m_axi port=ext_write13 bundle=gmem27

    #pragma HLS INTERFACE m_axi port=in14  bundle=gmem28
    #pragma HLS INTERFACE m_axi port=out14 bundle=gmem28
    #pragma HLS INTERFACE m_axi port=ext_read14  bundle=gmem29
    #pragma HLS INTERFACE m_axi port=ext_write14 bundle=gmem29

    #pragma HLS INTERFACE m_axi port=in15  bundle=gmem30
    #pragma HLS INTERFACE m_axi port=out15 bundle=gmem30
    #pragma HLS INTERFACE m_axi port=ext_read15  bundle=gmem31
    #pragma HLS INTERFACE m_axi port=ext_write15 bundle=gmem31

    #pragma HLS INTERFACE s_axilite port=in0  bundle=control
    #pragma HLS INTERFACE s_axilite port=out0 bundle=control
    #pragma HLS INTERFACE s_axilite port=in1  bundle=control
    #pragma HLS INTERFACE s_axilite port=out1 bundle=control
    #pragma HLS INTERFACE s_axilite port=in2  bundle=control
    #pragma HLS INTERFACE s_axilite port=out2 bundle=control
    #pragma HLS INTERFACE s_axilite port=in3  bundle=control
    #pragma HLS INTERFACE s_axilite port=out3 bundle=control
    #pragma HLS INTERFACE s_axilite port=in4  bundle=control
    #pragma HLS INTERFACE s_axilite port=out4 bundle=control
    #pragma HLS INTERFACE s_axilite port=in5  bundle=control
    #pragma HLS INTERFACE s_axilite port=out5 bundle=control
    #pragma HLS INTERFACE s_axilite port=in6  bundle=control
    #pragma HLS INTERFACE s_axilite port=out6 bundle=control
    #pragma HLS INTERFACE s_axilite port=in7  bundle=control
    #pragma HLS INTERFACE s_axilite port=out7 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read0  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write0 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read1  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write1 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read2  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write2 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read3  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write3 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read4  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write4 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read5  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write5 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read6  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write6 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read7  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write7 bundle=control
    #pragma HLS INTERFACE s_axilite port=in8  bundle=control
    #pragma HLS INTERFACE s_axilite port=out8 bundle=control
    #pragma HLS INTERFACE s_axilite port=in9  bundle=control
    #pragma HLS INTERFACE s_axilite port=out9 bundle=control
    #pragma HLS INTERFACE s_axilite port=in10 bundle=control
    #pragma HLS INTERFACE s_axilite port=out10 bundle=control
    #pragma HLS INTERFACE s_axilite port=in11 bundle=control
    #pragma HLS INTERFACE s_axilite port=out11 bundle=control
    #pragma HLS INTERFACE s_axilite port=in12 bundle=control
    #pragma HLS INTERFACE s_axilite port=out12 bundle=control
    #pragma HLS INTERFACE s_axilite port=in13 bundle=control
    #pragma HLS INTERFACE s_axilite port=out13 bundle=control
    #pragma HLS INTERFACE s_axilite port=in14 bundle=control
    #pragma HLS INTERFACE s_axilite port=out14 bundle=control
    #pragma HLS INTERFACE s_axilite port=in15 bundle=control
    #pragma HLS INTERFACE s_axilite port=out15 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read8  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write8 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read9  bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write9 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read10 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write10 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read11 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write11 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read12 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write12 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read13 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write13 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read14 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write14 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_read15 bundle=control
    #pragma HLS INTERFACE s_axilite port=ext_write15 bundle=control

    
    #pragma HLS INTERFACE s_axilite port=n0 bundle=control
    #pragma HLS INTERFACE s_axilite port=n1 bundle=control
    #pragma HLS INTERFACE s_axilite port=n2 bundle=control
    #pragma HLS INTERFACE s_axilite port=n3 bundle=control
    #pragma HLS INTERFACE s_axilite port=n4 bundle=control
    #pragma HLS INTERFACE s_axilite port=n5 bundle=control
    #pragma HLS INTERFACE s_axilite port=n6 bundle=control
    #pragma HLS INTERFACE s_axilite port=n7 bundle=control
    
    #pragma HLS INTERFACE s_axilite port=n8 bundle=control
    #pragma HLS INTERFACE s_axilite port=n9 bundle=control
    #pragma HLS INTERFACE s_axilite port=n10 bundle=control
    #pragma HLS INTERFACE s_axilite port=n11 bundle=control
    #pragma HLS INTERFACE s_axilite port=n12 bundle=control
    #pragma HLS INTERFACE s_axilite port=n13 bundle=control
    #pragma HLS INTERFACE s_axilite port=n14 bundle=control
    #pragma HLS INTERFACE s_axilite port=n15 bundle=control
    
    #pragma HLS INTERFACE s_axilite port=num_iterations bundle=control
    
    #pragma HLS INTERFACE s_axilite port=return bundle=control
    
    
    
    
    #pragma HLS DATAFLOW
    serialize(in0, out0, ext_read0, ext_write0, n0, num_iterations);
    serialize(in1, out1, ext_read1, ext_write1, n1, num_iterations);
    serialize(in2, out2, ext_read2, ext_write2, n2, num_iterations);
    serialize(in3, out3, ext_read3, ext_write3, n3, num_iterations);
    serialize(in4, out4, ext_read4, ext_write4, n4, num_iterations);
    serialize(in5, out5, ext_read5, ext_write5, n5, num_iterations);
    serialize(in6, out6, ext_read6, ext_write6, n6, num_iterations);
    serialize(in7, out7, ext_read7, ext_write7, n7, num_iterations);
    
    serialize(in8,  out8,  ext_read8,  ext_write8,  n8, num_iterations);
    serialize(in9,  out9,  ext_read9,  ext_write9,  n9, num_iterations);
    serialize(in10, out10, ext_read10, ext_write10, n10, num_iterations);
    serialize(in11, out11, ext_read11, ext_write11, n11, num_iterations);
    serialize(in12, out12, ext_read12, ext_write12, n12, num_iterations);
    serialize(in13, out13, ext_read13, ext_write13, n13, num_iterations);
    serialize(in14, out14, ext_read14, ext_write14, n14, num_iterations);
    serialize(in15, out15, ext_read15, ext_write15, n15, num_iterations);
}
*/
extern "C" void serialize_multipe(
    hls::vector<byte,16>* in0, hls::vector<byte,16>* out0, //ap_uint<512>* ext_read0, ap_uint<512>* ext_write0,

    u32 n0,
    u32 num_iterations
) {
    #pragma HLS INTERFACE m_axi port=in0  bundle=gmem0
    #pragma HLS INTERFACE m_axi port=out0 bundle=gmem0
    //#pragma HLS INTERFACE m_axi port=ext_read0  bundle=gmem1
    //#pragma HLS INTERFACE m_axi port=ext_write0 bundle=gmem1
    
    #pragma HLS INTERFACE s_axilite port=in0  bundle=control
    #pragma HLS INTERFACE s_axilite port=out0 bundle=control
    //#pragma HLS INTERFACE s_axilite port=ext_read0  bundle=control
    //#pragma HLS INTERFACE s_axilite port=ext_write0 bundle=control
    
    #pragma HLS INTERFACE s_axilite port=n0 bundle=control
    
    #pragma HLS INTERFACE s_axilite port=num_iterations bundle=control
    
    #pragma HLS INTERFACE s_axilite port=return bundle=control
    
    #pragma HLS DATAFLOW
    serialize(in0, out0, n0, num_iterations);
}

