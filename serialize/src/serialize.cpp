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
    bool is_start;     // From ptr[7] & 0x01
    bool is_end;       // From ptr[7] & 0x02
};

struct EncodedField {
    byte key_val_buf[15];
    ap_uint<4> key_val_len;
    bool is_len_delim;         
    u16 str_len; // Represents payload length (excluding key/varint)
    bool is_start;
    bool is_end;
};

// =========================================================
// Helper Functions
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
// 0x07   |  1B  | is_start,end | ptr[7] & 0x01, ptr[7] & 0x02
// 0x08   |  8B  | data_u64     | Raw field data (up to 64-bit)
// 
// **Total = 16 bytes**

// Varint + length-delimited 
// present(1B), ftype(1B), varint_type(1B), field_num(2B), len(2B), is_start,end(1B), data_u64(8B) = (16B), if more 8B then, +data(32B)
// {string, bytes} if more 8B then, +32B

// Architecture
// read -> encode -> stack -> merge


// =========================================================
// Stage 1: Read Block
// =========================================================
void read_block(
    hls::vector<byte,32>* field_array,
    // Odd Output
    hls::stream<FieldRec> &rec_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_re_odd, 
    // Even Output
    hls::stream<FieldRec> &rec_stream_even,
    hls::stream<hls::vector<byte,32>> &len_stream_re_even,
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

        if (i % 2 == 0) {
            rec_stream_even.write(fr1);
            len_stream_re_even.write(tmp_vec32);
        } else {
            rec_stream_odd.write(fr1);
            len_stream_re_odd.write(tmp_vec32);
        }
    }
}

// =========================================================
// Stage 2: Encode
// =========================================================
EncodedField encode_field(FieldRec fr) {
    #pragma HLS INLINE 

    EncodedField ef;
    u32 wire_type = 0;
    

    if (fr.is_start)         wire_type = 2;  // Length Delimited
    else if (fr.ftype == 2)  wire_type = 2;  // Length Delimited
    else if (fr.ftype == 1)  wire_type = 1;  // Fixed64
    else if (fr.ftype == 5)  wire_type = 5;  // Fixed32
    else                     wire_type = 0;  // Single Varint

    u64 key = ((u64)fr.field_num << 3) | wire_type;

    u64 val_raw = 0;
    bool is_len_delim = (wire_type == 2);
    bool is_fixed     = (wire_type == 1 || wire_type == 5);
     
    if (fr.is_start) {
        // Placeholder for nested message length
        val_raw = 0; 
    }
    else if (is_len_delim) {
        val_raw = (u64)fr.len;
    }
    else if (wire_type == 0) { // Single Varint
        u64 value64 = (((u64)fr.d1) << 32) | fr.d0;
        if (fr.varint_type == 4) val_raw = zigzag32((ap_int<32>)value64);
        else if (fr.varint_type == 5) val_raw = zigzag64((ap_int<64>)value64);
        else val_raw = value64;
    } 
    else if (wire_type == 1) { // Fixed64
        val_raw = (((u64)fr.d1) << 32) | fr.d0;
    } 
    else if (wire_type == 5) { // Fixed32
        val_raw = (u64)fr.d0;
    }
   
    int key_len = get_varint_len(key);
    int val_len = 0;

    // For Nested Start, we ONLY encode the Key now. Length is added in Stack Block.
    if (fr.is_start) {
        val_len = 0; 
    } else if (is_fixed) {
        val_len = (wire_type == 1) ? 8 : 4;
    } else {
        val_len = get_varint_len(val_raw);
    }
    
    int total_len = key_len + val_len;

    // [Key Encoding]
    ap_uint<80> key_encoded = 0; 
    for (int i = 0; i < 10; i++) {
        #pragma HLS UNROLL
        if (i < key_len) {
            ap_uint<7> chunk = (key >> (i * 7)) & 0x7F;
            bool is_last = (i == key_len - 1);
            key_encoded.range(i*8 + 7, i*8) = chunk | (is_last ? 0 : 0x80);
        }
    }

    // [Value Encoding]
    ap_uint<80> val_encoded = 0;
    if (!fr.is_start) { // Skip value encoding for Start (placeholder)
        if (is_fixed) {
            for (int i = 0; i < 8; i++) {
                #pragma HLS UNROLL
                if (i < val_len) {
                    val_encoded.range(i*8 + 7, i*8) = (val_raw >> (i * 8)) & 0xFF;
                }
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

    // [Merge Buffers]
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
    ef.str_len      = (fr.is_start) ? (u16)0 : (u16)fr.len; // Original payload length
    ef.is_start     = fr.is_start;
    ef.is_end       = fr.is_end;

    return ef;
}

void encode_block_wrapper(
    hls::stream<FieldRec> &rec_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<FieldRec> &pass_stream,
    hls::stream<hls::vector<byte,32>> &len_stream_in, 
    hls::stream<hls::vector<byte,32>> &len_stream_out,
    u16 num_fields, bool is_odd
) {
    u16 pairs = num_fields;
     
    ENCODE_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
        if ((fi % 2 != 0) == is_odd) {
            FieldRec fr = rec_stream.read();
            EncodedField ef = encode_field(fr);
            encoded_stream.write(ef);
            pass_stream.write(fr);
            hls::vector<byte,32> payload = len_stream_in.read();
            len_stream_out.write(payload);
        }
    }
}

// =========================================================
// Stage 3: Stack Block (Final Logic Merged for II=1)
// =========================================================
#define MAX_BUFFER_SIZE 1024 
#define MAX_STACK_DEPTH 16

void stack_process(
    hls::stream<FieldRec> &pass_stream_odd,
    hls::stream<EncodedField> &encoded_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_odd,
    hls::stream<FieldRec> &pass_stream_even,
    hls::stream<EncodedField> &encoded_stream_even,
    hls::stream<hls::vector<byte,32>> &len_stream_even,
    
    // [Output Arrays] Split into 'Start' and 'Normal' to prevent memory port conflicts.
    // By physically separating the memory, we ensure that Backpatching (writes to Start arrays)
    // and Current Data Writing (writes to Normal arrays during End phase) never access the same BRAM port.
    FieldRec              buf_fr_start[MAX_BUFFER_SIZE],
    FieldRec              buf_fr_normal[MAX_BUFFER_SIZE],
    byte                  buf_ef_data_start[MAX_BUFFER_SIZE][15],
    byte                  buf_ef_data_normal[MAX_BUFFER_SIZE][15],
    ap_uint<4>            buf_ef_len_start[MAX_BUFFER_SIZE],
    ap_uint<4>            buf_ef_len_normal[MAX_BUFFER_SIZE],
    u16                   buf_ef_str_len_start[MAX_BUFFER_SIZE],
    u16                   buf_ef_str_len_normal[MAX_BUFFER_SIZE],
    
    // Common Flags (These are never backpatched, so no splitting needed)
    bool                  buf_ef_is_len_delim[MAX_BUFFER_SIZE],
    bool                  buf_ef_is_start[MAX_BUFFER_SIZE],
    bool                  buf_ef_is_end[MAX_BUFFER_SIZE],
    hls::vector<byte,32>  buf_chunk[MAX_BUFFER_SIZE],
    
    u16 num_fields
) {
    #pragma HLS INLINE off
    
    // Explicitly tell the HLS scheduler that reads/writes to these arrays across loop iterations
    #pragma HLS DEPENDENCE variable=buf_fr_start inter false
    #pragma HLS DEPENDENCE variable=buf_fr_normal inter false
    #pragma HLS DEPENDENCE variable=buf_ef_data_start inter false
    #pragma HLS DEPENDENCE variable=buf_ef_data_normal inter false
    #pragma HLS DEPENDENCE variable=buf_ef_len_start inter false
    #pragma HLS DEPENDENCE variable=buf_ef_len_normal inter false
    #pragma HLS DEPENDENCE variable=buf_ef_str_len_start inter false
    #pragma HLS DEPENDENCE variable=buf_ef_str_len_normal inter false

    
    int addr_stack[MAX_STACK_DEPTH];
    #pragma HLS ARRAY_PARTITION variable=addr_stack complete
    
    u32 size_accum_stack[MAX_STACK_DEPTH]; 
    #pragma HLS ARRAY_PARTITION variable=size_accum_stack complete
    
    // Cache stack to store header info without reading back from BRAM during backpatching
    EncodedField ef_cache_stack[MAX_STACK_DEPTH];
    #pragma HLS ARRAY_PARTITION variable=ef_cache_stack complete

    int stack_ptr = 0;
    size_accum_stack[0] = 0;
    u16 pairs = num_fields;

    PROCESS_LOOP:
    for (int k = 0; k < pairs; ++k) {
        #pragma HLS PIPELINE II=1 
        
        // Input Read
        bool is_odd = (k % 2 != 0);
        FieldRec in_fr;
        EncodedField in_ef;
        hls::vector<byte,32> in_chunk;
        
        if (is_odd) {
            in_fr = pass_stream_odd.read();
            in_ef = encoded_stream_odd.read();
            in_chunk = len_stream_odd.read();
        } else {
            in_fr = pass_stream_even.read();
            in_ef = encoded_stream_even.read();
            in_chunk = len_stream_even.read();
        }

        // Calculate size of current item (Key + Varint + Payload)
        u32 current_item_size = in_ef.key_val_len;
        if (in_ef.is_len_delim && !in_ef.is_start) {
            current_item_size += in_ef.str_len;
        }

        // Unified Logic Structure
        // Combining Stack logic and Memory Write logic into a single if-else chain.
        // This structural clarity assures the compiler that write operations to 'Start' 
        // and 'Normal' arrays are mutually exclusive within a cycle.
        
        if (in_ef.is_start) {
            // ==========================================
            // CASE 1: Start Field (Begin Nested Message)
            // ==========================================
            
            // 1-1. Stack Push: Save context for this new nesting level
            if (stack_ptr < MAX_STACK_DEPTH - 1) {
                stack_ptr++;
                addr_stack[stack_ptr] = k;
                size_accum_stack[stack_ptr] = 0;
                ef_cache_stack[stack_ptr] = in_ef; // Cache header to avoid BRAM read later
            }

            // 1-2. Write to START Arrays (Current Write)
            // Since this is a Start node, it goes into the *_start arrays.
            // Port usage: Start Arrays [Port 1]
            buf_fr_start[k] = in_fr;
            for(int b=0; b<15; b++) { 
                #pragma HLS UNROLL 
                buf_ef_data_start[k][b] = in_ef.key_val_buf[b];
            }
            buf_ef_len_start[k] = in_ef.key_val_len;
            buf_ef_str_len_start[k] = in_ef.str_len;
        } 
        else if (in_ef.is_end) {
            // ==========================================
            // CASE 2: End Field (End Nested Message -> Backpatching)
            // ==========================================
            
            // 2-1. Stack Pop & Size Calculation
            if (stack_ptr > 0) {
                int start_idx = addr_stack[stack_ptr];
                u32 nested_payload_size = size_accum_stack[stack_ptr];
                EncodedField cached_ef = ef_cache_stack[stack_ptr]; // Read from register cache (0 cycles)
                stack_ptr--;

                // Re-calculate Varint Length based on total nested size
                int key_len = cached_ef.key_val_len; 
                int new_val_len = get_varint_len(nested_payload_size);

                // Re-construct the header buffer with new length
                ap_uint<120> old_buf = 0;
                for(int b=0; b<15; b++) { 
                    #pragma HLS UNROLL 
                    old_buf.range(b*8+7, b*8) = cached_ef.key_val_buf[b]; 
                }
                ap_uint<80> key_part = old_buf.range(key_len*8-1, 0); 
                ap_uint<80> len_part = 0;
                
                for (int v = 0; v < 10; v++) { 
                    #pragma HLS UNROLL
                    ap_uint<7> c = (nested_payload_size >> (v * 7)) & 0x7F;
                    bool is_body = (v < new_val_len - 1);
                    bool is_last = (v == new_val_len - 1);
                    byte byte_val = is_body ? byte(c | 0x80) : byte(is_last ? c : (ap_uint<7>)0);
                    len_part.range(v*8+7, v*8) = byte_val;
                }
                ap_uint<120> new_buf = key_part | ((ap_uint<120>)len_part << (key_len * 8));
                
                // 2-2. Backpatch Write to START Arrays
                // We update the header at 'start_idx'. Since 'start_idx' is guaranteed to be a Start node,
                // we write to *_start arrays.
                // Port usage: Start Arrays [Port 1 or 2] - No conflict with Current Write below
                for(int b=0; b<15; b++) { 
                    #pragma HLS UNROLL
                    buf_ef_data_start[start_idx][b] = new_buf.range(b*8+7, b*8);
                }
                buf_ef_len_start[start_idx] = key_len + new_val_len;
                buf_ef_str_len_start[start_idx] = nested_payload_size;
                
                // Add total size of this nested message to the parent's accumulator
                u32 total_nested_size = (key_len + new_val_len) + nested_payload_size;
                size_accum_stack[stack_ptr] += total_nested_size;
            }

            // 2-3. Write to NORMAL Arrays (Current Write)
            // The current node 'k' is an End marker, which is NOT a Start node.
            // Therefore, we write to *_normal arrays.
            // Port usage: Normal Arrays [Port 1]
            buf_fr_normal[k] = in_fr;
            for(int b=0; b<15; b++) { 
                #pragma HLS UNROLL
                buf_ef_data_normal[k][b] = in_ef.key_val_buf[b];
            }
            buf_ef_len_normal[k] = in_ef.key_val_len;
            buf_ef_str_len_normal[k] = in_ef.str_len;
        } 
        else {
            // ==========================================
            // CASE 3: Normal Field (Regular Data)
            // ==========================================
            
            // 3-1. Accumulate Size to current stack level
            size_accum_stack[stack_ptr] += current_item_size;

            // 3-2. Write to NORMAL Arrays (Current Write)
            // Regular fields go to *_normal arrays.
            // Port usage: Normal Arrays [Port 1]
            buf_fr_normal[k] = in_fr;
            for(int b=0; b<15; b++) { 
                #pragma HLS UNROLL
                buf_ef_data_normal[k][b] = in_ef.key_val_buf[b];
            }
            buf_ef_len_normal[k] = in_ef.key_val_len;
            buf_ef_str_len_normal[k] = in_ef.str_len;
        }

        // Common Arrays (Write once per cycle, no conflicts)
        buf_ef_is_len_delim[k] = in_ef.is_len_delim; 
        buf_ef_is_start[k] = in_ef.is_start;
        buf_ef_is_end[k] = in_ef.is_end;
        buf_chunk[k] = in_chunk; 
    }
}

void stack_flush(
    FieldRec              buf_fr_start[MAX_BUFFER_SIZE],
    FieldRec              buf_fr_normal[MAX_BUFFER_SIZE],
    byte                  buf_ef_data_start[MAX_BUFFER_SIZE][15],
    byte                  buf_ef_data_normal[MAX_BUFFER_SIZE][15],
    ap_uint<4>            buf_ef_len_start[MAX_BUFFER_SIZE],
    ap_uint<4>            buf_ef_len_normal[MAX_BUFFER_SIZE],
    u16                   buf_ef_str_len_start[MAX_BUFFER_SIZE],
    u16                   buf_ef_str_len_normal[MAX_BUFFER_SIZE],
    
    bool                  buf_ef_is_len_delim[MAX_BUFFER_SIZE],
    bool                  buf_ef_is_start[MAX_BUFFER_SIZE],
    bool                  buf_ef_is_end[MAX_BUFFER_SIZE],
    hls::vector<byte,32>  buf_chunk[MAX_BUFFER_SIZE],
    
    hls::stream<FieldRec> &out_fr_stream,
    hls::stream<EncodedField> &out_ef_stream,
    hls::stream<hls::vector<byte,32>> &out_len_stream,
    u16 num_fields
) {
    #pragma HLS INLINE off 

    FLUSH_LOOP:
    for (int k = 0; k < num_fields; k++) {
        #pragma HLS PIPELINE II=1
        
        bool is_start = buf_ef_is_start[k];
        
        // MUX Logic to select correct array
        FieldRec out_fr = is_start ? buf_fr_start[k] : buf_fr_normal[k];
        
        EncodedField out_ef;
        for(int b=0; b<15; b++) { 
        #pragma HLS UNROLL
            out_ef.key_val_buf[b] = is_start ? buf_ef_data_start[k][b] : buf_ef_data_normal[k][b];
        }
        out_ef.key_val_len = is_start ? buf_ef_len_start[k] : buf_ef_len_normal[k];
        out_ef.str_len     = is_start ? buf_ef_str_len_start[k] : buf_ef_str_len_normal[k];
        
        out_ef.is_len_delim = buf_ef_is_len_delim[k];
        out_ef.is_start     = is_start;
        out_ef.is_end       = buf_ef_is_end[k];

        out_fr_stream.write(out_fr);
        out_ef_stream.write(out_ef);
        out_len_stream.write(buf_chunk[k]);
    }
}

void stack_block(
    hls::stream<FieldRec> &pass_stream_odd,
    hls::stream<EncodedField> &encoded_stream_odd,
    hls::stream<hls::vector<byte,32>> &len_stream_odd,
    hls::stream<FieldRec> &pass_stream_even,
    hls::stream<EncodedField> &encoded_stream_even,
    hls::stream<hls::vector<byte,32>> &len_stream_even,
    
    hls::stream<FieldRec> &out_fr_stream,
    hls::stream<EncodedField> &out_ef_stream,
    hls::stream<hls::vector<byte,32>> &out_len_stream,
    u16 num_fields
) {
    // Declaring Split Arrays
    FieldRec              buf_fr_start[MAX_BUFFER_SIZE];
    FieldRec              buf_fr_normal[MAX_BUFFER_SIZE];
    byte                  buf_ef_data_start[MAX_BUFFER_SIZE][15];
    byte                  buf_ef_data_normal[MAX_BUFFER_SIZE][15];
    ap_uint<4>            buf_ef_len_start[MAX_BUFFER_SIZE];
    ap_uint<4>            buf_ef_len_normal[MAX_BUFFER_SIZE];
    u16                   buf_ef_str_len_start[MAX_BUFFER_SIZE];
    u16                   buf_ef_str_len_normal[MAX_BUFFER_SIZE];
    bool                  buf_ef_is_len_delim[MAX_BUFFER_SIZE];
    bool                  buf_ef_is_start[MAX_BUFFER_SIZE];
    bool                  buf_ef_is_end[MAX_BUFFER_SIZE];
    hls::vector<byte,32>  buf_chunk[MAX_BUFFER_SIZE];

    // BIND STORAGE (BRAM/RAM_2P)
    #pragma HLS BIND_STORAGE variable=buf_fr_start type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_fr_normal type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_ef_data_start type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_ef_data_normal type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_ef_len_start type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_ef_len_normal type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_ef_str_len_start type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_ef_str_len_normal type=ram_2p impl=bram
    #pragma HLS BIND_STORAGE variable=buf_chunk type=ram_2p impl=bram

    #pragma HLS ARRAY_PARTITION variable=buf_ef_data_start dim=2 complete 
    #pragma HLS ARRAY_PARTITION variable=buf_ef_data_normal dim=2 complete 

    #pragma HLS DATAFLOW

    stack_process(pass_stream_odd, encoded_stream_odd, len_stream_odd,
                  pass_stream_even, encoded_stream_even, len_stream_even,
                  buf_fr_start, buf_fr_normal, 
                  buf_ef_data_start, buf_ef_data_normal,
                  buf_ef_len_start, buf_ef_len_normal,
                  buf_ef_str_len_start, buf_ef_str_len_normal,
                  buf_ef_is_len_delim, buf_ef_is_start, buf_ef_is_end, 
                  buf_chunk, 
                  num_fields);

    stack_flush(buf_fr_start, buf_fr_normal, 
                buf_ef_data_start, buf_ef_data_normal,
                buf_ef_len_start, buf_ef_len_normal,
                buf_ef_str_len_start, buf_ef_str_len_normal,
                buf_ef_is_len_delim, buf_ef_is_start, buf_ef_is_end, 
                buf_chunk, 
                out_fr_stream, out_ef_stream, out_len_stream, num_fields);
}

// =========================================================
// Stage 4: Merge Block (Single Stream)
// =========================================================
void merge_block(
    hls::stream<FieldRec> &fr_stream,
    hls::stream<EncodedField> &ef_stream,
    hls::stream<hls::vector<byte,32>> &len_stream,
    hls::vector<byte,32>* out_array,
    int* out_size,
    u16 num_fields // Added num_fields argument
) {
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
        
        // [Important] Skip processing for End markers (Dummy packets)
        if (fr.is_end) {
            continue; 
        }

        current_data_bits = 0;

        switch(state) {
            case 0: {
                u16 payload_effective_len = 0;
                if (fr.is_start) {
                    payload_effective_len = 0; 
                } else {
                    payload_effective_len = (fr.len <= 24) ? fr.len : (u16)24;
                }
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

                ap_uint<512> shifted_incoming = (ap_uint<512>)current_data_bits;
                shifted_incoming = shifted_incoming << (byte_count * 8);
                shift_buffer |= shifted_incoming;

                u16 add_bytes = ef.key_val_len + (ef.is_len_delim ? payload_effective_len : (u16)0);
                byte_count += add_bytes;
                
                // FSM Transition
                if (fr.is_start) state = 0;
                else if (fr.present == 0) state = 2;
                else if (fr.ftype == 0 || (fr.ftype == 2 && fr.len < 24)) state = 0;
                else if (fr.ftype == 2 && fr.len > 24) state = 1; 
                else state = 0;
                
                break;
            }

            case 1: { // STRING_LOOP
                 SHIFT1_LOOP:
                 for (int j = 0; j < 32; j++) {
                    #pragma HLS UNROLL
                    current_data_bits.range(j*8 + 7, j*8) = chunk[j];
                 }

                 ap_uint<512> shifted_incoming = (ap_uint<512>)current_data_bits;
                 shifted_incoming = shifted_incoming << (byte_count * 8);
                 shift_buffer |= shifted_incoming;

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
    
    // Flush remaining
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

    // streams for Read -> Encode
    hls::stream<FieldRec> rec_odd("rec_odd"), rec_even("rec_even");
    hls::stream<hls::vector<byte,32>> len_odd("len_odd"), len_even("len_even");

    // streams for Encode -> Stack
    hls::stream<FieldRec> pass_odd("pass_odd"), pass_even("pass_even");
    hls::stream<EncodedField> enc_odd("enc_odd"), enc_even("enc_even");
    hls::stream<hls::vector<byte,32>> em_odd("em_odd"), em_even("em_even");

    // streams for Stack -> Merge
    hls::stream<FieldRec> fr_final("fr_final");
    hls::stream<EncodedField> ef_final("ef_final");
    hls::stream<hls::vector<byte,32>> len_final("len_final");

    // 1. Read
    read_block(in_array, rec_odd, len_odd, rec_even, len_even, num_fields);

    // 2. Encode
    encode_block_wrapper(rec_odd, enc_odd, pass_odd, len_odd, em_odd, num_fields, true);
    encode_block_wrapper(rec_even, enc_even, pass_even, len_even, em_even, num_fields, false);

    // 3. Stack (Buffers, Backpatches Lengths)
    stack_block(pass_odd, enc_odd, em_odd, pass_even, enc_even, em_even, fr_final, ef_final, len_final, num_fields);

    // 4. Merge (Writes to Memory)
    merge_block(fr_final, ef_final, len_final, out_array, out_size, num_fields);
  
}

