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
// Stage 1: Read Block (Round-Robin Distributor with Padding)
// =========================================================
void read_block(
    hls::vector<byte,32>* field_array,
    // Odd Output
    hls::stream<FieldRec> &rec_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_re_odd, 
    // Even Output
    hls::stream<FieldRec> &rec_stream_even,
    hls::stream<hls::vector<byte,32>> &len_stream_re_even,
    u16 num_fields // Total 32B chunks to read
) {
    // Process pairs of chunks (Odd, Even)
    //u16 pairs = (num_fields + 1) / 2;
    u16 pairs = num_fields;
    u32 vec_idx = 1; // Start after header
    u16 local_offset = 0;

    hls::vector<byte,32> tmp_vec32;
    ap_uint<13> count = 0;
    ap_uint<2> state = 0;
    
    bool check_odd = 0;
    FieldRec fr1, fr2;

READ_LOOP:
    for (u16 i = 0; i < pairs; ++i) {
    #pragma HLS PIPELINE II=1

        // ---------------------------------------------------------
        // 1. Process Chunk 1 (Odd Stream)
        // ---------------------------------------------------------
        byte buf32[32];
        #pragma HLS ARRAY_PARTITION variable=buf32 complete

        for (int j = 0; j < 32; j++) {
        #pragma HLS UNROLL
            buf32[j] = field_array[vec_idx][j];
           
        }

        
        fr1.present     = buf32[0];
        fr1.ftype       = buf32[1];
        fr1.varint_type = buf32[2];
        fr1.field_num   = u16(buf32[3] | (buf32[4] << 8));
        fr1.len         = u16(buf32[5] | (buf32[6] << 8));
        fr1.d0 = ((u32)buf32[8]) | ((u32)buf32[9] << 8) | ((u32)buf32[10] << 16) | ((u32)buf32[11] << 24);
        fr1.d1 = ((u32)buf32[12]) | ((u32)buf32[13] << 8) | ((u32)buf32[14] << 16) | ((u32)buf32[15] << 24);

        // Update State for fr1
        printf("\n[READ_BLOCK] Field %d -----------------------------\n", i);
        printf(" present=%d ftype=%d varint_type=%d field_num=%d len=%d\n", fr1.present, fr1.ftype, fr1.varint_type, fr1.field_num, fr1.len);
        printf(" d0=%08x d1=%08x\n", fr1.d0, fr1.d1);
        printf(" state=%d, vec_idx=%d\n", state, vec_idx);
        
        switch (state) {
            case 0: {
            
                printf(" [STATE0] len=%d -> count=%d\n", (int)fr1.len, (int)count);
                count = 1 + ((fr1.len - 24 + 31) >> 5);
                if (fr1.ftype == 2) {
                    local_offset = 8;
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
            case 1: {
                printf(" [STATE1] reading payload...  count=%d\n",  (int)count);
                local_offset = 0;
                for (int k = 0; k < 32; k++) {
                    #pragma HLS UNROLL
                    tmp_vec32[k] = buf32[local_offset + k];
                    printf("tmp_vec32[%d] = buf32[%d] = %02x\n", k, local_offset + k, buf32[local_offset + k]);
                }
                count--;
                if (count == 0) {
                state = 0;
                printf(" [STATE1] -> STATE0 (payload done)\n");
                } else {
                    state = 1;
                    printf(" [STATE1] -> STATE1 (continue)\n");
                }
                break;
            }
            case 2: {
              printf(" [STATE2] idle, skipping field\n");
          
              break;
            }  
        }
        
        vec_idx++;

      
          check_odd = (i % 2 != 0);
        
          if (!check_odd){
            rec_stream_even.write(fr1);
            len_stream_re_even.write(tmp_vec32);
          } else {
            rec_stream_odd.write(fr1);
            len_stream_re_odd.write(tmp_vec32);
          }
        
            
        }

        
    }



u32 zigzag32(ap_int<32> val) { return (val << 1) ^ (val >> 31); }
u64 zigzag64(ap_int<64> val) { return (val << 1) ^ (val >> 63); }



static int get_varint_len(u64 val) {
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

EncodedField encode_field(FieldRec fr) {
    #pragma HLS INLINE 

    EncodedField ef;
    

    
   
    u64 key = ((u64)fr.field_num << 3) | ((fr.ftype == 0) ? 0u : 2u);

 
    u64 val_raw = 0;
    bool is_string = (fr.ftype == 2);

    if (fr.ftype == 0) { // Varint
        u64 value64 = (((u64)fr.d1) << 32) | fr.d0;
        if (fr.varint_type == 4)
            val_raw = zigzag32((ap_int<32>)value64);
        else if (fr.varint_type == 5)
            val_raw = zigzag64((ap_int<64>)value64);
        else
            val_raw = value64;
    } else { // String Length
        val_raw = (u64)fr.len;
    }

   

    int key_len = get_varint_len(key);
    int val_len = get_varint_len(val_raw);
    int total_len = key_len + val_len;

    
    ap_uint<120> buffer = 0;

    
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
    for (int i = 0; i < 10; i++) {
        #pragma HLS UNROLL
        if (i < val_len) {
            ap_uint<7> chunk = (val_raw >> (i * 7)) & 0x7F;
            bool is_last = (i == val_len - 1);
            val_encoded.range(i*8 + 7, i*8) = chunk | (is_last ? 0 : 0x80);
        }
    }

    
    buffer = key_encoded;
    
   
    ap_uint<120> val_shifted = (ap_uint<120>)val_encoded;
    val_shifted = val_shifted << (key_len * 8); 
    buffer |= val_shifted;

    
    for (int i = 0; i < 15; i++) {
        #pragma HLS UNROLL
        ef.key_val_buf[i] = buffer.range(i*8 + 7, i*8);
    }

    ef.key_val_len = total_len;
    ef.is_string = is_string;
    ef.str_len = total_len; 

    return ef;
}


void encode_block_odd(
    hls::stream<FieldRec> &rec_stream_odd,
    hls::stream<EncodedField> &encoded_stream_odd,
    hls::stream<FieldRec> &pass_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_re_odd, 
    hls::stream<hls::vector<byte,32>> &len_stream_em_odd,
    u16 num_fields
    
) {
     u16 pairs = num_fields;
     bool check_odd = 0;

ENCODE_ODD_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
	
    check_odd = (fi % 2 != 0);
    if (check_odd){
    	FieldRec fr = rec_stream_odd.read();
    	EncodedField ef = encode_field(fr);
      encoded_stream_odd.write(ef);
      pass_stream_odd.write(fr);
      hls::vector<byte,32> payload = len_stream_re_odd.read();
      len_stream_em_odd.write(payload);
      printf("[ENCODE_BLOCK_ODD DONE] processed %d fields\n", fi);
    }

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
     bool check_odd = 0;

ENCODE_EVEN_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
    
	  check_odd = (fi % 2 != 0);
    if (!check_odd){
    	FieldRec fr = rec_stream_even.read();
    	EncodedField ef = encode_field(fr);
      encoded_stream_even.write(ef);
      pass_stream_even.write(fr);
      hls::vector<byte,32> payload = len_stream_re_even.read();
      len_stream_em_even.write(payload);
      printf("[ENCODE_BLOCK_EVEN DONE] processed %d fields\n", fi);
    }
        
	
    }
}



/*
void merge_block(
    // Odd Inputs
    hls::stream<FieldRec> &pass_stream_odd,
    hls::stream<EncodedField> &encoded_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_em_odd,
    // Even Inputs
    hls::stream<FieldRec> &pass_stream_even,
    hls::stream<EncodedField> &encoded_stream_even,
    hls::stream<hls::vector<byte,32>> &len_stream_em_even,
    // Output
    hls::vector<byte,32>* out_array,
    int* out_size,
    u16 num_fields
) {
    
    ap_uint<512> shift_buffer = 0; 
    
    
    
    u16 pairs = num_fields;
    ap_uint<8> byte_count = 0;
    u16 blk_count_total = 0;
    hls::vector<byte,32> chunk;
    u16 local_len = 0;
    hls::vector<byte,32> out_vec_local;
    ap_uint<13> count = 0;
    ap_uint<2> state = 0;
    ap_uint<256> current_data_bits = 0;
    FieldRec fr;
    EncodedField ef;
    bool check_odd = 0;
    
    

    printf("=== [merge_block] START ===\n");

MERGE_LOOP:
    for (u16 f = 0; f < pairs; ++f) {
    #pragma HLS PIPELINE II=1
    
   check_odd = (f % 2 != 0);
    if (check_odd){ 
        fr = pass_stream_odd.read();
        ef = encoded_stream_odd.read();
        chunk = len_stream_em_odd.read();

   
        current_data_bits = 0;

        switch(state) {
            case 0: {
                count = 1 + ((fr.len - 24 + 31) >> 5);
                
                 printf("  present=%d ftype=%d field_num=%d len=%d varint_type=%d\n", (int)fr.present, (int)fr.ftype, (int)fr.field_num, (int)fr.len, (int)fr.varint_type);
                 printf("  ef.key_val_len=%d is_string=%d\n", (int)ef.key_val_len, (int)ef.is_string);
                
                
                for (int j = 0; j < 32; j++) {
                    #pragma HLS UNROLL
                    bool is_key = (j < ef.key_val_len) & (fr.present == 1);
                    bool is_str = (j >= ef.key_val_len) & ((j - ef.key_val_len) < 24) & ef.is_string;
                    printf(" is_key = %d, is_str = %d\n",is_key, is_str);
                
                    
                    byte key_b = ef.key_val_buf[j];
                    byte str_b = chunk[j - ef.key_val_len];
                    byte out_b = (is_key ? key_b : (byte)0) | (is_str ? str_b : (byte)0);

                    
                    current_data_bits.range(j*8 + 7, j*8) = out_b;
                    printf(" out_b = %02x\n",out_b);
                
                }

                
                ap_uint<512> shifted_incoming = (ap_uint<512>)current_data_bits;
                shifted_incoming = shifted_incoming << (byte_count * 8);
                
                
                shift_buffer |= shifted_incoming;

                
                u16 capped_len = (fr.len <= 24) ? fr.len : (u16)24;
                u16 add_bytes = ef.key_val_len + (ef.is_string ? capped_len : (u16)0);
                byte_count += add_bytes;
                local_len = fr.len;
                count--;
               
                
                 printf(" state = %d\n",state);                
                 printf(" byte_count = %d\n",byte_count);
                 printf(" count = %d\n",count);
                 
                
                if (fr.present == 0) state = 2;
                else if (fr.ftype == 0 || (fr.ftype == 2 && fr.len < 24)) state = 0;
                else if (fr.ftype == 2 && fr.len > 24) state = 1;
                else state = 0;
                
                break;
            }

            case 1: { // STRING_LOOP
                 
                 for (int j = 0; j < 32; j++) {
                    #pragma HLS UNROLL
                    current_data_bits.range(j*8 + 7, j*8) = chunk[j];
                    printf("chunk[%d] = %02x\n",j, chunk[j]);
                 }

                 
                 ap_uint<512> shifted_incoming = (ap_uint<512>)current_data_bits;
                 shifted_incoming = shifted_incoming << (byte_count * 8);
                 shift_buffer |= shifted_incoming;

                 count--;
                 local_len -= 24; 
                 u16 capped_len = (local_len <= 32) ? local_len : (u16)32;
                 byte_count += capped_len;
                 
                 
                 printf(" state = %d\n",state);
                 printf(" byte_count = %d\n",byte_count);
                 printf(" count = %d\n",count);
                 

                 if (count == 0) state = 0;
                 else state = 1;
                 
                 break;
            }
            case 2: break;
        }
  }else {
        
        
        fr = pass_stream_even.read();
        ef = encoded_stream_even.read();
        chunk = len_stream_em_even.read();

       
        current_data_bits = 0;

        switch(state) {
            case 0: {
                count = 1 + ((fr.len - 24 + 31) >> 5);
                
                 printf("  present=%d ftype=%d field_num=%d len=%d varint_type=%d\n", (int)fr.present, (int)fr.ftype, (int)fr.field_num, (int)fr.len, (int)fr.varint_type);
                 printf("  ef.key_val_len=%d is_string=%d\n", (int)ef.key_val_len, (int)ef.is_string);
                
                
                for (int j = 0; j < 32; j++) {
                    #pragma HLS UNROLL
                    bool is_key = (j < ef.key_val_len) & (fr.present == 1);
                    bool is_str = (j >= ef.key_val_len) & ((j - ef.key_val_len) < 24) & ef.is_string;
                    printf(" is_key = %d, is_str = %d\n",is_key, is_str);
                
                    
                    byte key_b = ef.key_val_buf[j];
                    byte str_b = chunk[j - ef.key_val_len];
                    byte out_b = (is_key ? key_b : (byte)0) | (is_str ? str_b : (byte)0);

                    
                    current_data_bits.range(j*8 + 7, j*8) = out_b;
                    printf(" out_b = %02x\n",out_b);
                
                }

                
                ap_uint<512> shifted_incoming = (ap_uint<512>)current_data_bits;
                shifted_incoming = shifted_incoming << (byte_count * 8);
                
                
                shift_buffer |= shifted_incoming;

                
                u16 capped_len = (fr.len <= 24) ? fr.len : (u16)24;
                u16 add_bytes = ef.key_val_len + (ef.is_string ? capped_len : (u16)0);
                byte_count += add_bytes;
                local_len = fr.len;
                count--;
                
                

        
                 printf(" state = %d\n",state);                
                 printf(" byte_count = %d\n",byte_count);
                 printf(" count = %d\n",count);
                 
               
                if (fr.present == 0) state = 2;
                else if (fr.ftype == 0 || (fr.ftype == 2 && fr.len < 24)) state = 0;
                else if (fr.ftype == 2 && fr.len > 24) state = 1;
                else state = 0;
                
                break;
            }

            case 1: { // STRING_LOOP
                 
                 for (int j = 0; j < 32; j++) {
                    #pragma HLS UNROLL
                    current_data_bits.range(j*8 + 7, j*8) = chunk[j];
                    printf("chunk[%d] = %02x\n",j, chunk[j]);
                 }

                 
                 ap_uint<512> shifted_incoming = (ap_uint<512>)current_data_bits;
                 shifted_incoming = shifted_incoming << (byte_count * 8);
                 shift_buffer |= shifted_incoming;

                 count--;
                 local_len -= 24; 
                 u16 capped_len = (local_len <= 32) ? local_len : (u16)32;
                 byte_count += capped_len;
                 
        
                 printf(" state = %d\n",state);
                 printf(" byte_count = %d\n",byte_count);
                 printf(" count = %d\n",count);
                 

                 if (count == 0) state = 0;
                 else state = 1;
                 
                 break;
            }
            case 2: break;
        }

       

        
     }
     
     if (byte_count >= 32 || (f == pairs - 1)) {
            
           
            ap_uint<256> out_bits = shift_buffer.range(255, 0);
            
            
            for(int k=0; k<32; k++) {
                #pragma HLS UNROLL
                out_vec_local[k] = out_bits.range(k*8+7, k*8);
            }
            
            out_array[blk_count_total] = out_vec_local;
            blk_count_total++;
            
            
            shift_buffer = shift_buffer >> 256;
            
            byte_count -= 32;
            
        }
     
    }
    *out_size = blk_count_total;
}
*/


void merge_block(
    // Odd Inputs
    hls::stream<FieldRec> &pass_stream_odd,
    hls::stream<EncodedField> &encoded_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_em_odd,
    // Even Inputs
    hls::stream<FieldRec> &pass_stream_even,
    hls::stream<EncodedField> &encoded_stream_even,
    hls::stream<hls::vector<byte,32>> &len_stream_em_even,
    // Output
    hls::vector<byte,32>* out_array,
    int* out_size,
    u16 num_fields
) {
    
    ap_uint<512> shift_buffer = 0; 
    
    
    
    u16 pairs = num_fields;
    ap_uint<8> byte_count = 0;
    u16 blk_count_total = 0;
    hls::vector<byte,32> chunk;
    u16 local_len = 0;
    hls::vector<byte,32> out_vec_local;
    ap_uint<13> count = 0;
    ap_uint<2> state = 0;
    ap_uint<256> current_data_bits = 0;
    FieldRec fr;
    EncodedField ef;
    bool check_odd = 0;
    
    

    printf("=== [merge_block] START ===\n");

MERGE_LOOP:
    for (u16 f = 0; f < pairs; ++f) {
    #pragma HLS PIPELINE II=1
    
   check_odd = (f % 2 != 0);
    if (check_odd){ 
        fr = pass_stream_odd.read();
        ef = encoded_stream_odd.read();
        chunk = len_stream_em_odd.read();
        } else{ 
               
        
        fr = pass_stream_even.read();
        ef = encoded_stream_even.read();
        chunk = len_stream_em_even.read();
        }
        

   
        current_data_bits = 0;

        switch(state) {
            case 0: {
                count = 1 + ((fr.len - 24 + 31) >> 5);
                
                 printf("  present=%d ftype=%d field_num=%d len=%d varint_type=%d\n", (int)fr.present, (int)fr.ftype, (int)fr.field_num, (int)fr.len, (int)fr.varint_type);
                 printf("  ef.key_val_len=%d is_string=%d\n", (int)ef.key_val_len, (int)ef.is_string);
                
                
                for (int j = 0; j < 32; j++) {
                    #pragma HLS UNROLL
                    bool is_key = (j < ef.key_val_len) & (fr.present == 1);
                    bool is_str = (j >= ef.key_val_len) & ((j - ef.key_val_len) < 24) & ef.is_string;
                    printf(" is_key = %d, is_str = %d\n",is_key, is_str);
                
                    
                    byte key_b = ef.key_val_buf[j];
                    byte str_b = chunk[j - ef.key_val_len];
                    byte out_b = (is_key ? key_b : (byte)0) | (is_str ? str_b : (byte)0);

                    
                    current_data_bits.range(j*8 + 7, j*8) = out_b;
                    printf(" out_b = %02x\n",out_b);
                
                }

                
                ap_uint<512> shifted_incoming = (ap_uint<512>)current_data_bits;
                shifted_incoming = shifted_incoming << (byte_count * 8);
                
                
                shift_buffer |= shifted_incoming;

                
                u16 capped_len = (fr.len <= 24) ? fr.len : (u16)24;
                u16 add_bytes = ef.key_val_len + (ef.is_string ? capped_len : (u16)0);
                byte_count += add_bytes;
                local_len = fr.len;
                count--;
               
                
                 printf(" state = %d\n",state);                
                 printf(" byte_count = %d\n",byte_count);
                 printf(" count = %d\n",count);
                 
                
                if (fr.present == 0) state = 2;
                else if (fr.ftype == 0 || (fr.ftype == 2 && fr.len < 24)) state = 0;
                else if (fr.ftype == 2 && fr.len > 24) state = 1;
                else state = 0;
                
                break;
            }

            case 1: { // STRING_LOOP
                 
                 for (int j = 0; j < 32; j++) {
                    #pragma HLS UNROLL
                    current_data_bits.range(j*8 + 7, j*8) = chunk[j];
                    printf("chunk[%d] = %02x\n",j, chunk[j]);
                 }

                 
                 ap_uint<512> shifted_incoming = (ap_uint<512>)current_data_bits;
                 shifted_incoming = shifted_incoming << (byte_count * 8);
                 shift_buffer |= shifted_incoming;

                 count--;
                 local_len -= 24; 
                 u16 capped_len = (local_len <= 32) ? local_len : (u16)32;
                 byte_count += capped_len;
                 
                 
                 printf(" state = %d\n",state);
                 printf(" byte_count = %d\n",byte_count);
                 printf(" count = %d\n",count);
                 

                 if (count == 0) state = 0;
                 else state = 1;
                 
                 break;
            }
            case 2: break;
        }
 
 

       
       

       

     
     if (byte_count >= 32 || (f == pairs - 1)) {
            
           
            ap_uint<256> out_bits = shift_buffer.range(255, 0);
            
            
            for(int k=0; k<32; k++) {
                #pragma HLS UNROLL
                out_vec_local[k] = out_bits.range(k*8+7, k*8);
            }
            
            out_array[blk_count_total] = out_vec_local;
            blk_count_total++;
            
            
            shift_buffer = shift_buffer >> 256;
            
            byte_count -= 32;
            
        }
     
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
    hls::stream<hls::vector<byte,32>> len_stream_re_odd("len_stream_re_odd"); 
    hls::stream<hls::vector<byte,32>> len_stream_em_odd("len_stream_em_odd");
    
    hls::stream<FieldRec> rec_stream_even("rec_stream_even");
    hls::stream<EncodedField> encoded_stream_even("encoded_stream_even");
    hls::stream<FieldRec> pass_stream_even("pass_stream_even");
    hls::stream<hls::vector<byte,32>> len_stream_re_even("len_stream_re_even"); 
    hls::stream<hls::vector<byte,32>> len_stream_em_even("len_stream_em_even"); 


    // -------------------------
    // Stage 1: Read Fields
    // -------------------------
    //read_block(in_array, rec_stream_odd, len_stream_re_odd, num_fields);
    read_block(in_array, rec_stream_odd, len_stream_re_odd, rec_stream_even, len_stream_re_even, num_fields);

     
    // -------------------------
    // Stage 2: Encode
    // -------------------------
    encode_block_odd(rec_stream_odd, encoded_stream_odd, pass_stream_odd, len_stream_re_odd, len_stream_em_odd, num_fields);
    encode_block_even(rec_stream_even, encoded_stream_even, pass_stream_even, len_stream_re_even, len_stream_em_even, num_fields);


    // -------------------------
    // Stage 3: Merge -> direct gmem write
    // -------------------------
    //merge_block(pass_stream_odd, encoded_stream_odd, len_stream_em_odd, out_array, out_size, num_fields);
    merge_block(pass_stream_odd, encoded_stream_odd, len_stream_em_odd, pass_stream_even, encoded_stream_even, len_stream_em_even, out_array, out_size, num_fields);
   
}
