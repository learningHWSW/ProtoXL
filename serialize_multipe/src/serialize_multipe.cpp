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

//const int MAX_SUBBUF_SIZE = 65536; 
const int MAX_SUBBUF_SIZE = 20000; 
const int SUBLEN = 32; 
using sublen_type = ap_uint<SUBLEN>;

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
    byte key_val_buf[15];
    ap_uint<4> key_val_len;
    bool is_len_delim;         
    u32 str_len;       
    bool is_start;
    bool is_end;
};

struct LengthUpdate {
    u16 index; 
    u32 len;   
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

static ap_uint<4> get_varint_len(u64 val) {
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
    ap_uint<13> count = 0;
    ap_uint<2> state = 0; 
    FieldRec fr1;

READ_LOOP:
    for (u16 i = 0; i < pairs; ++i) {
    #pragma HLS PIPELINE II=1

        byte buf16[16];
        #pragma HLS ARRAY_PARTITION variable=buf16 complete

        for (int j = 0; j < 16; j++) {
        #pragma HLS UNROLL
            buf16[j] = field_array[vec_idx][j];
        }

              
        // 1. Header (Bytes 0-3)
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

       
        switch (state) {
            case 0: { 
                // count uses 32-bit len
                count = (fr1.len + 15) >> 4; 
                for (int k = 0; k < 16; k++) {
                    #pragma HLS UNROLL
                    tmp_vec16[k] = 0;
                }
                if (fr1.present == 0) state = 2;
                else if (fr1.ftype == 0) state = 0; 
                else if (fr1.ftype == 2 && fr1.len > 0) state = 1; 
                else state = 0; 
                break;
            }
            case 1: {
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
            case 2: break;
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

    if (fr.is_start)         wire_type = 2;
    else if (fr.ftype == 2)  wire_type = 2;
    else if (fr.ftype == 1)  wire_type = 1;
    else if (fr.ftype == 5)  wire_type = 5;
    else                     wire_type = 0;

    u64 key = ((u64)fr.field_num << 3) | wire_type;
    u64 val_raw = 0;
    bool is_len_delim = (wire_type == 2);
    bool is_fixed     = (wire_type == 1 || wire_type == 5);
     
    if (fr.is_start) val_raw = 0; 
    else if (is_len_delim) val_raw = (u64)fr.len;
    else if (wire_type == 0) { 
        u64 value64 = (((u64)fr.d1) << 32) | fr.d0;

        if (fr.varint_type == 2) { // int32
             ap_int<32> val32 = (ap_int<32>)fr.d0;
             if (val32 < 0) {
                 val_raw = (u64)((ap_int<64>)val32); // Sign extension to 64-bit
             } else {
                 val_raw = (u64)val32;
             }
        }
        else if (fr.varint_type == 4) val_raw = zigzag32((ap_int<32>)value64);
        else if (fr.varint_type == 5) val_raw = zigzag64((ap_int<64>)value64);
        else val_raw = value64;
    } 
    else if (wire_type == 1) val_raw = (((u64)fr.d1) << 32) | fr.d0;
    else if (wire_type == 5) val_raw = (u64)fr.d0;
   
    int key_len = get_varint_len(key);
    int val_len = 0;

    if (fr.is_start) val_len = 0; 
    else if (is_fixed) val_len = (wire_type == 1) ? 8 : 4;
    else val_len = get_varint_len(val_raw);
    
    int total_len = key_len + val_len;

    ap_uint<80> key_encoded = 0; 
    for (int i = 0; i < 10; i++) {
        #pragma HLS UNROLL
        if (i < key_len) {
            ap_uint<7> chunk = (key >> (i * 7)) & 0x7F;
            bool is_last = (i == key_len - 1);
            key_encoded.range(i*8 + 7, i*8) = chunk | (is_last ? 0 : 0x80);
        }
    }

    ap_uint<80> val_encoded = 0;
    if (!fr.is_start) { 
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

    ap_uint<120> buffer = 0;
    buffer = key_encoded;
    ap_uint<120> val_shifted = (ap_uint<120>)val_encoded;
    val_shifted = val_shifted << (key_len * 8); 
    buffer |= val_shifted;

    for (int i = 0; i < 15; i++) {
        #pragma HLS UNROLL
        ef.key_val_buf[i] = buffer.range(i*8 + 7, i*8);
    }

    ef.key_val_len  = total_len;
    ef.is_len_delim = is_len_delim; 
 
    ef.str_len      = (fr.is_start) ? (u32)0 : (u32)fr.len; 
    
    ef.is_start     = fr.is_start;
    ef.is_end       = fr.is_end;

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
     
    ENCODE_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
        FieldRec fr = rec_stream.read();
        hls::vector<byte,16> payload = len_stream_in.read();
        
        EncodedField ef;


        if (fr.present == 0) {
            ef.key_val_len = 0;
            ef.str_len = 0;
            ef.is_len_delim = false;
            ef.is_start = false;
            ef.is_end = false;
            for(int i=0; i<15; i++) {
                #pragma HLS UNROLL
                ef.key_val_buf[i] = 0;
            }
        } else {
            ef = encode_field(fr);
        }
       
    
        encoded_stream.write(ef);
        pass_stream.write(fr);
        len_stream_out.write(payload);
    }
}


// =========================================================
// Stage 3-1: Stack Process
// =========================================================
void stack_process(
    hls::stream<FieldRec> &pass_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<hls::vector<byte,16>> &len_stream, 
    
    hls::stream<FieldRec> & fr_stream,
    hls::stream<EncodedField> & ef_stream,
    hls::stream<hls::vector<byte,16>> & chunk_stream,

    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT],

    u32 num_fields
) {
#pragma HLS INLINE off

    sublen_type size_accum_stack[MAX_STACK_DEPTH]; 
    ap_uint<4> key_len_stack[MAX_STACK_DEPTH];    
#pragma HLS ARRAY_PARTITION variable=size_accum_stack complete
#pragma HLS ARRAY_PARTITION variable=key_len_stack complete

    sublen_type stack_ptr = 0;
    
    // Added a register variable to store the current accumulated value.
    // This removes the delay caused by reading/writing to memory (array) every cycle.
    sublen_type running_accum = 0; 
    
    u32 pairs = num_fields;

PROCESS_LOOP:
    for (int k = 0; k < pairs; ++k) {
#pragma HLS PIPELINE II=1 

        FieldRec in_fr = pass_stream.read();
        EncodedField in_ef = encoded_stream.read();
        hls::vector<byte,16> in_chunk = len_stream.read();

        // Pass data sequentially
        fr_stream.write(in_fr);
        ef_stream.write(in_ef);
        chunk_stream.write(in_chunk);
   
        if (in_fr.present == 0) {
            continue;
        }

        // Calculate size of current item
        sublen_type current_item_size = in_ef.key_val_len;
        if (in_ef.is_len_delim && !in_ef.is_start) {
            current_item_size += in_ef.str_len;
        }

        // Stack Logic
        if (in_ef.is_start) {
            // New submessage (Push)
            if (stack_ptr < MAX_STACK_DEPTH - 1) {
                // Backup the parent's current accumulated size to the stack
                size_accum_stack[stack_ptr] = running_accum;
                
                stack_ptr++;
                key_len_stack[stack_ptr] = in_ef.key_val_len;
                
                // Reset the register for the new child message
                running_accum = 0; 
            }
        } 
        else if (in_ef.is_end) {
            // End of submessage (Pop)
            if (stack_ptr > 0) {
                // The current register value holds the total size of the sub-message
                sublen_type nested_payload_size = running_accum;
                sublen_type my_key_len = key_len_stack[stack_ptr];

                switch(stack_ptr) {
                    case 1: len_streams[0].write(nested_payload_size); break;
                    case 2: len_streams[1].write(nested_payload_size); break;
                    case 3: len_streams[2].write(nested_payload_size); break;
                    case 4: len_streams[3].write(nested_payload_size); break;
                    default: break; 
                }

                stack_ptr--;

                sublen_type my_varint_len = get_varint_len(nested_payload_size);
                sublen_type total_nested_size = my_key_len + my_varint_len + nested_payload_size;
                
                // Restore the parent's accumulated value from the stack
                // and add the child's total size to it.
                running_accum = size_accum_stack[stack_ptr] + total_nested_size;
            }
        } 
        else {
            // Simply accumulate to the register without array access.
            // This significantly improves the critical path.
            running_accum += current_item_size;
        }
    }
}

// =========================================================
// Stage 3-2: Stack Flush
// =========================================================
void stack_flush(
	hls::stream<FieldRec> & fr_stream,
	hls::stream<EncodedField> & ef_stream,
	hls::stream<hls::vector<byte,16>> & chunk_stream,
    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT],
    hls::stream<FieldRec> &out_fr_stream,
    hls::stream<EncodedField> &out_ef_stream,
    hls::stream<hls::vector<byte,16>> &out_len_stream,
    u32 num_fields
) {
#pragma HLS INLINE off 

	int stack_ptr = 0;
  u32 pairs = num_fields;

FLUSH_LOOP:
	for (int k = 0; k < pairs; k++) {
#pragma HLS PIPELINE II=1

		FieldRec fr = fr_stream.read();
		EncodedField ef = ef_stream.read();
		hls::vector<byte,16> chunk = chunk_stream.read();

		if (ef.is_start) {
			if (stack_ptr < MAX_STACK_DEPTH - 1) {
				stack_ptr++;

				sublen_type real_len;
				switch(stack_ptr) {
					case 1: real_len = len_streams[0].read(); break;
					case 2: real_len = len_streams[1].read(); break;
					case 3: real_len = len_streams[2].read(); break;
					case 4: real_len = len_streams[3].read(); break;
					default: real_len = 0; break; 
				}

				int key_len = ef.key_val_len;
				int new_val_len = get_varint_len(real_len);

				ap_uint<120> key_buf_raw = 0;
				for(int b=0; b<15; b++) { 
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

				ap_uint<120> new_buf = key_part | ((ap_uint<120>)len_part << (key_len * 8));

				for(int b=0; b<15; b++) { 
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
    ap_uint<256> shift_buffer = 0; 
    
    u32 byte_count = 0;
    hls::vector<byte,16> out_vec_local;
    ap_uint<2> state = 0;
   
    u32 remaining_len = 0; 

    ap_uint<128> current_data_bits = 0; 
    u32 pairs = num_fields;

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
    u16 blk_count_total = 1;

    MERGE_LOOP:
    for (u16 i = 0; i < pairs; ++i) {
    #pragma HLS PIPELINE II=1
        FieldRec fr = fr_stream.read();
        EncodedField ef = ef_stream.read();
        hls::vector<byte,16> chunk = len_stream.read();
        
        if (state == 0 && fr.is_end) continue; 

        current_data_bits = 0;
        switch(state) {
            case 0: { // Header State
                for (int j = 0; j < 16; j++) {
                    #pragma HLS UNROLL
                    if (j < ef.key_val_len) {
                        current_data_bits.range(j*8 + 7, j*8) = ef.key_val_buf[j];
                    }
                }
                
                ap_uint<256> shifted = (ap_uint<256>)current_data_bits;
                shifted = shifted << (byte_count * 8);
                shift_buffer |= shifted;
                
                byte_count += ef.key_val_len;

                // State Transition Logic
                if (fr.is_start) {
                    state = 0;
                } else if (fr.present == 0) {
                    state = 2;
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
            case 1: { // Data State
                 u32 copy_size = (remaining_len > 16) ? u32(16) : u32(remaining_len);

                 for (int j = 0; j < 16; j++) {
                    #pragma HLS UNROLL
                    if (j < copy_size) { // Mask out padding bytes
                        current_data_bits.range(j*8 + 7, j*8) = chunk[j];
                    }
                 }
                 
                 // [Optimization] Cast to 256 bits
                 ap_uint<256> shifted = (ap_uint<256>)current_data_bits;
                 shifted = shifted << (byte_count * 8);
                 shift_buffer |= shifted;
                 
                 byte_count += copy_size; 
                 remaining_len -= copy_size;

                 if (remaining_len == 0) state = 0;
                 else state = 1; // Stay in data state for next chunk

                 break;
            }
            case 2: break;
        }

        // Flush 16 Bytes (128 bits) to Output Memory if buffer has enough data
        if (byte_count >= 16) {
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

            shift_buffer = shift_buffer >> 128; 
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
		for(int i = 0; i < WRITE_BURSTLEN; i++){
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

	//write total output size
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


// -------------------------
// Top-level serialize function
// -------------------------
void serialize(
    hls::vector<byte,16>* in_array,  
    hls::vector<byte,16>* out_array, 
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
  	hls::stream<FieldRec> fr_stream;
  	hls::stream<EncodedField> ef_stream;
  	hls::stream<hls::vector<byte,16>> chunk_stream;
  	hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT];

    #pragma HLS STREAM variable=fr_stream depth=MAX_SUBBUF_SIZE
    #pragma HLS bind_storage variable=fr_stream type=fifo impl=uram
    
    #pragma HLS STREAM variable=ef_stream depth=MAX_SUBBUF_SIZE
    #pragma HLS bind_storage variable=ef_stream type=fifo impl=uram
    
    #pragma HLS STREAM variable=chunk_stream depth=MAX_SUBBUF_SIZE
    #pragma HLS bind_storage variable=chunk_stream type=fifo impl=uram
    #pragma HLS STREAM variable=len_streams depth=512

    // 4. Stack Flush -> Merge
    hls::stream<FieldRec> fr_final("fr_final");
    hls::stream<EncodedField> ef_final("ef_final");
    hls::stream<hls::vector<byte,16>> len_final("len_final"); 

	  hls::stream<OutputData> output_stream;
    #pragma HLS STREAM variable=output_stream depth=WRITE_BUFFER_SIZE

    // --- Execution Pipeline ---

    // 1. Read Block 
    read_block(in_array, rec_stream, len_stream_read, num_fields);

    // 2. Encode Block 
    encode_block_wrapper(rec_stream, enc_stream, pass_stream, len_stream_read, len_stream_enc, num_fields);

    // 3. Stack Process
    stack_process(pass_stream, enc_stream, len_stream_enc,
				  fr_stream, ef_stream, chunk_stream, len_streams,
                  num_fields);

    // 4. Stack Flush
    stack_flush(fr_stream, ef_stream, chunk_stream, len_streams,
                fr_final, ef_final, len_final,
                num_fields);

    // 5. Merge Block
    merge_block(fr_final, ef_final, len_final, output_stream, num_fields);
  
	output_write( output_stream, out_array );
}



extern "C" void serialize_multipe(
    // PE 0
    hls::vector<byte,16>* in0, hls::vector<byte,16>* out0,
    // PE 1
    hls::vector<byte,16>* in1, hls::vector<byte,16>* out1,
    // PE 2
    hls::vector<byte,16>* in2, hls::vector<byte,16>* out2,
    // PE 3
    hls::vector<byte,16>* in3, hls::vector<byte,16>* out3,
    // PE 4
    hls::vector<byte,16>* in4, hls::vector<byte,16>* out4,
    // PE 5
    hls::vector<byte,16>* in5, hls::vector<byte,16>* out5,
    // PE 6
    hls::vector<byte,16>* in6, hls::vector<byte,16>* out6,
    // PE 7
    hls::vector<byte,16>* in7, hls::vector<byte,16>* out7,

    u32 n0, u32 n1, u32 n2, u32 n3,
    u32 n4, u32 n5, u32 n6, u32 n7
) {
    // Port 0~3
    #pragma HLS INTERFACE m_axi port=in0  bundle=gmem0
    #pragma HLS INTERFACE m_axi port=out0 bundle=gmem1
    #pragma HLS INTERFACE m_axi port=in1  bundle=gmem2
    #pragma HLS INTERFACE m_axi port=out1 bundle=gmem3
    #pragma HLS INTERFACE m_axi port=in2  bundle=gmem4
    #pragma HLS INTERFACE m_axi port=out2 bundle=gmem5
    #pragma HLS INTERFACE m_axi port=in3  bundle=gmem6
    #pragma HLS INTERFACE m_axi port=out3 bundle=gmem7
    #pragma HLS INTERFACE m_axi port=in4  bundle=gmem8
    #pragma HLS INTERFACE m_axi port=out4 bundle=gmem9
    #pragma HLS INTERFACE m_axi port=in5  bundle=gmem10
    #pragma HLS INTERFACE m_axi port=out5 bundle=gmem11
    #pragma HLS INTERFACE m_axi port=in6  bundle=gmem12
    #pragma HLS INTERFACE m_axi port=out6 bundle=gmem13
    #pragma HLS INTERFACE m_axi port=in7  bundle=gmem14
    #pragma HLS INTERFACE m_axi port=out7 bundle=gmem15

    // Control Interfaces (Pointers)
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

    // Control Interfaces (Scalars)
    #pragma HLS INTERFACE s_axilite port=n0 bundle=control
    #pragma HLS INTERFACE s_axilite port=n1 bundle=control
    #pragma HLS INTERFACE s_axilite port=n2 bundle=control
    #pragma HLS INTERFACE s_axilite port=n3 bundle=control
    #pragma HLS INTERFACE s_axilite port=n4 bundle=control
    #pragma HLS INTERFACE s_axilite port=n5 bundle=control
    #pragma HLS INTERFACE s_axilite port=n6 bundle=control
    #pragma HLS INTERFACE s_axilite port=n7 bundle=control
    
    #pragma HLS INTERFACE s_axilite port=return bundle=control

    
    #pragma HLS DATAFLOW
    serialize(in0, out0, n0);
    serialize(in1, out1, n1);
    serialize(in2, out2, n2);
    serialize(in3, out3, n3);
    serialize(in4, out4, n4);
    serialize(in5, out5, n5);
    serialize(in6, out6, n6);
    serialize(in7, out7, n7);
}
