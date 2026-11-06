#include <ap_int.h>
#include <hls_stream.h>
#include <hls_vector.h>
#include <stdint.h>
#include "serialize.h"

// ============================================================================
// Memory-interface ablation knobs (ABL_*) - IEEE CAL ablation study
//
// With no knobs set the kernel is ProtoXL: the PIR is read as 512-bit beats,
// each carrying FIELDS_PER_BEAT = 4 16B field records, under long AXI read
// bursts, and the wire-format output is accumulated in an on-chip buffer and
// drained as WRITE_BURSTLEN-beat AXI write bursts.
//
// Each knob below reverses ONE side of the dataflow. That is how ProtoACC's
// serializer works: it produces the wire format back-to-front so that a nested
// length prefix can be emitted once the nested payload length is known. The two
// knobs are INDEPENDENT and may be combined; the ProtoACC-like baseline is both
// of them together.
//
//   ABL_READ_REV   reverse the INPUT  - consume the last field first
//   ABL_WRITE_REV  reverse the OUTPUT - store the last word first
//
// AXI has no descending burst, so each knob also forces single-beat,
// pointer-style transactions on its own side through a volatile port, with
// max_*_burst_length pinned to the tool minimum on that port. Byte volume and
// transaction count are unchanged from a forward single-beat path - only the
// address order differs.
//
// The AXI port structure is otherwise deliberately held constant: same
// arguments, data widths, bundles, HBM/HOST assignment and masters per CU. And
// everything between the two memory stages (record decode, field encode,
// length resolution, output packing) is compiled from identical source in every
// combination, so a kernel-time difference isolates the memory-access
// architecture and not the serialization datapath or the platform connectivity.
//
// NEITHER reverse mode preserves the output. Reversed records break the
// start/end pairing the length resolver relies on, and reversed stores place
// the bytes at mirrored addresses, so the serialized result DIFFERS from the
// forward result by design. The host reports that ([OUTPUT DIFFERS]) and skips
// byte-exact verification: these are PERFORMANCE PROBES and the timing is the
// only valid metric.
//
// Configurations measured for the letter:
//   L0  ProtoACC-like : READREV=1 WRITEREV=1  (both sides reversed, both
//                                              single-beat)
//   L4  ProtoXL       : (no knobs)            (burst reads, staged burst
//                                              writes)
// ============================================================================

// 1 = REVERSE INPUT. The whole input region is fetched AND decoded back-to-front:
//     the EOS flag is located first (which forces a wait for full population),
//     then blocks run from the last to block 0 and, inside each, records run
//     1023 -> 0 at descending addresses (one single-beat 64B transaction each).
//     The first record the decoder sees is the LAST field of the region.
//     Because locating EOS needs every block published, serialization cannot
//     overlap population the way the forward per-block handshake allows; that
//     lost overlap is a structural cost of the mode, on top of the descending
//     addresses themselves. Nothing is re-ordered on chip.
//     0 = ascending, as ProtoXL does.
#ifndef ABL_READ_REV
#define ABL_READ_REV 0
#endif

// 1 = REVERSE OUTPUT. The wire-format words of an iteration are stored at
//     DESCENDING addresses: logical word w goes to (words_top - w), so the
//     FIRST word produced lands at the top of the output region and the last
//     lands at word 0. This is the store side of a ProtoACC operation: it emits
//     the wire format back-to-front, so the length prefix of a nested message
//     can be written after its payload length is known.
//     AXI cannot burst downwards, so every 16B word is its own single-beat
//     store through a volatile pointer rather than being staged on chip and
//     drained as a WRITE_BURSTLEN burst. Byte volume and transaction count
//     match the forward single-beat path; only the address order differs.
//     A consumer cannot begin reading such an output until serialization has
//     finished, because the first bytes of the message are written last - the
//     mirror of the overlap ABL_READ_REV gives up on the input side.
//     0 = ascending, as ProtoXL does.
#ifndef ABL_WRITE_REV
#define ABL_WRITE_REV 0
#endif

// A reverse traversal cannot be an AXI burst, so each side's reverse knob is
// also that side's "single-beat, volatile pointer" switch. These two names say
// what the PORT looks like; the ABL_*_REV names say what the ADDRESS ORDER is.
#define ABL_NONBURST_READ  ABL_READ_REV
#define ABL_WORD_WRITE     ABL_WRITE_REV

using byte = ap_uint<8>;
using u16 = ap_uint<16>;
using u32 = ap_uint<32>;
using u64 = ap_uint<64>;

// ---------------------------------------------------------------------------
// AXI port element types.
//   in  : 512-bit beats. volatile whenever the access pattern forbids burst
//         inference (ProtoACC-like pointer reads, or a descending traversal).
//   out : 128-bit single-beat words on the ProtoACC-like path;
//         hls::vector<byte,16> on the baseline burst path, which is what lets
//         Vitis infer the write burst.
// ---------------------------------------------------------------------------
#if ABL_NONBURST_READ
typedef volatile ap_uint<512> in_port_t;
#else
typedef const ap_uint<512>    in_port_t;
#endif

#if ABL_WORD_WRITE
typedef volatile ap_uint<128> out_port_t;   // single-beat 16B stores
#else
typedef hls::vector<byte,16>  out_port_t;   // staged on chip, drained as bursts
#endif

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

// Stage 1: Read Block
void pir_reader(
    in_port_t* field_array,
    volatile ap_uint<512>* block_flags,  
    hls::stream<FieldRec> &rec_stream,
    hls::stream<hls::vector<byte,16>> &len_stream_re,
    u32 blk_logsize,
    u32 flag_offset,
	u32 iter,
    u32 iter_beats
) {
    hls::vector<byte,16> tmp_vec16;
    u32 count = 0;
    ap_uint<2> state = 0;
    ap_uint<CLOSE_LEVELS_BITS> pending_close = 0;
    FieldRec fr1;

    u32 blk_num_fields_log = blk_logsize - 4;
    u32 blk_num_fields = 1 << blk_num_fields_log; 
    u32 blk_num_beats = blk_num_fields / FIELDS_PER_BEAT;
    u64 iter_base = (u64)iter_beats * iter;    // this iteration's input region

    u32 b = 0; 
    byte status = 0;
    u32 word_base = (flag_offset * iter) >> 6;  // flag_offset is a multiple of 64

    // One 512-bit access carries 64 block flags. A cached word is reused while its lanes
    // read ready: flags only ever go 0 -> 1/2 within an iteration, so a non-zero lane is
    // always trustworthy. A zero lane may be stale, so that forces a re-read.
    ap_uint<512> flag_word = 0;
    bool word_valid = false;
    u32 cached_word = 0;

#if ABL_READ_REV
    // ---- WHOLE-INPUT REVERSE: find the end before reading anything --------
    // ProtoACC emits the wire format back-to-front, so it consumes the LAST
    // field of the input first - and it cannot name that field until the
    // producer has published the whole region, because the EOS flag is the only
    // thing that says where the region ends. Waiting for it here is the point
    // of this mode, not an accident: it removes the population/serialization
    // overlap that the forward path gets for free from the per-block handshake.
    // That lost overlap is a structural cost of the reverse dataflow, separate
    // from the cost of the descending addresses themselves.
    u32 num_blocks = 0;
    {
        byte scan = 0;
        REV_EOS_SCAN:
        while (scan != 2) {
            ap_uint<6> lane = num_blocks & (FLAGS_PER_WORD - 1);
            u32 word_idx = num_blocks >> 6;
            REV_EOS_WAIT:
            while (1) {
                if (!word_valid || cached_word != word_idx) {
                    flag_word = block_flags[word_base + word_idx];
                    cached_word = word_idx;
                    word_valid = true;
                }
                scan = (byte)(flag_word >> (8 * lane));
                if (scan != 0) {
                    break;
                }
                word_valid = false;   // stale zero, poll again
            }
            if (scan != 2) num_blocks++;   // a data block; the EOS marker is not one
        }
    }
    // Blocks now run back-to-front and the records inside each block already
    // run back-to-front, so the first record fetched is the LAST field of the
    // region and the last one fetched is field 0 of block 0.
    int rev_b = (int)num_blocks - 1;
#endif

    while ( status != 2 ) {

#if ABL_READ_REV
        // Every flag was already observed by the EOS scan, so there is no
        // per-block wait left to overlap with - the region is fully populated.
        if (rev_b < 0) {
            status = 2;             // whole region consumed -> emit EOS
        } else {
            b = (u32)rev_b;
            rev_b--;
            status = 1;
        }
#else
        ap_uint<6> lane = b & (FLAGS_PER_WORD - 1);
        u32 word_idx = b >> 6;

        BREADY_LOOP:
        while (1) {
            if (!word_valid || cached_word != word_idx) {
                flag_word = block_flags[word_base + word_idx];  // volatile: forces the access
                cached_word = word_idx;
                word_valid = true;
            }
            status = (byte)(flag_word >> (8 * lane));
            if( status != 0 ){
                break;
            }
            word_valid = false;   // stale zero, poll again
        }
#endif
        
        if( status == 2 ) {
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

#if ABL_READ_REV
        // ---- REVERSE INPUT -------------------------------------------------
        // Blocks arrive here in DESCENDING order (see the EOS scan above), and
        // each one is walked back-to-front: record index runs 1023 -> 0. A new
        // 64B beat is fetched when the index enters it from the top, at a
        // DESCENDING address, so every beat is its own single-beat AXI read
        // (AXI cannot burst downwards) at 64B granularity with no byte
        // amplification. Within a beat the four records are handed over in
        // reverse too: load gives word 3 in bits 511:384, and each subsequent
        // step shifts LEFT by 128 so the top slice walks words 3,2,1,0.
        // Nothing is re-ordered on chip - the decoder genuinely sees reversed
        // input, and the serialized result differs by design.
        const u64 rev_blk_base = iter_base + (u64)b * blk_num_beats;
        READ_LOOP:
        for (int i = (int)blk_num_fields - 1; i >= 0; --i) {
#pragma HLS PIPELINE II=1
#pragma HLS LOOP_TRIPCOUNT min=1024 max=1024   // BLOCK_SIZE/16 at BLK_SIZE_LOG=14

            ap_uint<128> rec_word;
            if ((i & (FIELDS_PER_BEAT - 1)) == (FIELDS_PER_BEAT - 1))
                beat = field_array[rev_blk_base + (u64)(i / FIELDS_PER_BEAT)];
            else beat <<= 128;
            rec_word = beat.range(511, 384);
#else
        READ_LOOP:
        for (u32 i = 0; i < blk_num_fields; ++i) {
#pragma HLS PIPELINE II=1

            // Streaming burst read: one 512-bit beat per FIELDS_PER_BEAT
            // records, then shifted. Ascending and non-volatile, which is what
            // lets Vitis coalesce the beats into a read burst.
            ap_uint<128> rec_word;
            if ((i & (FIELDS_PER_BEAT - 1)) == 0)
                beat = field_array[iter_base + (u64)b * blk_num_beats + (i / FIELDS_PER_BEAT)];
            else beat >>= 128;
            rec_word = beat.range(127, 0);
#endif  // ABL_READ_REV (loop header selection)

            byte buf16[16];
#pragma HLS ARRAY_PARTITION variable=buf16 complete

            for (int j = 0; j < 16; j++) {
#pragma HLS UNROLL
                buf16[j] = rec_word.range(8 * j + 7, 8 * j);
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
        // Forward path advances here. Under ABL_READ_REV, b is re-driven from
        // rev_b at the top of every iteration, so this increment is dead.
        b++;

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

#if ABL_READ_REV
                // Reversed input breaks start/end pairing: drop instead of
                // blocking on a full stream, so the kernel cannot deadlock.
                STACK_PROCESS_SWITCH_NB(stack_ptr, nested_payload_size, len_streams)
#else
                STACK_PROCESS_SWITCH(stack_ptr, nested_payload_size, len_streams)
#endif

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
                
#if ABL_READ_REV
                // Reversed input can flush a level that was never processed:
                // substitute 0 instead of blocking forever on an empty stream.
                STACK_FLUSH_SWITCH_NB(stack_ptr, real_len, len_streams)
#else
                STACK_FLUSH_SWITCH(stack_ptr, real_len, len_streams)
#endif
                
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
//
// Transaction granularity is the ablation knob on this port; the byte stream
// handed down by output_packer is identical in every mode.
void wire_format_writer(
    hls::stream<OutputData> & output_stream,
    out_port_t* out_array,
    u32 iter_beats
) {
    bool loop_end = false;
    u32 burst_num = 0;
    u32 valid_num = 0;

#if ABL_WRITE_REV
    // Top word of this iteration's output region: 4 x 128-bit words per 512-bit
    // beat. Logical word w is stored at (words_top - w), so the first word
    // produced lands here and the last lands at word 0.
    const u64 words_top = (u64)iter_beats * 4 - 1;
#else
    (void)iter_beats;
#endif

    while (loop_end == false) {
OUTPUT_WRITE_LOOP:
        for (u32 i = 0; i < WRITE_BURSTLEN; i++) {
#pragma HLS pipeline II = 1
            OutputData data = output_stream.read();
#if ABL_WRITE_REV
            // Reverse output: every store is its own single-beat AXI
            // transaction through a volatile pointer, at a DESCENDING address.
            // This is the "store straight to memory, back-to-front" side of a
            // ProtoACC operation.
            ap_uint<128> out_word = 0;
            for (int k = 0; k < 16; k++) {
#pragma HLS UNROLL
                out_word.range(k*8 + 7, k*8) = data.output[k];
            }
            u64 w = (u64)burst_num * WRITE_BURSTLEN + i;   // logical word index
            // Clamp so an output larger than the region cannot wrap the
            // subtraction into a wild address; the forward path would simply
            // run off the end here, so neither case is a valid result.
            out_array[words_top - (w <= words_top ? w : words_top)] = out_word;

#else   // baseline ProtoXL: staged on chip, drained as WRITE_BURSTLEN bursts
            out_array[burst_num*WRITE_BURSTLEN + i] = data.output;
#endif
            if (data.is_end == false) valid_num++;
            else loop_end = true; 
        }
        burst_num++;
    }

    // Output length header, at word 0.
    {
        u32 length_val = valid_num - 1;
#if ABL_WRITE_REV
        ap_uint<128> hdr = 0;
        hdr.range(31, 0) = length_val;
        // Logical word 0 maps to the top of the region under the reverse map.
        out_array[words_top] = hdr;
#else
        hls::vector<byte,16> data;

        data[0] = length_val.range(7, 0);
        data[1] = length_val.range(15, 8);
        data[2] = length_val.range(23, 16);
        data[3] = length_val.range(31, 24);

        for (int k = 4; k < 16; k++) data[k] = 0;
        out_array[0] = data;
#endif
    }
}

// Single PE dataflow pipeline
void serialize_single_iter(
    in_port_t* in_array,
    out_port_t* out_array,
    ap_uint<512>* ext_read,
    ap_uint<512>* ext_write,
    volatile ap_uint<512>* block_flags,  
    u32 blk_logsize,
    u32 flag_offset,
	u32 iter,
    u32 iter_beats
) {
#pragma HLS INLINE off
#pragma HLS DATAFLOW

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

    pir_reader(in_array, block_flags, rec_stream, len_stream_read, blk_logsize, flag_offset, iter, iter_beats);
    close_expander(rec_stream, len_stream_read, rec_stream_x, len_stream_x);
    encode_block_wrapper(rec_stream_x, enc_stream, pass_stream, len_stream_x, len_stream_enc);
    length_resolver(pass_stream, enc_stream, len_stream_enc, int_wstream, len_streams);

    int_wfifo(int_wstream, int_stream, type_stream, ext_wstream, ext_wfifo_done);
    int_rfifo(int_rstream, int_stream, type_stream, ext_rstream);
    ext_wfifo(ext_write, ext_wstream, ext_len, ext_wfifo_done);
    ext_rfifo(ext_read, ext_rstream, ext_len);

    length_injector(int_rstream, len_streams, fr_final, ef_final, len_final);
    output_packer(fr_final, ef_final, len_final, output_stream);
      
    wire_format_writer(output_stream, out_array, iter_beats);
}

// Kernel iteration loop

void serialize(
    in_port_t* in_array,
    out_port_t* out_array,
    ap_uint<512>* ext_read,
    ap_uint<512>* ext_write,
    volatile ap_uint<512>* block_flags,
    u32 blk_logsize,
    u32 flag_offset,
    u32 num_iterations,
    u32 iter_beats
) {
    for (u32 iter = 0; iter < num_iterations; iter++) {
        serialize_single_iter(in_array, out_array, ext_read, ext_write, block_flags, blk_logsize, flag_offset, iter, iter_beats);
    }
}

// Kernel entry point
extern "C" void protoxl(
    in_port_t* in,  out_port_t* out,  ap_uint<512>* ext_read,  ap_uint<512>* ext_write, volatile ap_uint<512>* block_flags,
    u32 blk_logsize,
    u32 flag_offset,
    u32 num_iterations,
    u32 iter_beats
) {
    // ---------------------------------------------------------------------
    // Port mapping.
    //
    // The AXI structure is deliberately held constant across every ablation:
    // same arguments, same bundles, same latency hint, same outstanding depth,
    // same number of masters per CU. Only the burst length (burstable vs.
    // single-beat) changes.
    // ---------------------------------------------------------------------

    // PIR input. Always on the host bundle, shared with block_flags, so HOST[0]
    // sees exactly one master per CU.
#if ABL_NONBURST_READ
    // Burst length pinned to the tool minimum: no multi-beat read burst can be
    // issued, which is what a pointer-chasing / descending traversal means.
    #pragma HLS INTERFACE m_axi port=in  bundle=gmem_host max_read_burst_length=1 num_read_outstanding=16 latency=128
#else
    #pragma HLS INTERFACE m_axi port=in  bundle=gmem_host max_read_burst_length=64 num_read_outstanding=16 latency=128
#endif

    // Wire-format output. The single-beat write mode pins the write burst
    // length; the baseline leaves it to the tool so the on-chip FIFO drains as
    // WRITE_BURSTLEN-beat bursts.
#if ABL_WORD_WRITE
    #pragma HLS INTERFACE m_axi port=out bundle=gmem_out max_write_burst_length=2 num_write_outstanding=16
#else
    #pragma HLS INTERFACE m_axi port=out bundle=gmem_out
#endif
    #pragma HLS INTERFACE m_axi port=ext_read  bundle=gmem_ext
    #pragma HLS INTERFACE m_axi port=ext_write bundle=gmem_ext
    #pragma HLS INTERFACE m_axi port=block_flags bundle=gmem_host

    serialize(in,  out,  ext_read,  ext_write,  block_flags,  blk_logsize, flag_offset, num_iterations, iter_beats);

}
