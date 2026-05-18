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
//const int MAX_SUBBUF_SIZE = 240000;
//const int MAX_SUBBUF_SIZE = 21000;
//const int MAX_SUBBUF_SIZE = 16384;
const int MAX_SUBBUF_SIZE = 16500;
const int SUBLEN = 32;
//const int SUBLEN = 20;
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
    u64 d0;
    u64 d1;
    bool is_start;
    bool is_end;
    bool is_packed;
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
		u32 num_fields,
		u32 blk_logsize
		) {
	u32 blk_num = (num_fields * 16 + (1<<blk_logsize) - 1) >> blk_logsize;

	hls::vector<byte,16> tmp_vec16;
	u32 count = 0;
	ap_uint<2> state = 0;
	FieldRec fr1;

	u32 blk_num_fields_log = blk_logsize - 4;
	u32 blk_num_fields = 1 << blk_num_fields_log;

	for (u32 b = 0; b < blk_num; ++b) {
		u32 remaining_len = num_fields - (b<<blk_num_fields_log);
		u32 field_burst_len = (blk_num_fields > remaining_len) ? remaining_len : blk_num_fields;

BREADY_LOOP:
		while(1){
			hls::vector<byte,16> bready_flag = field_array[num_fields+b];
			if( bready_flag[0] != 0 ){
				break;
			}
		}


READ_LOOP:
		for (u32 i = 0; i < field_burst_len; ++i) {
#pragma HLS PIPELINE II=1

			byte buf16[16];
#pragma HLS ARRAY_PARTITION variable=buf16 complete

			for (int j = 0; j < 16; j++) {
#pragma HLS UNROLL
				buf16[j] = field_array[b*blk_num_fields+i][j];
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
			fr1.is_packed   = (bool)((header >> 26) & 0x01);	

			fr1.len = ((u32)buf16[4])       | 
				((u32)buf16[5] << 8)  | 
				((u32)buf16[6] << 16) | 
				((u32)buf16[7] << 24);

			fr1.d0 = ((u32)buf16[8])  | ((u32)buf16[9] << 8)  | ((u32)buf16[10] << 16) | ((u32)buf16[11] << 24);
			fr1.d1 = ((u32)buf16[12]) | ((u32)buf16[13] << 8) | ((u32)buf16[14] << 16) | ((u32)buf16[15] << 24);
			
			if (fr1.present == 1 && fr1.is_start == false && fr1.is_end == false) {
                		if ((fr1.ftype == 0 || fr1.ftype == 1 || fr1.ftype == 5) && fr1.d0 == 0 && fr1.d1 == 0) {
                    		fr1.present = 0;
                		}
            		}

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
							else if (fr1.is_packed && fr1.len > 0) {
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
							fr1.is_packed = false;
							fr1.field_num = 0;
							fr1.len = 0; 
							for (int k = 0; k < 16; k++) {
#pragma HLS UNROLL
								tmp_vec16[k] = buf16[k];
							}
//#ifndef __SYNTHESIS__
//    for (int x = 0; x < 15; x++) {
//        if (tmp_vec16[x] == 0x49 && tmp_vec16[x+1] == 0x54) {
//            printf("\n[Stage 1: Read Block] Target String ('ITz...') read from Host Memory!\n");
//            printf("  -> 16B Chunk Dump: [ ");
//            for (int k = 0; k < 16; k++) printf("%02x ", (unsigned int)tmp_vec16[k]);
//            printf("]\n");
//        }
//    }
//#endif
							count--;
							if (count == 0) state = 0;
							else state = 1;
							break;
						}
				case 2: break; // Idle/Skip
			}

			rec_stream.write(fr1);
			len_stream_re.write(tmp_vec16);
		}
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
    
    // Fixed Type (float, double, fixed32, fixed64)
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


//#ifndef __SYNTHESIS__
//    if (fr.present == 1 && (fr.field_num == 2 || fr.field_num == 7 || is_packed_chunk)) {
//        printf("\n[Stage 2 Varint Debug] FieldNum: %d (WireType: %d, VarintType: %d)\n", 
//               (int)fr.field_num, (int)wire_type, (int)fr.varint_type);
//               
//        printf("  -> Key Raw: %llu, Key Len: %d bytes. Hex: [ ", (unsigned long long)key, (int)key_len);
//        for (int i = 0; i < key_len; i++) {
//            printf("%02x ", (unsigned int)key_encoded.range(i*8 + 7, i*8));
//        }
//        printf("]\n");
//
//        if (do_encode_val && !is_fixed) {
//            printf("  -> Val Raw: 0x%llx, Val Len: %d bytes. Hex: [ ", (unsigned long long)val_raw, (int)val_len);
//            for (int i = 0; i < val_len; i++) {
//                printf("%02x ", (unsigned int)val_encoded.range(i*8 + 7, i*8));
//            }
//            printf("]\n");
//        }
//    }
//#endif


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
        //if (fr.present == 1 && fr.is_start == 1 && fr.ftype == 7) {
	if (fr.present == 1 && fr.is_start == 1 && fr.is_packed) {	
            packed_elements_left = fr.len;
	    //packed_varint_type = fr.varint_type;
	    if (fr.ftype == 1) {        
                packed_varint_type = 8;
            } else if (fr.ftype == 5) { 
                packed_varint_type = 7;
            } else {                    
                packed_varint_type = fr.varint_type;
            }

	    //if (fr.field_num == 2 || fr.field_num == 7) {
            //    packed_varint_type = 2;
            //}

	    fr.ftype = 2;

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
                
		//#ifndef __SYNTHESIS__
                //printf("\n[Stage 2: int32 Sign-Extension] Hit!\n");
                //printf("  -> Before [A]: val_A(raw)=0x%llx, a32(signed)=%d\n",
                //       (unsigned long long)val_A, (int)a32);
		//#endif

		val_A = (a32 < 0) ? (u64)((ap_int<64>)a32) : (u64)a32;

		//#ifndef __SYNTHESIS__
                //printf("  -> After  [A]: val_A(extended)=0x%llx\n",
                //       (unsigned long long)val_A);
		//#endif

                if (is_dual) {
                    ap_int<32> b32 = (ap_int<32>)val_B;

		    //#ifndef __SYNTHESIS__
                    //printf("  -> Before [B]: val_B(raw)=0x%llx, b32(signed)=%d\n",
                    //       (unsigned long long)val_B, (int)b32);
		    //#endif

                    val_B = (b32 < 0) ? (u64)((ap_int<64>)b32) : (u64)b32;

		    //#ifndef __SYNTHESIS__
                    //printf("  -> After  [B]: val_B(extended)=0x%llx\n",
                    //       (unsigned long long)val_B);
		    //#endif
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
//#ifndef __SYNTHESIS__
//        for (int x = 0; x < 15; x++) {
//            if (payload[x] == 0x49 && payload[x+1] == 0x54) {
//                printf("\n[Stage 2: Encode Block] Target String bypassing encoder!\n");
//            }
//        }
//#endif
	len_stream_out.write(payload);


    }
    
}


// =========================================================
// Stage 3-1: Stack Process (Optimized for Timing & Area)
// =========================================================
void stack_process(
    hls::stream<FieldRec> &pass_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<hls::vector<byte,16>> &len_stream, 
    
    // [Merged Stream Output]
    hls::stream<CompactMergedData> &merged_stream,

    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT],
    u32 num_fields
) {
#pragma HLS INLINE off

    sublen_type size_accum_stack[MAX_STACK_DEPTH]; 
    ap_uint<5> key_len_stack[MAX_STACK_DEPTH];     
#pragma HLS ARRAY_PARTITION variable=size_accum_stack complete
#pragma HLS ARRAY_PARTITION variable=key_len_stack complete

    ap_uint<4> stack_ptr = 0;
    
    // Accumulate in a register to break read-modify-write dependency
    sublen_type running_accum = 0; 
    u32 pairs = num_fields;
    
    

PROCESS_LOOP:
    for (u32 k = 0; k < pairs; ++k) {
#pragma HLS PIPELINE II=1

        FieldRec in_fr = pass_stream.read();
        EncodedField in_ef = encoded_stream.read();
        hls::vector<byte,16> in_chunk = len_stream.read();

        // ---------------------------------------------------------
        // PACKING LOGIC: Combine into CompactMergedData
        // ---------------------------------------------------------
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

        // Write to merged stream
        merged_stream.write(cm_data);
   
        // ---------------------------------------------------------
        // STACK LOGIC
        // ---------------------------------------------------------
        if (in_fr.present == 0 && !in_ef.is_end) { 
            continue;
        }

        sublen_type current_item_size = in_ef.key_val_len;
        if (in_ef.is_len_delim && !in_ef.is_start) {
            current_item_size += (u32)in_fr.len; 
        }

        bool is_start = in_ef.is_start;
        bool is_end = in_ef.is_end;

        if (is_start) {
            // Push
            if (stack_ptr < MAX_STACK_DEPTH - 1) {
                size_accum_stack[stack_ptr] = running_accum;
                stack_ptr++;
               
                key_len_stack[stack_ptr] = in_ef.key_val_len;
                running_accum = 0; 
            }
        } 
        else if (is_end) {
            // Pop
            if (stack_ptr > 0) {
                
                sublen_type nested_payload_size = running_accum;
                sublen_type my_key_len = key_len_stack[stack_ptr];

                // Write length to side channel streams
                switch(stack_ptr) {
                    case 1: len_streams[0].write(nested_payload_size); break;
                    case 2: len_streams[1].write(nested_payload_size); break;
                    case 3: len_streams[2].write(nested_payload_size); break;
                    case 4: len_streams[3].write(nested_payload_size); break;
                    case 5: len_streams[4].write(nested_payload_size); break;
                    case 6: len_streams[5].write(nested_payload_size); break;
                    case 7: len_streams[6].write(nested_payload_size); break;
                    case 8: len_streams[7].write(nested_payload_size); break;
                    case 9: len_streams[8].write(nested_payload_size); break;
                    case 10: len_streams[9].write(nested_payload_size); break;
                    case 11: len_streams[10].write(nested_payload_size); break;
                    case 12: len_streams[11].write(nested_payload_size); break;
                    case 13: len_streams[12].write(nested_payload_size); break;
                    case 14: len_streams[13].write(nested_payload_size); break;
                    default: break; 
                }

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


void int_wfifo(
	hls::stream<CompactMergedData> & int_wstream,
	hls::stream<CompactMergedData> & int_stream,
	hls::stream<ap_uint<1>> & type_stream,
	hls::stream<CompactMergedDataExt> & ext_wstream,
	hls::stream<ap_uint<1>> & ext_wfifo_done,
    u32 num_fields
){
	ap_uint<2> state = 0; //0: int_fifo, 1: ext_fifo, 2: ext_fifo_zero
	bool stream_data_valid = false;
	CompactMergedData stream_data;
	bool int_stream_full = false;
	ap_uint<LEFBL> ext_num = 0;

	bool loop_done = false;
	bool loop_done_1d = false;
	bool loop_done_temp = false;
	u32 field_cnt = 0;



INT_WFIFO_LOOP:
	while(loop_done_1d == false){
#pragma HLS PIPELINE II=1
		loop_done_1d = loop_done;

		if( state == 2 || (state == 1 && stream_data_valid == true) ){
			CompactMergedDataExt stream_data_ext;
			stream_data_ext.data = stream_data;
			if( state == 2 ){
				stream_data_ext.is_valid = 0;
			}
			else{
				stream_data_ext.is_valid = 1;
				type_stream.write(1);
				stream_data_valid = false;
				field_cnt++;
			}
			ext_wstream.write(stream_data_ext);
			ext_num++;

			if( ext_num == EXT_FIFO_BURSTLEN ){
				ext_num = 0;
				state = 0;
				if( state == 1 && loop_done_temp == true ){
					loop_done = true;
				}
			}
			else if( stream_data.is_end == true || loop_done_temp == true ){ // if state == 1 && stream_data_valid == true
				state = 2;
			}
		}
		else if( state == 0 ){
			if ( field_cnt == num_fields ){
				loop_done = true;
			}
			else if( int_stream_full == true ){
				ext_wfifo_done.write(0);
				state = 1;
			}
			else if ( stream_data_valid == true ){
				if ( loop_done_temp == true ){
					loop_done = true;
				}

				field_cnt++;
				
				int_stream.write(stream_data);
				type_stream.write(0);
				stream_data_valid = false;
			}
		}
	
		if( stream_data_valid == false ){
			stream_data_valid = int_wstream.read_nb(stream_data);
		}
	
		if( field_cnt + 1 == num_fields ){
			loop_done_temp = true;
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

void int_rfifo(
	hls::stream<CompactMergedData> & int_rstream,
	hls::stream<CompactMergedData> & int_stream,
	hls::stream<ap_uint<1>> & type_stream,
	hls::stream<CompactMergedData> & ext_rstream,
    u32 num_fields
){
	u32 field_cnt = 0;



INT_RFIFO_LOOP:
	while(field_cnt < num_fields){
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
			field_cnt++;
		}
	}
 


}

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
			if(loop_done_temp == 1 ){
				loop_done = true;
			}
			else{
				ap_uint<LEFBL> valid_num = 0;
EXT_WFIFO_LOOP:
				for( int i = 0; i < EXT_FIFO_BURSTLEN; i++ ){
#pragma HLS pipeline II=1
					CompactMergedDataExt stream_data = ext_wstream.read();
	
					ap_uint<512> ext_data = (
						ap_uint<181>(0),       // Zero-padding 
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
	ext_len.write(0); //loop_done					  //
}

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
					stream_data.chunk[0]  = ext_data(211, 204);
          stream_data.chunk[1]  = ext_data(219, 212);
          stream_data.chunk[2]  = ext_data(227, 220);
          stream_data.chunk[3]  = ext_data(235, 228);
          stream_data.chunk[4]  = ext_data(243, 236);
          stream_data.chunk[5]  = ext_data(251, 244);
          stream_data.chunk[6]  = ext_data(259, 252);
          stream_data.chunk[7]  = ext_data(267, 260);
          stream_data.chunk[8]  = ext_data(275, 268);
          stream_data.chunk[9]  = ext_data(283, 276);
          stream_data.chunk[10] = ext_data(291, 284);
          stream_data.chunk[11] = ext_data(299, 292);
          stream_data.chunk[12] = ext_data(307, 300);
          stream_data.chunk[13] = ext_data(315, 308);
          stream_data.chunk[14] = ext_data(323, 316);
          stream_data.chunk[15] = ext_data(331, 324);

					if( i < valid_num ){
						ext_rstream.write(stream_data);
					}
				}
				rptr++;
			}
		}
	}
}

// =========================================================
// Stage 3-2: Stack Flush (Unpacking & Update Logic)
// =========================================================
void stack_flush(
    // [Merged Stream Input]
    hls::stream<CompactMergedData> &merged_stream,
    
    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT],
    hls::stream<FieldRec> &out_fr_stream,
    hls::stream<EncodedField> &out_ef_stream,
    hls::stream<hls::vector<byte,16>> &out_len_stream,
    u32 num_fields
) {
#pragma HLS INLINE off 

    ap_uint<4> stack_ptr = 0;
    u32 pairs = num_fields;
    


FLUSH_LOOP:
    for (u32 k = 0; k < pairs; k++) {
#pragma HLS PIPELINE II=1

        // ---------------------------------------------------------
        // UNPACKING LOGIC: Restore FieldRec/EncodedField
        // ---------------------------------------------------------
        CompactMergedData cm_data = merged_stream.read();
        
        FieldRec fr;
        EncodedField ef;
        hls::vector<byte,16> chunk = cm_data.chunk;

        // Restore FieldRec
        fr.present   = (byte)cm_data.present;
        fr.ftype     = (byte)cm_data.ftype;
        fr.is_start  = (bool)cm_data.is_start;
        fr.is_end    = (bool)cm_data.is_end;
        fr.len       = cm_data.len;
        // Zero out unused fields
        fr.d0 = 0; fr.d1 = 0; fr.field_num = 0; fr.varint_type = 0;

        // Restore EncodedField
        ef.is_start     = (bool)cm_data.is_start;
        ef.is_end       = (bool)cm_data.is_end;
        ef.is_len_delim = (bool)cm_data.is_len_delim;
        ef.key_val_len  = cm_data.key_val_len;
        
        // Expand key_val_buf (ap_uint<120> -> byte array)
        for(int b=0; b<20; b++) {
            #pragma HLS UNROLL
            ef.key_val_buf[b] = cm_data.key_val_buf.range(b*8+7, b*8);
        }

        // ---------------------------------------------------------
        // LENGTH UPDATE LOGIC
        // ---------------------------------------------------------
        if (ef.is_start) {
            if (stack_ptr < MAX_STACK_DEPTH - 1) {
                stack_ptr++;

                sublen_type real_len;
                

                
                // Read calculated length from side channel
                switch(stack_ptr) {
                    case 1: real_len = len_streams[0].read(); break;
                    case 2: real_len = len_streams[1].read(); break;
                    case 3: real_len = len_streams[2].read(); break;
                    case 4: real_len = len_streams[3].read(); break;
                    case 5: real_len = len_streams[4].read(); break;
                    case 6: real_len = len_streams[5].read(); break;
                    case 7: real_len = len_streams[6].read(); break;
                    case 8: real_len = len_streams[7].read(); break;
                    case 9: real_len = len_streams[8].read(); break;
                    case 10: real_len = len_streams[9].read(); break;
                    case 11: real_len = len_streams[10].read(); break;
                    case 12: real_len = len_streams[11].read(); break;
                    case 13: real_len = len_streams[12].read(); break;
                    case 14: real_len = len_streams[13].read(); break;
                    default: real_len = 0; break; 
                }
                
              

                int key_len = ef.key_val_len;
                int new_val_len = get_varint_len(real_len);

                // Re-encode header with new length
                ap_uint<160> key_buf_raw = 0;
                for(int b=0; b<20; b++) { 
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

//#ifndef __SYNTHESIS__
//        if (ef.key_val_len > 0 && (ef.key_val_buf[0] == 0x12 || ef.key_val_buf[0] == 0x3a)) {
//            printf("\n[Stage 3: Stack Flush] Found M12.f1(0x12) or f2(0x3a) signature!\n");
//            printf("  -> Passed valid length: %d bytes\n", (int)ef.key_val_len);
//            printf("  -> 20B Buffer Dump: ");
//            for(int x=0; x<20; x++) {
//                if (x == ef.key_val_len) printf("| "); 
//                printf("%02x ", (unsigned int)ef.key_val_buf[x]);
//            }
//            printf("\n");
//        }
//#endif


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
            if (stack_ptr > 0) {
                stack_ptr--;
            }
        }


        out_fr_stream.write(fr);
        out_ef_stream.write(ef);
//#ifndef __SYNTHESIS__
//        for (int x = 0; x < 15; x++) {
//            if (chunk[x] == 0x49 && chunk[x+1] == 0x54) {
//                printf("\n[Stage 3: Stack Flush] Target String survived Ext FIFO!\n");
//            }
//        }
//#endif
        out_len_stream.write(chunk);
    }
  
}

// =========================================================
// Stage 4: Merge Block
// =========================================================

void merge_block(
    hls::stream<FieldRec> &fr_stream,
    hls::stream<EncodedField> &ef_stream,
    hls::stream<hls::vector<byte,16>> &len_stream, 
    hls::stream<OutputData> & output_stream,
    u32 num_fields
) {
    ap_uint<288> shift_buffer = 0; //36B

    u32 byte_count = 0;
    hls::vector<byte,16> out_vec_local;
    ap_uint<1> state = 0;
   
    u32 remaining_len = 0; 

    // Placeholder for writing output length (first 16 bytes)
    {
        OutputData data;
        data.is_end = false;
        for(int k=0; k<16; k++) {
#pragma HLS UNROLL
            data.output[k] = 0;
        }
        output_stream.write(data);
    }
    u32 blk_count_total = 1;
    
    //u32 i = 0;
    //bool do_read = true;

MERGE_LOOP:
    //while( i < num_fields ){
    for(u32 i = 0; i < num_fields; i++){
#pragma HLS PIPELINE II=1 style=stp

        ap_uint<288> shift_buffer_temp = shift_buffer; // 36B

				//if( do_read == true ){
            FieldRec fr = fr_stream.read();
            EncodedField ef = ef_stream.read();
            hls::vector<byte,16> chunk = len_stream.read();
            
            if (state != 0 || !fr.is_end){                
                switch(state) {
                    case 0: { // Header State
                        for(int j = 0; j < 36; j++){
                            if( byte_count <= j && j < byte_count + 20 ){
                                shift_buffer_temp.range(j*8 + 7, j*8) = ef.key_val_buf[j - byte_count];
                            }
                            else{
                                shift_buffer_temp.range(j*8 + 7, j*8) = shift_buffer.range(j*8 + 7, j*8);
                            }
                        }

                        byte_count += ef.key_val_len;
                
                        // State Transition Logic
                        if (fr.is_start) {
                            state = 0;
                        } else if (fr.present == 0) {
                            state = 0;
                        } else if (fr.ftype == 0) {
                            state = 0; 
                        } else if (fr.ftype == 2 && fr.len > 0) {
                            state = 1; 
                            remaining_len = fr.len; 
                        } else {
                            state = 0;
                        }
                        break;
                    }
                    default: { // Data State                
                        for(int j = 0; j < 36; j++){
                            if( byte_count <= j && j < byte_count + 16 ){
                                shift_buffer_temp.range(j*8 + 7, j*8) = chunk[j - byte_count];
                            }
                            else{
                                shift_buffer_temp.range(j*8 + 7, j*8) = shift_buffer.range(j*8 + 7, j*8);
                            }
                        }
                       
//#ifndef __SYNTHESIS__
//                        for (int x = 0; x < 15; x++) {
//                            if (chunk[x] == 0x49 && chunk[x+1] == 0x54) {
//                                printf("\n[Stage 4: Merge Block] Merging Target String ('ITz...') into Shift Buffer!\n");
//                                printf("  -> Incoming Chunk: [ ");
//                                for (int k = 0; k < 16; k++) printf("%02x ", (unsigned int)chunk[k]);
//                                printf("]\n");
//                                printf("  -> Current byte_count (offset): %d\n", (int)byte_count);
//                                printf("  -> remaining_len BEFORE logic: %d\n", (int)remaining_len);
//                            }
//                        }
//#endif
                        if( remaining_len > 16 ){
                            byte_count += 16;
                            remaining_len -= 16;
                            state = 1;
                        }
                        else{
                            byte_count += remaining_len;
                            remaining_len = 0;
                            state = 0;
                        }
                
                        break;
                    }
                }
            }
        //    i++;
        //}
        //else{
        //    shift_buffer_temp = shift_buffer;
        //} 
        
        //if( byte_count >= 32 ){
        //    do_read = false;
        //}                
        //else{
        //    do_read = true;
        //}

        if( byte_count >= 16) {
        	  shift_buffer.range(287, 160) = 0;
            shift_buffer.range(159, 0) = shift_buffer_temp.range(287, 128);
        }
        else{
            shift_buffer = shift_buffer_temp;
        }
        
        // Flush 16 Bytes (128 bits) to Output Memory
        if (byte_count >= 16) {
            ap_uint<128> out_bits = shift_buffer_temp.range(127, 0); 
            for(int k=0; k<16; k++) {
                #pragma HLS UNROLL
                out_vec_local[k] = out_bits.range(k*8+7, k*8);
            }
        
            OutputData data;
            data.is_end = false;
            data.output = out_vec_local;
            output_stream.write(data);
            blk_count_total++;
        
            byte_count -= 16;
        } 
    }
    
    // Flush remaining bytes in the buffer
    if (byte_count > 0) {
         ap_uint<128> out_bits = shift_buffer.range(127, 0);
         for(int k=0; k<16; k++) {
             #pragma HLS UNROLL
             out_vec_local[k] = out_bits.range(k*8+7, k*8);
         }

         OutputData data;
         data.is_end = false;
         data.output = out_vec_local;
         output_stream.write(data);
         blk_count_total++;
    }

    // Zero-padding loop to match burst alignment
    ZEROPAD_LOOP:
    for(int i = 0; i < (WRITE_BURSTLEN - (blk_count_total % WRITE_BURSTLEN)); i++ ){
#pragma HLS PIPELINE II=1
        OutputData data;
        data.is_end = true;
        for(int k=0; k<16; k++) {
#pragma HLS UNROLL
            data.output[k] = 0;
        }
        output_stream.write(data);
    }    
}

void output_write(
    hls::stream<OutputData> & output_stream,
    hls::vector<byte,16>* out_array
) {
    bool loop_end = false;
    int burst_num = 0;
    int valid_num = 0;

    while ( loop_end == false ){
OUTPUT_WRITE_LOOP:
        for(u32 i = 0; i < WRITE_BURSTLEN; i++){
#pragma HLS pipeline II = 1
            OutputData data = output_stream.read();
            out_array[burst_num*WRITE_BURSTLEN + i] = data.output;
            if( data.is_end == false ){
                valid_num++;
            }
            else{
                loop_end = true;
            }
        }
        burst_num++;
    }

    // Write total output size to the beginning
   {
    hls::vector<byte,16> data;
    u32 length_val = valid_num - 1;
    
    data[0] = length_val.range(7, 0);
    data[1] = length_val.range(15, 8);
    data[2] = length_val.range(23, 16);
    data[3] = length_val.range(31, 24);

    for(int k=4; k<16; k++) {
    #pragma HLS UNROLL
        data[k] = 0;
    }
    out_array[0] = data;
   }
}


void serialize_single_iter(
    hls::vector<byte,16>* in_array,  
    hls::vector<byte,16>* out_array, 
	ap_uint<512>* ext_read,
	ap_uint<512>* ext_write,
    u32 num_fields,
	u32 blk_logsize
) {
#pragma HLS INLINE off

#pragma HLS DATAFLOW

    // 1. Read -> Encode
    hls::stream<FieldRec> rec_stream("rec_stream");
#pragma HLS STREAM variable=rec_stream depth=2
    hls::stream<hls::vector<byte,16>> len_stream_read("len_stream_read");
#pragma HLS STREAM variable=len_stream_read depth=2

    // 2. Encode -> Stack Process
    hls::stream<FieldRec> pass_stream("pass_stream");
#pragma HLS STREAM variable=pass_stream depth=8
    hls::stream<EncodedField> enc_stream("enc_stream");
#pragma HLS STREAM variable=enc_stream depth=8
    hls::stream<hls::vector<byte,16>> len_stream_enc("len_stream_enc"); 
#pragma HLS STREAM variable=len_stream_enc depth=8

    // 3. Stack Process -> Stack Flush
    // [Merged Stream using Optimized Struct]
    //hls::stream<CompactMergedData> merged_stream("merged_stream");
    //#pragma HLS STREAM variable=merged_stream depth=MAX_SUBBUF_SIZE
    //#pragma HLS bind_storage variable=merged_stream type=fifo impl=uram
    
    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT];
#pragma HLS STREAM variable=len_streams depth=512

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

    // 4. Stack Flush -> Merge
    hls::stream<FieldRec> fr_final("fr_final");
#pragma HLS STREAM variable=fr_final depth=2
    hls::stream<EncodedField> ef_final("ef_final");
#pragma HLS STREAM variable=ef_final depth=2
    hls::stream<hls::vector<byte,16>> len_final("len_final"); 
#pragma HLS STREAM variable=len_final depth=2

    hls::stream<OutputData> output_stream;
#pragma HLS STREAM variable=output_stream depth=WRITE_BUFFER_SIZE

    // --- Execution Pipeline ---

    read_block(in_array, rec_stream, len_stream_read, num_fields, blk_logsize);
    encode_block_wrapper(rec_stream, enc_stream, pass_stream, len_stream_read, len_stream_enc, num_fields);
    stack_process(pass_stream, enc_stream, len_stream_enc, int_wstream, len_streams, num_fields);

    int_wfifo(int_wstream, int_stream, type_stream, ext_wstream, ext_wfifo_done, num_fields);
    int_rfifo(int_rstream, int_stream, type_stream, ext_rstream, num_fields);
    ext_wfifo(ext_write, ext_wstream, ext_len, ext_wfifo_done);
    ext_rfifo(ext_read, ext_rstream, ext_len);

    stack_flush(int_rstream, len_streams, fr_final, ef_final, len_final, num_fields);
    merge_block(fr_final, ef_final, len_final, output_stream, num_fields);
      
    output_write( output_stream, out_array );
}


void serialize(
    hls::vector<byte,16>* in_array,  
    hls::vector<byte,16>* out_array, 
	ap_uint<512>* ext_read,
	ap_uint<512>* ext_write,
    u32 num_fields,
	u32 blk_logsize,
    u32 num_iterations
) {
    
    for (u32 iter = 0; iter < num_iterations; iter++) {
        serialize_single_iter(in_array, out_array, ext_read, ext_write, num_fields, blk_logsize);
    }
}

extern "C" void serialize_multipe(
    hls::vector<byte,16>* in0,  hls::vector<byte,16>* out0,  ap_uint<512>* ext_read0,  ap_uint<512>* ext_write0,
    hls::vector<byte,16>* in1,  hls::vector<byte,16>* out1,  ap_uint<512>* ext_read1,  ap_uint<512>* ext_write1,
    hls::vector<byte,16>* in2,  hls::vector<byte,16>* out2,  ap_uint<512>* ext_read2,  ap_uint<512>* ext_write2,
    hls::vector<byte,16>* in3,  hls::vector<byte,16>* out3,  ap_uint<512>* ext_read3,  ap_uint<512>* ext_write3,
    hls::vector<byte,16>* in4,  hls::vector<byte,16>* out4,  ap_uint<512>* ext_read4,  ap_uint<512>* ext_write4,
    hls::vector<byte,16>* in5,  hls::vector<byte,16>* out5,  ap_uint<512>* ext_read5,  ap_uint<512>* ext_write5,
    hls::vector<byte,16>* in6,  hls::vector<byte,16>* out6,  ap_uint<512>* ext_read6,  ap_uint<512>* ext_write6,
    hls::vector<byte,16>* in7,  hls::vector<byte,16>* out7,  ap_uint<512>* ext_read7,  ap_uint<512>* ext_write7,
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
    u32 blk_logsize, u32 num_iterations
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

    #pragma HLS DATAFLOW
    serialize(in0,  out0,  ext_read0,  ext_write0,  n0,  blk_logsize, num_iterations);
    serialize(in1,  out1,  ext_read1,  ext_write1,  n1,  blk_logsize, num_iterations);
    serialize(in2,  out2,  ext_read2,  ext_write2,  n2,  blk_logsize, num_iterations);
    serialize(in3,  out3,  ext_read3,  ext_write3,  n3,  blk_logsize, num_iterations);
    serialize(in4,  out4,  ext_read4,  ext_write4,  n4,  blk_logsize, num_iterations);
    serialize(in5,  out5,  ext_read5,  ext_write5,  n5,  blk_logsize, num_iterations);
    serialize(in6,  out6,  ext_read6,  ext_write6,  n6,  blk_logsize, num_iterations);
    serialize(in7,  out7,  ext_read7,  ext_write7,  n7,  blk_logsize, num_iterations);
    
    serialize(in8,  out8,  ext_read8,  ext_write8,  n8,  blk_logsize, num_iterations);
    serialize(in9,  out9,  ext_read9,  ext_write9,  n9,  blk_logsize, num_iterations);
    serialize(in10, out10, ext_read10, ext_write10, n10, blk_logsize, num_iterations);
    serialize(in11, out11, ext_read11, ext_write11, n11, blk_logsize, num_iterations);
    serialize(in12, out12, ext_read12, ext_write12, n12, blk_logsize, num_iterations);
    serialize(in13, out13, ext_read13, ext_write13, n13, blk_logsize, num_iterations);
    serialize(in14, out14, ext_read14, ext_write14, n14, blk_logsize, num_iterations);
    serialize(in15, out15, ext_read15, ext_write15, n15, blk_logsize, num_iterations);
}

