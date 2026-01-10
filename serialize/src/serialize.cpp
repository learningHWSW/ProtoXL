#include <ap_int.h>
#include <hls_stream.h>
#include <hls_vector.h>
#include <stdint.h>

using byte = ap_uint<8>;
using u16 = ap_uint<16>;
using u32 = ap_uint<32>;
using u64 = ap_uint<64>;
using u72 = ap_uint<72>;

// =========================================================
// Data Structures (변경 없음)
// =========================================================
struct FieldRec {
    byte present;      
    byte ftype;        
    byte varint_type;  
    u16 field_num;     
    u16 len;           
    u32 d0;            
    u32 d1;            
    bool is_start;     
    bool is_end;       
};

struct EncodedField {
    byte key_val_buf[15];
    ap_uint<4> key_val_len;
    bool is_len_delim;         
    u16 str_len;       
    bool is_start;
    bool is_end;
};

struct LengthUpdate {
    u16 index; 
    u32 len;   
};

// =========================================================
// Helper Functions (변경 없음)
// =========================================================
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

// =========================================================
// Stage 1: Read Block (Modified: Single Output Stream)
// =========================================================
void read_block(
    hls::vector<byte,32>* field_array,
    // Output Streams (Unified)
    hls::stream<FieldRec> &rec_stream,
    hls::stream<hls::vector<byte,32>> &len_stream_re, 
    u16 num_fields
) {
    u16 pairs = num_fields;
    u32 vec_idx = 0;
    u16 local_offset = 0;
    hls::vector<byte,32> tmp_vec32;
    ap_uint<13> count = 0;
    ap_uint<2> state = 0;
    FieldRec fr1;

READ_LOOP:
    for (u16 i = 0; i < pairs; ++i) {
    #pragma HLS PIPELINE II=1

        byte buf32[32];
        #pragma HLS ARRAY_PARTITION variable=buf32 complete

        for (int j = 0; j < 32; j++) {
        #pragma HLS UNROLL
            buf32[j] = field_array[vec_idx][j];
        }

        fr1.present     = buf32[0];
        fr1.ftype       = buf32[1];
        fr1.varint_type = buf32[2];
        fr1.field_num   = u16(buf32[3]) | (u16(buf32[4]) << 8);
        fr1.len         = u16(buf32[5]) | (u16(buf32[6]) << 8);
        fr1.d0 = ((u32)buf32[8]) | ((u32)buf32[9] << 8) | ((u32)buf32[10] << 16) | ((u32)buf32[11] << 24);
        fr1.d1 = ((u32)buf32[12]) | ((u32)buf32[13] << 8) | ((u32)buf32[14] << 16) | ((u32)buf32[15] << 24);
        fr1.is_start = (buf32[7] & 0x01) ? true : false;
        fr1.is_end   = (buf32[7] & 0x02) ? true : false;

        switch (state) {
            case 0: {
                count = 1 + ((fr1.len - 24 + 31) >> 5);
                if (fr1.ftype == 2) {
                    local_offset = 8;
                    for (int k = 0; k < 24; k++) {
                        #pragma HLS UNROLL
                        tmp_vec32[k] = buf32[local_offset + k];
                    }
                    count--;
                }
                
                if (fr1.present == 0) state = 2;
                else if (fr1.ftype == 0 || (fr1.ftype == 2 && fr1.len < 24)) state = 0;
                else if (fr1.ftype == 2 && fr1.len > 24) state = 1;
                else state = 0;
                break;
            }
            case 1: {
                local_offset = 0;
                for (int k = 0; k < 32; k++) {
                    #pragma HLS UNROLL
                    tmp_vec32[k] = buf32[local_offset + k];
                }
                count--;
                if (count == 0) state = 0;
                else state = 1;
                break;
            }
            case 2: break;
        }
        
        vec_idx++;

        // Modified: Always write to the same stream
        rec_stream.write(fr1);
        len_stream_re.write(tmp_vec32);
    }
}

// =========================================================
// Stage 2: Encode Logic (Helper function - unchanged)
// =========================================================
EncodedField encode_field(FieldRec fr) {
    #pragma HLS INLINE 
    // ... (이전 코드와 동일하므로 생략, 로직 변경 없음) ...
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
        if (fr.varint_type == 4) val_raw = zigzag32((ap_int<32>)value64);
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
    ef.str_len      = (fr.is_start) ? (u16)0 : (u16)fr.len; 
    ef.is_start     = fr.is_start;
    ef.is_end       = fr.is_end;

    return ef;
}

// =========================================================
// Stage 2: Encode Block Wrapper (Modified: Single Stream)
// =========================================================
void encode_block_wrapper(
    hls::stream<FieldRec> &rec_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<FieldRec> &pass_stream,
    hls::stream<hls::vector<byte,32>> &len_stream_in, 
    hls::stream<hls::vector<byte,32>> &len_stream_out,
    u16 num_fields
) {
    u16 pairs = num_fields;
     
    ENCODE_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
        // is_odd 체크 로직 제거 및 단순화
        FieldRec fr = rec_stream.read();
        EncodedField ef = encode_field(fr);
        
        encoded_stream.write(ef);
        pass_stream.write(fr);
        
        hls::vector<byte,32> payload = len_stream_in.read();
        len_stream_out.write(payload);
    }
}

// =========================================================
// Stage 3-1: Stack Process (Modified: Single Input Stream)
// =========================================================
#define MAX_BUFFER_SIZE 1024 
#define MAX_STACK_DEPTH 16

void stack_process(
    // Unified Input Streams
    hls::stream<FieldRec> &pass_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<hls::vector<byte,32>> &len_stream,
    
    // Output Buffers
    FieldRec              buf_fr[MAX_BUFFER_SIZE],
    EncodedField          buf_ef[MAX_BUFFER_SIZE],
    hls::vector<byte,32>  buf_chunk[MAX_BUFFER_SIZE],
    
    // Output: Length Updates
    hls::stream<LengthUpdate> &len_update_stream,
    hls::stream<u16> &update_count_stream,

    u16 num_fields
) {
    #pragma HLS INLINE off
    
    u16 addr_stack[MAX_STACK_DEPTH];     
    u32 size_accum_stack[MAX_STACK_DEPTH]; 
    u32 key_len_stack[MAX_STACK_DEPTH];    

    #pragma HLS ARRAY_PARTITION variable=addr_stack complete
    #pragma HLS ARRAY_PARTITION variable=size_accum_stack complete
    #pragma HLS ARRAY_PARTITION variable=key_len_stack complete

    int stack_ptr = 0;
    size_accum_stack[0] = 0;
    u16 update_cnt = 0;
    u16 pairs = num_fields;

    PROCESS_LOOP:
    for (int k = 0; k < pairs; ++k) {
        #pragma HLS PIPELINE II=1 
        
        // 홀짝 구분 없이 순차적으로 읽음
        FieldRec in_fr = pass_stream.read();
        EncodedField in_ef = encoded_stream.read();
        hls::vector<byte,32> in_chunk = len_stream.read();

        // 1. Store Data Sequentially
        buf_fr[k] = in_fr;
        buf_ef[k] = in_ef;
        buf_chunk[k] = in_chunk;

        // 2. Calculate Size
        u32 current_item_size = in_ef.key_val_len;
        if (in_ef.is_len_delim && !in_ef.is_start) {
            current_item_size += in_ef.str_len;
        }

        // 3. Stack Logic
        if (in_ef.is_start) {
            if (stack_ptr < MAX_STACK_DEPTH - 1) {
                stack_ptr++;
                addr_stack[stack_ptr] = k;
                size_accum_stack[stack_ptr] = 0;
                key_len_stack[stack_ptr] = in_ef.key_val_len;
            }
        } 
        else if (in_ef.is_end) {
            if (stack_ptr > 0) {
                u16 start_idx = addr_stack[stack_ptr];
                u32 nested_payload_size = size_accum_stack[stack_ptr];
                u32 my_key_len = key_len_stack[stack_ptr];
                stack_ptr--;

                LengthUpdate update;
                update.index = start_idx;
                update.len = nested_payload_size;
                len_update_stream.write(update);
                update_cnt++;

                int my_varint_len = get_varint_len(nested_payload_size);
                u32 total_nested_size = my_key_len + my_varint_len + nested_payload_size;
                size_accum_stack[stack_ptr] += total_nested_size;
            }
        } 
        else {
            size_accum_stack[stack_ptr] += current_item_size;
        }
    }
    update_count_stream.write(update_cnt);
}

// =========================================================
// Stage 3-2: Stack Flush (Unchanged logic, just context)
// =========================================================
void stack_flush(
    FieldRec              buf_fr[MAX_BUFFER_SIZE],
    EncodedField          buf_ef[MAX_BUFFER_SIZE],
    hls::vector<byte,32>  buf_chunk[MAX_BUFFER_SIZE],
    hls::stream<LengthUpdate> &len_update_stream,
    hls::stream<u16> &update_count_stream,
    hls::stream<FieldRec> &out_fr_stream,
    hls::stream<EncodedField> &out_ef_stream,
    hls::stream<hls::vector<byte,32>> &out_len_stream,
    u16 num_fields
) {
    #pragma HLS INLINE off 

    u32 len_lut[MAX_BUFFER_SIZE];
    #pragma HLS BIND_STORAGE variable=len_lut type=ram_2p impl=bram

    u16 update_cnt = update_count_stream.read();
    
    LOAD_LUT_LOOP:
    for(int i=0; i<update_cnt; i++) {
        #pragma HLS PIPELINE II=1
        LengthUpdate up = len_update_stream.read();
        len_lut[up.index] = up.len;
    }

    FLUSH_LOOP:
    for (int k = 0; k < num_fields; k++) {
        #pragma HLS PIPELINE II=1
        
        FieldRec fr = buf_fr[k];
        EncodedField ef = buf_ef[k];
        hls::vector<byte,32> chunk = buf_chunk[k];

        if (ef.is_start) {
            u32 real_len = len_lut[k];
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
            ef.str_len = (u16)real_len;
        }

        out_fr_stream.write(fr);
        out_ef_stream.write(ef);
        out_len_stream.write(chunk);
    }
}

// =========================================================
// Wrapper: Stack Block (Modified: Single Input Stream)
// =========================================================
void stack_block(
    // Unified Input Streams
    hls::stream<FieldRec> &pass_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<hls::vector<byte,32>> &len_stream,
    
    hls::stream<FieldRec> &out_fr_stream,
    hls::stream<EncodedField> &out_ef_stream,
    hls::stream<hls::vector<byte,32>> &out_len_stream,
    u16 num_fields
) {
    FieldRec              buf_fr[MAX_BUFFER_SIZE];
    EncodedField          buf_ef[MAX_BUFFER_SIZE];
    hls::vector<byte,32>  buf_chunk[MAX_BUFFER_SIZE];

    #pragma HLS BIND_STORAGE variable=buf_fr type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_ef type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_chunk type=ram_2p impl=bram
    
    hls::stream<LengthUpdate> len_update_stream("len_update");
    hls::stream<u16> update_count_stream("update_cnt");
    #pragma HLS STREAM variable=len_update_stream depth=128
    #pragma HLS STREAM variable=update_count_stream depth=4

    #pragma HLS DATAFLOW

    stack_process(pass_stream, encoded_stream, len_stream,
                  buf_fr, buf_ef, buf_chunk,
                  len_update_stream, update_count_stream,
                  num_fields);

    stack_flush(buf_fr, buf_ef, buf_chunk,
                len_update_stream, update_count_stream,
                out_fr_stream, out_ef_stream, out_len_stream,
                num_fields);
}

// =========================================================
// Stage 4: Merge Block (Unchanged)
// =========================================================
void merge_block(
    hls::stream<FieldRec> &fr_stream,
    hls::stream<EncodedField> &ef_stream,
    hls::stream<hls::vector<byte,32>> &len_stream,
    hls::vector<byte,32>* out_array,
    int* out_size,
    u16 num_fields 
) {
    // ... (이전 코드와 동일하므로 생략) ...
    ap_uint<512> shift_buffer = 0; 
    u32 byte_count = 0;
    u16 blk_count_total = 0;
    hls::vector<byte,32> out_vec_local;
    ap_uint<2> state = 0;
    ap_uint<256> current_data_bits = 0;
    u16 pairs = num_fields;
    
    MERGE_LOOP:
    for (u16 i = 0; i < pairs; ++i) {
    #pragma HLS PIPELINE II=1
        FieldRec fr = fr_stream.read();
        EncodedField ef = ef_stream.read();
        hls::vector<byte,32> chunk = len_stream.read();
        
        if (fr.is_end) continue; 

        current_data_bits = 0;
        switch(state) {
            case 0: {
                u16 payload_effective_len = 0;
                if (fr.is_start) payload_effective_len = 0; 
                else payload_effective_len = (fr.len <= 24) ? fr.len : (u16)24;
                
                SHIFT0_LOOP:
                for (int j = 0; j < 32; j++) {
                    #pragma HLS UNROLL
                    bool is_key = (j < ef.key_val_len) & (fr.present == 1);
                    bool is_str = (!fr.is_start) & (j >= ef.key_val_len) & ((j - ef.key_val_len) < 24) & ef.is_len_delim;
                    byte key_b = ef.key_val_buf[j];
                    byte str_b = chunk[j - ef.key_val_len];
                    byte out_b = (is_key ? key_b : (byte)0) | (is_str ? str_b : (byte)0);
                    current_data_bits.range(j*8 + 7, j*8) = out_b;
                }
                ap_uint<512> shifted = (ap_uint<512>)current_data_bits;
                shifted = shifted << (byte_count * 8);
                shift_buffer |= shifted;
                u16 add_bytes = ef.key_val_len + (ef.is_len_delim ? payload_effective_len : (u16)0);
                byte_count += add_bytes;
                if (fr.is_start) state = 0;
                else if (fr.present == 0) state = 2;
                else if (fr.ftype == 0 || (fr.ftype == 2 && fr.len < 24)) state = 0;
                else if (fr.ftype == 2 && fr.len > 24) state = 1; 
                else state = 0;
                break;
            }
            case 1: {
                 SHIFT1_LOOP:
                 for (int j = 0; j < 32; j++) current_data_bits.range(j*8 + 7, j*8) = chunk[j];
                 ap_uint<512> shifted = (ap_uint<512>)current_data_bits;
                 shifted = shifted << (byte_count * 8);
                 shift_buffer |= shifted;
                 byte_count += 32; 
                 state = 0; 
                 break;
            }
            case 2: break;
        }
        if (byte_count >= 32) {
            ap_uint<256> out_bits = shift_buffer.range(255, 0);
            for(int k=0; k<32; k++) {
                #pragma HLS UNROLL
                out_vec_local[k] = out_bits.range(k*8+7, k*8);
            }
            out_array[blk_count_total++] = out_vec_local;
            shift_buffer = shift_buffer >> 256;
            byte_count -= 32;
        }
    }
    if (byte_count > 0) {
         ap_uint<256> out_bits = shift_buffer.range(255, 0);
         for(int k=0; k<32; k++) {
             #pragma HLS UNROLL
             out_vec_local[k] = out_bits.range(k*8+7, k*8);
         }
         out_array[blk_count_total++] = out_vec_local;
    }
    *out_size = blk_count_total;
}

// -------------------------
// Top-level serialize function (Modified: Single Pipeline)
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

    // Single Stream Architecture
    // 1. Read -> Encode
    hls::stream<FieldRec> rec_stream("rec_stream");
    hls::stream<hls::vector<byte,32>> len_stream_read("len_stream_read");

    // 2. Encode -> Stack
    hls::stream<FieldRec> pass_stream("pass_stream");
    hls::stream<EncodedField> enc_stream("enc_stream");
    hls::stream<hls::vector<byte,32>> len_stream_enc("len_stream_enc");

    // 3. Stack -> Merge
    hls::stream<FieldRec> fr_final("fr_final");
    hls::stream<EncodedField> ef_final("ef_final");
    hls::stream<hls::vector<byte,32>> len_final("len_final");

    // 1. Read Block (Single Out)
    read_block(in_array, rec_stream, len_stream_read, num_fields);

    // 2. Encode Block (Single Instance)
    encode_block_wrapper(rec_stream, enc_stream, pass_stream, len_stream_read, len_stream_enc, num_fields);

    // 3. Stack Block (Single In)
    stack_block(pass_stream, enc_stream, len_stream_enc, fr_final, ef_final, len_final, num_fields);

    // 4. Merge Block (Single In)
    merge_block(fr_final, ef_final, len_final, out_array, out_size, num_fields);
  
}
