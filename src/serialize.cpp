#include <ap_int.h>
#include <hls_stream.h>
#include <hls_vector.h>
#include <stdint.h>

using byte = ap_uint<8>;
using u16 = ap_uint<16>;
using u32 = ap_uint<32>;
using u64 = ap_uint<64>;
using u72 = ap_uint<72>;

struct FieldRec {
    byte present;      // 1B
    byte ftype;        // 1B
    byte varint_type;  // 1B
    u16 field_num;     // 2B
    u16 len;           // 2B
    u32 d0;            // 4B
    u32 d1;            // 4B
    u32 payload_off;   // 4B
};

// total 19B

struct EncodedField {
    byte key_val_buf[15];
    ap_uint<4> key_val_len;
    bool is_string;         
    u16 str_len;            
};


// +----------------------+
// |     FieldRec[N]      |
// | 16 bytes * N fields  |
// +----------------------+


// =========================================================
// FieldRec Structure (16 bytes per field)
// =========================================================
// Each FieldRec represents a single protobuf field after parsing.
//
// Offset | Size | Field        | Description
// -------|------|--------------|---------------------------------------
// 0x00   |  1B  | present      | 1 = field exists, 0 = missing
// 0x01   |  1B  | ftype        | Field type (e.g., varint, fixed32, fixed64, length-delimited)
// 0x02   |  1B  | varint_type  | {s, u} int32,64
// 0x03   |  2B  | field_num    | Protobuf field number (little-endian)
// 0x05   |  2B  | len          | Length of data if length-delimited, else 0
// 0x07   |  1B  | 0            |  0
// 0x08   |  8B  | data_u64     | Raw field data (up to 64-bit)
// 
// **Total = 16 bytes**

// Varint + length-delimited 
// present(1B), ftype(1B), varint_type(1B), field_num(2B), len(2B), 0(1B), data_u64(8B) = (16B), if more 8B then, +data(32B)
// {string, bytes} if more 8B then, +32B

// Architecture
// read -> encode -> merge




// read


// =========================================================
// Debug-enhanced version of read_block()
// =========================================================

void read_block(
    hls::vector<byte,32>* field_array,
    hls::stream<FieldRec> &rec_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_re, 
    u16 num_fields,
    ap_uint<13> count,
    ap_uint<2> state
) {
    const int HEADER_VECS = 1;
    u16 pairs = num_fields;
    u32 vec_idx = HEADER_VECS;
    u16 local_offset = 0;

    hls::vector<byte,32> tmp_vec32;

READ_LOOP:
    for (u16 i = 0; i < pairs; ++i) {
    #pragma HLS PIPELINE II=1

        byte buf32[32];
    #pragma HLS ARRAY_PARTITION variable=buf32 complete

        // === Stage 1: Load 32B vector ===
        for (int j = 0; j < 32; j++) {
        #pragma HLS UNROLL
            buf32[j] = field_array[vec_idx][j];
        }

        FieldRec fr1;
        fr1.present     = buf32[0];
        fr1.ftype       = buf32[1];
        fr1.varint_type = buf32[2];
        fr1.field_num   = u16(buf32[3] | (buf32[4] << 8));
        fr1.len         = u16(buf32[5] | (buf32[6] << 8));
        fr1.d0 = ((u32)buf32[8])        |
                 ((u32)buf32[9] << 8)   |
                 ((u32)buf32[10] << 16) |
                 ((u32)buf32[11] << 24);
        fr1.d1 = ((u32)buf32[12])       |
                 ((u32)buf32[13] << 8)  |
                 ((u32)buf32[14] << 16) |
                 ((u32)buf32[15] << 24);

        printf("\n[READ_BLOCK] Field %d -----------------------------\n", (int)i);
        printf(" present=%d ftype=%d varint_type=%d field_num=%d len=%d\n",
                (int)fr1.present, (int)fr1.ftype, (int)fr1.varint_type,
                (int)fr1.field_num, (int)fr1.len);
        printf(" d0=%08x d1=%08x\n", (unsigned)fr1.d0, (unsigned)fr1.d1);
        printf(" state=%d, vec_idx=%d\n", (int)state, (int)vec_idx);

        switch (state) {

        // ---------------------- STATE 0 ----------------------
        case 0: {
           
            count = 1 + ((fr1.len - 24 + 31) >> 5);
           

            printf(" [STATE0] len=%d -> count=%d\n", (int)fr1.len, (int)count);

            if (fr1.ftype == 2) {
                local_offset = 8;
                printf(" [STATE0] ftype=2 => reading payload (local_offset=%d)\n", (int)local_offset);

                for (int k = 0; k < 24; k++) {
                #pragma HLS UNROLL
                tmp_vec32[k] = buf32[local_offset + k];
                printf("tmp_vec32[%d] = buf32[%d] = %02x\n", k, local_offset + k, buf32[local_offset + k]);
                  
                }
               
                count--;
            }

            // FSM transitions
            if (fr1.present == 0) {
                state = 2;
                printf(" [STATE0] -> STATE2 (present=0)\n");
            }
            else if (fr1.ftype == 0 || (fr1.ftype == 2 && fr1.len < 24)) {
                state = 0;
                printf(" [STATE0] -> STATE0 (varint or string with less 24 len)\n");
            } 
            else if (fr1.ftype == 2 && fr1.len > 24) {
                state = 1;
                printf(" [STATE0] -> STATE1 (string/bytes)\n");
            } 
            else {
                state = 0;
                printf(" [STATE0] -> STATE0 (default)\n");
            }

            break;
        }

        // ---------------------- STATE 1 ----------------------
        case 1: {
            printf(" [STATE1] reading payload...  count=%d\n",  (int)count);
            local_offset = 0;
            
            for (int k = 0; k < 32; k++) {
            #pragma HLS UNROLL
            
                tmp_vec32[k] = buf32[local_offset + k];
                printf("tmp_vec32[%d] = buf32[%d] = %02x\n", k, local_offset + k, buf32[local_offset + k]);
            }
            count--;
            printf(" [STATE1] payload chunk read -> count=%d\n", (int)count);

            if (count == 0) {
                state = 0;
                printf(" [STATE1] -> STATE0 (payload done)\n");
            } else {
                state = 1;
                printf(" [STATE1] -> STATE1 (continue)\n");
            }

          break;
        }

        // ---------------------- STATE 2 ----------------------
        case 2: {
            printf(" [STATE2] idle, skipping field\n");
            break;
           
          }
        } // switch(state)

        vec_idx++;

        // Output to streams
        len_stream_re.write(tmp_vec32);
        rec_stream_odd.write(fr1);

        printf(" [WRITE] len_stream_re + rec_stream_odd written. vec_idx=%d\n", (int)vec_idx);
    }

    printf("[READ_BLOCK DONE] processed %d fields\n", (int)pairs);
}




u32 zigzag32(ap_int<32> val) { return (val << 1) ^ (val >> 31); }
u64 zigzag64(ap_int<64> val) { return (val << 1) ^ (val >> 63); }



EncodedField encode_field(FieldRec fr) {
    const int MAX_KEY_BYTES = 5;
    const int MAX_VAL_BYTES = 10;
    const int MAX_KEY_VAL_BYTES = MAX_KEY_BYTES + MAX_VAL_BYTES;

    EncodedField ef;
#pragma HLS ARRAY_PARTITION variable=ef.key_val_buf complete dim=1

    // 1. key : (wire_type = 0 for varint, 2 for length-delimited)
    u64 key = ((u64)fr.field_num << 3) | ((fr.ftype == 0) ? 0u : 2u);

    u64 val_to_encode = 0;
    bool is_string = (fr.ftype == 2);

    if (fr.ftype == 0) {
        // Varint 
        u64 value64 = (((u64)fr.d1) << 32) | fr.d0;
        val_to_encode = value64;
        if (fr.varint_type == 4)
            val_to_encode = zigzag32((ap_int<32>)value64);
        else if (fr.varint_type == 5)
            val_to_encode = zigzag64((ap_int<64>)value64);
    } else if (is_string) {
        // length-delimited
        val_to_encode = (u64)fr.len;
    }

    // 2. key, value(varint or len)
    ef.key_val_len = 0;
    u64 kv_array[2] = {key, val_to_encode};
    int kv_idx = 0;
    u64 current_val = kv_array[kv_idx];
    bool encoding_done = false;

ENCODE_VARINT_LOOP:
    for (int i = 0; i < MAX_KEY_VAL_BYTES; i++) {
    #pragma HLS UNROLL
        if (!encoding_done) {
            byte byte_val = current_val & 0x7F;
            current_val >>= 7;
            bool has_next = (current_val != 0);
            
    
            
            ef.key_val_buf[i] = has_next ? (byte)(byte_val | 0x80) : (byte)byte_val;
            
            ef.key_val_len = i + 1;
            

            if (!has_next) {
                          
                if (kv_idx == 0) {
                    kv_idx = 1;
                    current_val = kv_array[kv_idx];
                } else {
                    encoding_done = true;
                }
            }
        }
    }

    // 3. output
    ef.is_string = is_string;
    ef.str_len = ef.key_val_len;
    return ef;
}



// encode blocks (unchanged interface except they operate on FieldRec streams)

void encode_block_odd(
    hls::stream<FieldRec> &rec_stream_odd,
    hls::stream<EncodedField> &encoded_stream_odd,
    hls::stream<FieldRec> &pass_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_re_odd, 
    hls::stream<hls::vector<byte,32>> &len_stream_em_odd, 
    u16 num_fields
    
) {
     u16 pairs = num_fields;

ENCODE_ODD_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
	
	FieldRec fr = rec_stream_odd.read();
	EncodedField ef = encode_field(fr);
  encoded_stream_odd.write(ef);
  pass_stream_odd.write(fr);
  hls::vector<byte,32> payload = len_stream_re_odd.read();
  len_stream_em_odd.write(payload);
        
	
    }
}


void encode_block_even(
    hls::stream<FieldRec> &rec_stream_even,
    hls::stream<EncodedField> &encoded_stream_even,
    hls::stream<FieldRec> &pass_stream_even,
    hls::stream<hls::vector<byte,32>> &len_stream_re_even, 
    hls::stream<hls::vector<byte,32>> &len_stream_em_even, 
    u16 num_fields
    
) {
     u16 pairs = num_fields;

ENCODE_ODD_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
	
	FieldRec fr = rec_stream_even.read();
	EncodedField ef = encode_field(fr);
  encoded_stream_even.write(ef);
  pass_stream_even.write(fr);
  hls::vector<byte,32> payload = len_stream_re_even.read();
  len_stream_em_even.write(payload);
        
	
    }
}





void merge_block(
    hls::stream<FieldRec> &pass_stream_odd,
    hls::stream<EncodedField> &encoded_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_em,
    hls::vector<byte,32>* out_array,
    int* out_size,
    u16 num_fields,
    ap_uint<13> count,
    ap_uint<2> state
) {
    #pragma HLS inline
    const int SHIFT_REG_SIZE = 64;
    byte shift_reg[SHIFT_REG_SIZE];
    #pragma HLS ARRAY_PARTITION variable=shift_reg complete
     


    
    u16 pairs = num_fields;
    ap_uint<8> byte_count = 0;
    u16 blk_count_total = 0;
    hls::vector<byte,32> chunk;
    u16 local_len = 0;
   

    printf("=== [merge_block] START ===\n");
    printf("num_fields = %d, state = %d\n", (int)num_fields, (int)state);
    
shift_reg_reset:
    for (int j = 0; j < SHIFT_REG_SIZE; j++) {
            #pragma HLS UNROLL
                shift_reg[j] = 0;
    }

MERGE_LOOP:
    for (u16 f = 0; f < pairs; ++f) {
    #pragma HLS PIPELINE II=1

        FieldRec fr = pass_stream_odd.read();
        EncodedField ef = encoded_stream_odd.read();
        chunk = len_stream_em.read();
        
      
         
        printf("\n[merge_block] Field #%d -------------------\n", f);
        printf("  present=%d ftype=%d field_num=%d len=%d varint_type=%d\n",
               (int)fr.present, (int)fr.ftype, (int)fr.field_num, (int)fr.len, (int)fr.varint_type);
        printf("  ef.key_val_len=%d is_string=%d\n", (int)ef.key_val_len, (int)ef.is_string);
        printf("  Current byte_count(before)=%d blk_count_total=%d\n", (int)byte_count, (int)blk_count_total);
        printf("  Current state=%d\n", state);

        // === (1) Write key+val(varint or len) ===
        // === (2) If STRING, read payload from len_stream ===
      
      
     hls::vector<byte,32> out_vec;
     
switch(state) {
        
        // ---------------------- STATE 0 ----------------------
        case 0: {
        
        count = 1 + ((fr.len - 24 + 31) >> 5);
        
        OUT_LOOP_state_0:      
              for (int j = 0; j < 32; ++j) {  
                #pragma HLS UNROLL 
                bool is_key = (j < ef.key_val_len) & (fr.present == 1); 
                bool is_str = (j >= ef.key_val_len) & ((j - ef.key_val_len) < 24) & ef.is_string; 
                printf(" is_key = %d, is_str = %d\n",is_key, is_str);
                
                byte key_b = ef.key_val_buf[j]; 
                byte str_b = chunk[j - ef.key_val_len]; 
                shift_reg[byte_count + j] = (is_key ? key_b : (byte)0) | (is_str ? str_b : (byte)0); 
               
               
                printf(" out_vec[%d] = shift_reg[%d] = %02x\n", j, byte_count + j, shift_reg[j]);
                
                }
                
            count--;
            u16 capped_len = (fr.len <= 24) ? fr.len : (u16)24;
            u16 add_bytes = ef.key_val_len + (ef.is_string ? capped_len : (u16)0);
            byte_count += add_bytes;
            printf(" [state 0] byte_count = %d\n", byte_count);
            
            
            local_len = fr.len;
            
            if (byte_count >= 32) {
            hls::vector<byte,32> out_vec_local;

         
            for (int j = 0; j < 32; j++) {
            #pragma HLS UNROLL
                out_vec_local[j] = shift_reg[j];
                printf("out_vec_local[%d] = shift_reg[%d] = %02x;\n", j, j, out_vec_local[j]);
                shift_reg[j] = shift_reg[j + 32];
                printf("shift_reg[%d] = %02x\n", j, shift_reg[j]);
            }

            out_array[blk_count_total] = out_vec_local;
            blk_count_total++;

            byte_count -= 32;
            }
            
            if ((f == pairs - 1) && byte_count < 32) {
            hls::vector<byte,32> out_vec_local;

           
            for (int j = 0; j < 32; j++) {
            #pragma HLS UNROLL
                out_vec_local[j] = shift_reg[j];
            }

            out_array[blk_count_total] = out_vec_local;
            blk_count_total++;
            printf(" [last] blk_count_total = %d\n", blk_count_total);

            byte_count -= 32;
           }
           
            printf(" [state 0] byte_count = %d\n", byte_count);
                
           if (fr.present == 0) {
                state = 2;
                printf(" [STATE0] -> STATE2 (present=0)\n");
            }
            else if (fr.ftype == 0 || (fr.ftype == 2 && fr.len < 24)) {
                state = 0;
                printf(" [STATE0] -> STATE0 (varint or string with less 24 len)\n");
            } 
            else if (fr.ftype == 2 && fr.len > 24) {
                state = 1;
                printf(" [STATE0] -> STATE1 (string/bytes)\n");
            } 
            else {
                state = 0;
                printf(" [STATE0] -> STATE0 (default)\n");
            }
                  break;
        }

        // ---------------------- STATE 1 ----------------------
        case 1: {
        
       
           printf("STRING_LOOP \n");
           
        STRING_LOOP_state_1:
            for (int j = 0; j < 32; ++j) {
            #pragma HLS UNROLL
        
                shift_reg[byte_count + j] = chunk[j];
                
                printf("shift_reg[%d] = %02x\n",  j, shift_reg[byte_count + j]);
            }
            
        
            count--;
            local_len-=24;
            
            u16 capped_len = (local_len <= 32) ? local_len : (u16)32;
            byte_count += capped_len;
            
            printf(" [STATE1] payload chunk read -> count=%d\n", (int)count);
            printf(" [state 1] byte_count = %d\n", byte_count);
            
            if (byte_count >= 32) {
            hls::vector<byte,32> out_vec_local;

         
            for (int j = 0; j < 32; j++) {
            #pragma HLS UNROLL
                out_vec_local[j] = shift_reg[j];
                printf("out_vec_local[%d] = shift_reg[%d] = %02x;\n", j, j, out_vec_local[j]);
                shift_reg[j] = shift_reg[j + 32];
                printf("shift_reg[%d] = %02x\n", j, shift_reg[j]);
            }

            out_array[blk_count_total] = out_vec_local;
            blk_count_total++;
            printf(" [state 1] blk_count_total = %d\n", blk_count_total);

            byte_count -= 32;
            }
            
            printf(" [state 1] byte_count = %d\n", byte_count);
            
            
            
            if ((f == pairs - 1) && byte_count < 32) {
            hls::vector<byte,32> out_vec_local;

           
            for (int j = 0; j < 32; j++) {
            #pragma HLS UNROLL
                out_vec_local[j] = shift_reg[j];
            }

            out_array[blk_count_total] = out_vec_local;
            blk_count_total++;
            printf(" [last] blk_count_total = %d\n", blk_count_total);

            byte_count -= 32;
           }
           
        
        
        
            if (count == 0) {
                state = 0;
                printf(" [STATE1] -> STATE0 (payload done)\n");
            } else {
                state = 1;
                printf(" [STATE1] -> STATE1 (continue)\n");
            }
            break;
          }
        
       // ---------------------- STATE 2 ----------------------
       case 2: {
            printf(" [STATE2] idle, skipping field\n");
            break;
       
        }
      
}

      
        
        // === (3) Flush if 32B filled ===
        // === (4) Final flush ===
        /*
        if ((f == pairs - 1) && byte_count < 32) {
            hls::vector<byte,32> out_vec_local;

         
            for (int j = 0; j < 32; j++) {
            #pragma HLS UNROLL
                out_vec_local[j] = shift_reg[j];
            }

            out_array[blk_count_total] = out_vec_local;
            blk_count_total++;
            printf(" [last] blk_count_total = %d\n", blk_count_total);

           // byte_count -= 32;
        }*/
        
    
       
  } 

 *out_size = blk_count_total;

}





// -------------------------
// Top-level serialize function
// -------------------------
extern "C" void serialize(
    hls::vector<byte,32>* in_array,
    hls::vector<byte,32>* out_array,
    int* out_size,
    u16 num_fields
) {

#pragma HLS INTERFACE m_axi port=in_array    bundle=m0
#pragma HLS INTERFACE m_axi port=out_array   bundle=m1
#pragma HLS INTERFACE m_axi port=out_size    bundle=m2

#pragma HLS DATAFLOW
    hls::stream<FieldRec> rec_stream_odd("rec_stream_odd");
    hls::stream<EncodedField> encoded_stream_odd("encoded_stream_odd");
    hls::stream<FieldRec> pass_stream_odd("pass_stream_odd");
    hls::stream<hls::vector<byte,32>> len_stream_re("len_stream_re"); 
    hls::stream<hls::vector<byte,32>> len_stream_em("len_stream_em"); 

    
    
    ap_uint<13> count;
    ap_uint<2> state;          //0: read header, 1: read payload


    // -------------------------
    // Stage 1: Read Fields
    // -------------------------
    read_block(in_array, rec_stream_odd, len_stream_re, num_fields, count, state);

     
    // -------------------------
    // Stage 2: Encode
    // -------------------------
    encode_block_odd(rec_stream_odd, encoded_stream_odd, pass_stream_odd, len_stream_re, len_stream_em,  num_fields);


    // -------------------------
    // Stage 3: Merge -> direct gmem write
    // -------------------------
    merge_block(pass_stream_odd, encoded_stream_odd, len_stream_em, out_array, out_size,  num_fields, count, state);
   
}
