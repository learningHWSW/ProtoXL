#include <ap_int.h>
#include <hls_stream.h>
#include <hls_vector.h>
#include <stdint.h>

using byte = ap_uint<8>;
using u16 = ap_uint<16>;
using u32 = ap_uint<32>;
using u64 = ap_uint<64>;


struct FieldRec {
    byte present;
    byte ftype;
    byte varint_type; 
    u16 field_num;
    u32 d0;
    u32 d1;
};


struct EncodedField {
    byte key_val_buf[15];
    ap_uint<4> key_val_len;
};

struct BurstCtrl {
    u16 num;   // number of 32B blocks in this burst
    bool end;  // true if this is the final burst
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
// 0x02   |  2B  | field_num    | Protobuf field number (little-endian)
// 0x04   |  4B  | len          | Length of data if length-delimited, else 0
// 0x08   |  8B  | data_u64     | Raw field data (up to 64-bit)
// 
// **Total = 16 bytes**


// Varint
// present(1B), ftype(1B), field_num(2B), data_u64(8B), zero-padding(4B) = (16B)

// length-delimited
// present(1B), ftype(1B), field_num(2B), len(4B), data_u64(8B) = (16B)


// Architecture
// read -> encode -> merge


// read
void read_block(
    hls::vector<byte, 32>* field_array,
    hls::stream<FieldRec> &rec_stream_odd,
    hls::stream<FieldRec> &rec_stream_even,
    u16 num_fields
) {
    constexpr int HEADER_VECS = 1;
    constexpr int REC0_OFF = 0;
    constexpr int REC1_OFF = 16; // 16B * 2 = 32B pass the header 
    
 
    u16 padded_fields = (num_fields + 1) & (u16)~1;
    u16 pairs = padded_fields >> 1;

READ_LOOP:
    for (u16 i = 0; i < pairs; ++i) {
    #pragma HLS PIPELINE II=1
        byte buf32[32];
    #pragma HLS ARRAY_PARTITION variable=buf32 complete

        // read
        for (int j = 0; j < 32; ++j) {
        #pragma HLS UNROLL
            buf32[j] = field_array[i + HEADER_VECS][j];
        }

        FieldRec fr1;
        fr1.present     = buf32[REC0_OFF + 0];
        fr1.ftype       = buf32[REC0_OFF + 1];
        fr1.varint_type = buf32[REC0_OFF + 2];
        fr1.field_num   = u16(buf32[REC0_OFF + 3] | (buf32[REC0_OFF + 4] << 8));
        fr1.d0 = u32(buf32[REC0_OFF + 5]) | (u32(buf32[REC0_OFF + 6]) << 8)  | (u32(buf32[REC0_OFF + 7]) << 16)  | (u32(buf32[REC0_OFF + 8]) << 24);
        fr1.d1 = u32(buf32[REC0_OFF + 9]) | (u32(buf32[REC0_OFF +10]) << 8)  | (u32(buf32[REC0_OFF +11]) << 16)  | (u32(buf32[REC0_OFF +12]) << 24);

        FieldRec fr2;
        fr2.present     = buf32[REC1_OFF + 0];
        fr2.ftype       = buf32[REC1_OFF + 1];
        fr2.varint_type = buf32[REC1_OFF + 2];
        fr2.field_num   = u16(buf32[REC1_OFF + 3] | (buf32[REC1_OFF + 4] << 8));
        fr2.d0 = u32(buf32[REC1_OFF + 5]) | (u32(buf32[REC1_OFF + 6]) << 8)  | (u32(buf32[REC1_OFF + 7]) << 16)  | (u32(buf32[REC1_OFF + 8]) << 24);
        fr2.d1 = u32(buf32[REC1_OFF + 9]) | (u32(buf32[REC1_OFF +10]) << 8)  | (u32(buf32[REC1_OFF +11]) << 16)  | (u32(buf32[REC1_OFF +12]) << 24);


       
                   
                   
        rec_stream_odd.write(fr1);
        bool last_pair_and_odd = ((num_fields & 1) && (i == pairs - 1));
        if (!last_pair_and_odd) {
            rec_stream_even.write(fr2);
        } else {
            FieldRec fr_dummy;
            fr_dummy.present = 0;
            fr_dummy.ftype = 0;
            fr_dummy.varint_type = 0;
            fr_dummy.field_num = 0;
            fr_dummy.d0 = 0;
            fr_dummy.d1 = 0;
            rec_stream_even.write(fr_dummy);
        }
        
    }
}




u32 zigzag32(ap_int<32> val) { return (val << 1) ^ (val >> 31); }
u64 zigzag64(ap_int<64> val) { return (val << 1) ^ (val >> 63); }


EncodedField encode_field(FieldRec fr) {
    const int MAX_KEY_BYTES = 5;
    const int MAX_VAL_BYTES = 10;
    const int MAX_KEY_VAL_BYTES = MAX_KEY_BYTES + MAX_VAL_BYTES;

    EncodedField ef;

    
    u64 key = ((u64)fr.field_num << 3) | ((fr.ftype == 0) ? 0u : 2u);

    
    u64 value64 = (((u64)fr.d1) << 32) | fr.d0;
    u64 val_to_encode = value64;

    if (fr.ftype == 0) {
        if (fr.varint_type == 4)      val_to_encode = zigzag32((ap_int<32>)value64);
        else if (fr.varint_type == 5) val_to_encode = zigzag64((ap_int<64>)value64);
    }

    // 3. varint encoding (key + value)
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
    return ef;
}


void encode_block_odd(
    hls::stream<FieldRec> &rec_stream_odd,
    hls::stream<EncodedField> &encoded_stream_odd,
    u16 num_fields
) {
    u16 padded_fields = (num_fields + 1) & (u16)~1;
    u16 pairs = padded_fields >> 1;

ENCODE_ODD_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
        FieldRec fr = rec_stream_odd.read();
        EncodedField ef = encode_field(fr);
        encoded_stream_odd.write(ef);
    }
}


void encode_block_even(
    hls::stream<FieldRec> &rec_stream_even,
    hls::stream<EncodedField> &encoded_stream_even,
    u16 num_fields
) {
    u16 padded_fields = (num_fields + 1) & (u16)~1;
    u16 pairs = padded_fields >> 1;

ENCODE_EVEN_LOOP:
    for (u16 fi = 0; fi < pairs; ++fi) {
    #pragma HLS PIPELINE II=1
        FieldRec fr = rec_stream_even.read();
        EncodedField ef = encode_field(fr);
        encoded_stream_even.write(ef);
    }
}





void merge_block(
    hls::stream<EncodedField>& encoded_stream_odd,
    hls::stream<EncodedField>& encoded_stream_even,
    hls::stream<hls::vector<byte, 32>>& merged_stream,
    hls::stream<BurstCtrl>& fifo_ctrl,
    int* out_size,
    u16 num_fields
) {
    const int SHIFT_REG_SIZE = 58; // 2 * 29 ()
    static byte shift_reg[SHIFT_REG_SIZE];
    static ap_uint<6> byte_count = 0; 
    
#pragma HLS ARRAY_PARTITION variable=shift_reg complete

    u16 padded_fields = (num_fields + 1) & (u16)~1;
    u16 pairs = padded_fields >> 1;

    const int BURST_MAX = 32; // maximum blocks to report in one ctrl entry (user suggested example = 32)

    u16 blk_count_total = 0;       // total blocks produced
    u16 current_burst_count = 0;   // blocks in current burst

MERGE_LOOP:
    for (u16 p = 0; p < pairs; ++p) {
    #pragma HLS PIPELINE II=1
        // read two encoded fields
        EncodedField ef1 = encoded_stream_odd.read();
        EncodedField ef2 = encoded_stream_even.read();

        ap_uint<6> byte_count_low = byte_count(4,0);

    COPY_EF1:
        for (ap_uint<6> i = 0; i < SHIFT_REG_SIZE; i++) {
        #pragma HLS UNROLL
            ap_uint<6> tmp = (ap_uint<6>)i - (ap_uint<6>)byte_count_low; 
            if (tmp < ef1.key_val_len) {
                ap_uint<5> idx_temp = (ap_uint<5>)tmp;
                shift_reg[i] = ef1.key_val_buf[(int)idx_temp];
            }
        }

        ap_uint<6> bc_after_ef1 = (ap_uint<6>)byte_count_low + (ap_uint<6>)ef1.key_val_len;

    COPY_EF2:
        for (ap_uint<6> i = 0; i < SHIFT_REG_SIZE; i++) {
        #pragma HLS UNROLL
            ap_uint<6> tmp = (ap_uint<6>)i - (ap_uint<6>)(bc_after_ef1(4,0));
            if (tmp < ef2.key_val_len) {
                ap_uint<5> idx_temp = (ap_uint<5>)tmp;
                shift_reg[i] = ef2.key_val_buf[(int)idx_temp];
            }
        }

        byte_count = (ap_uint<6>)byte_count_low + (ap_uint<6>)ef1.key_val_len + (ap_uint<6>)ef2.key_val_len;

        // produce full 32B blocks while possible
        while (byte_count >= 32) {
            hls::vector<byte, 32> out_vec;
        #pragma HLS PIPELINE
            for (int i = 0; i < 32; i++) {
            #pragma HLS UNROLL
                out_vec[i] = shift_reg[i];
            }
            // shift left the shift_reg
            for (int i = 0; i < (SHIFT_REG_SIZE - 32); i++) {
            #pragma HLS UNROLL
                shift_reg[i] = shift_reg[32 + i];
            }
            // zero the tail beyond SHIFT_REG_SIZE-32 if desired (not strictly necessary)
            // write out
            merged_stream.write(out_vec);
            blk_count_total++;
            current_burst_count++;
            byte_count -= 32;

            // If current burst is full, emit a control record
            if (current_burst_count == BURST_MAX) {
                BurstCtrl ctrl;
                ctrl.num = current_burst_count;
                ctrl.end = false;
                fifo_ctrl.write(ctrl);
                current_burst_count = 0;
            }
        }
    }

    // flush remaining (<32B) if any -> produce final partial block (zero-padded)
    if (byte_count > 0) {
        hls::vector<byte, 32> out_vec;
        for (int i = 0; i < 32; ++i) {
        #pragma HLS UNROLL
            out_vec[i] = (i < (int)byte_count) ? shift_reg[i] : byte(0);
        }
        merged_stream.write(out_vec);
        blk_count_total++;
        current_burst_count++;
        byte_count = 0;
        // if burst reached max exactly, emit ctrl; otherwise will emit below as final
        if (current_burst_count == BURST_MAX) {
            BurstCtrl ctrl_mid;
            ctrl_mid.num = current_burst_count;
            ctrl_mid.end = false;
            fifo_ctrl.write(ctrl_mid);
            current_burst_count = 0;
        }
    }

    // Emit final control record(s):
    // If there are remaining blocks in current burst, emit them with end=true
    if (current_burst_count > 0) {
        BurstCtrl ctrl;
        ctrl.num = current_burst_count;
        ctrl.end = true; // final burst
        fifo_ctrl.write(ctrl);
        current_burst_count = 0;
    } else {
        // If no pending blocks but no ctrl has marked end yet (e.g., last ctrl was emitted earlier),
        // emit a zero-length final record to indicate end (num=0, end=true) so writer can stop.
        BurstCtrl ctrl_final;
        ctrl_final.num = 0;
        ctrl_final.end = true;
        fifo_ctrl.write(ctrl_final);
    }

    // return total blocks
    *out_size = blk_count_total;
}


void burst_writer(
    hls::stream<hls::vector<byte, 32>>& in_stream,
    hls::stream<BurstCtrl>& fifo_ctrl,
    hls::vector<byte, 32>* out_array
) {
    u32 total = 0;
    bool loop_end = false;

BURST_WRITER_LOOP:
    while (!loop_end) {
    #pragma HLS PIPELINE II=1
        BurstCtrl ctrl = fifo_ctrl.read();
        u16 num = ctrl.num;
        loop_end = ctrl.end;

        // burst write 'num' blocks
        for (u16 i = 0; i < num; ++i) {
        #pragma HLS PIPELINE II=1
            hls::vector<byte, 32> data = in_stream.read();
            out_array[total + i] = data;
        }
        total += num;
    }
}

extern "C" void serialize(
    hls::vector<byte, 32>* in_array,
    hls::vector<byte, 32>* out_array,
    int* out_size,
    u16 num_fields
) {
    #pragma HLS INTERFACE m_axi port=in_array  bundle=m0
    #pragma HLS INTERFACE m_axi port=out_array bundle=m1
    #pragma HLS INTERFACE m_axi port=out_size bundle=m2
    #pragma HLS DATAFLOW

    hls::stream<FieldRec> rec_stream_odd("rec_stream_odd");
    hls::stream<FieldRec> rec_stream_even("rec_stream_even");
    hls::stream<EncodedField> encoded_stream_odd("encoded_stream_odd");
    hls::stream<EncodedField> encoded_stream_even("encoded_stream_even");
    hls::stream<hls::vector<byte, 32>> merged_stream("merged_stream");
    hls::stream<BurstCtrl> fifo_ctrl("fifo_ctrl");

/*
    #pragma HLS STREAM variable=rec_stream_odd depth=32
    #pragma HLS STREAM variable=rec_stream_even depth=32
    #pragma HLS STREAM variable=encoded_stream_odd depth=32
    #pragma HLS STREAM variable=encoded_stream_even depth=32
    #pragma HLS STREAM variable=merged_stream depth=64
    #pragma HLS STREAM variable=fifo_ctrl depth=64
*/

    #pragma HLS STREAM variable=merged_stream depth=32
    #pragma HLS STREAM variable=fifo_ctrl depth=32
    
    // Read
    read_block(in_array, rec_stream_odd, rec_stream_even, num_fields);

    // Encode
    encode_block_odd(rec_stream_odd, encoded_stream_odd, num_fields);
    encode_block_even(rec_stream_even, encoded_stream_even, num_fields);

    // Merge (now also writes fifo_ctrl)
    merge_block(encoded_stream_odd, encoded_stream_even, merged_stream, fifo_ctrl, out_size, num_fields);
    
    // Burst write uses fifo_ctrl to know how many blocks to write per burst
    burst_writer(merged_stream, fifo_ctrl, out_array);
}