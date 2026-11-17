#include <ap_int.h>
#include <hls_stream.h>
#include <hls_vector.h>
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
    ap_uint<128> chunk;       // the record's own 16 B slot payload
    ap_uint<1> is_bulk;       // string payload record: its bytes travel in the bulk stream
    ap_uint<1> is_eos;
};

// 16 B payload travelling beside a FieldRec. is_bulk marks a string payload
// record, whose bytes travel separately as BulkData so the stages that only
// pass them through do not carry a 512-bit bus.
struct Chunk {
    ap_uint<128> data;
    bool is_bulk;
};

// String payload that needs no decoding: up to four 16 B slots (one PIR beat).
struct BulkData {
    ap_uint<512> data;
    ap_uint<3> nslots;
};

// kinds: 2 bits per slot (0 = plain, 1 = string header, 2 = packed header).
// cnts: 32 bits per slot, the payload slots that header is followed by.
// Both are pre-decoded in pir_loader so pir_parser's state loop only muxes them.
struct PirBeat {
    ap_uint<512> data;
    ap_uint<8> kinds;
    ap_uint<128> cnts;
    ap_uint<4> cnt_gt4;       // per slot: that count is > 4
    bool eos;
};

// Bytes handed from pack_select to output_packer: `n` new bytes that start at
// byte offset `r` (0..15) within the current output block.
struct PackIn {
    ap_uint<512> nb;
    ap_uint<7> n;
    ap_uint<4> r;
    bool eos;
};

// One spill-FIFO word as written to HBM.
struct ExtWord {
    ap_uint<1> is_valid;
    ap_uint<512> word;
};

// 0 to 4 complete 16 B output blocks.
struct OutSeg {
    ap_uint<512> data;
    ap_uint<3> nblk;
    bool is_end;
};

// A record is stored in the spill FIFOs as one 512-bit word plus a 4-bit tag
// that travels in type_stream: bit 0 = stored externally, bit 1 = bulk,
// bits 3:2 = nslots - 1. A bulk word is 64 B of payload; any other word is the
// record metadata followed by its 16 B chunk.
static ap_uint<512> pack_cm(const CompactMergedData &d, ap_uint<512> bulk_word) {
#pragma HLS INLINE
    ap_uint<512> w = 0;
    if (d.is_bulk == 1) {
        w = bulk_word;
    } else {
        w.range(0, 0)     = d.present;
        w.range(3, 1)     = d.ftype;
        w.range(4, 4)     = d.is_start;
        w.range(5, 5)     = d.is_end;
        w.range(6, 6)     = d.is_len_delim;
        w.range(38, 7)    = d.len;
        w.range(43, 39)   = d.key_val_len;
        w.range(203, 44)  = d.key_val_buf;
        w.range(331, 204) = d.chunk;
        w.range(332, 332) = d.is_eos;
    }
    return w;
}

static ap_uint<4> make_tag(ap_uint<1> is_ext, const CompactMergedData &d, ap_uint<3> bulk_nslots) {
#pragma HLS INLINE
    ap_uint<4> tag = 0;
    tag.range(0, 0) = is_ext;
    tag.range(1, 1) = d.is_bulk;
    tag.range(3, 2) = (d.is_bulk == 1) ? (ap_uint<2>)(bulk_nslots - 1) : ap_uint<2>(0);
    return tag;
}

static CompactMergedData unpack_cm(ap_uint<512> w, ap_uint<4> tag) {
#pragma HLS INLINE
    CompactMergedData d;
    d.is_bulk = tag.range(1, 1);
    if (d.is_bulk == 1) {
        d.present = 0; d.ftype = 0; d.is_start = 0; d.is_end = 0; d.is_len_delim = 0;
        d.len = 0; d.key_val_len = 0; d.key_val_buf = 0; d.is_eos = 0;
        d.chunk = 0;
    } else {
        d.present      = w.range(0, 0);
        d.ftype        = w.range(3, 1);
        d.is_start     = w.range(4, 4);
        d.is_end       = w.range(5, 5);
        d.is_len_delim = w.range(6, 6);
        d.len          = w.range(38, 7);
        d.key_val_len  = w.range(43, 39);
        d.key_val_buf  = w.range(203, 44);
        d.chunk        = w.range(331, 204);
        d.is_eos       = w.range(332, 332);
    }
    return d;
}

// One 64 B beat of the wire-format output, as written to gmem_out.
const int BEATS_PER_BURST   = WRITE_BURSTLEN / 4;
const int BEAT_BUFFER_SIZE  = WRITE_BUFFER_SIZE / 4;

struct BeatData {
    ap_uint<512> data;
    bool last;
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

// Stage 1a: Load Block. Polls the block flags and bursts 512-bit PIR beats into
// a stream; the read is unconditional so the AXI burst is inferable.
void pir_loader(
    const ap_uint<512>* field_array,
    volatile ap_uint<512>* block_flags,
    hls::stream<PirBeat> &beat_stream,
    u32 blk_logsize,
    u32 flag_offset,
    u32 iter,
    u32 iter_beats
) {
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

    while ( status != 2 ) {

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

        if( status == 2 ) {
            PirBeat pb;
            pb.data = 0;
            pb.kinds = 0;
            pb.cnts = 0;
            pb.cnt_gt4 = 0;
            pb.eos = true;
            beat_stream.write(pb);
        }
        else {
            READ_LOOP:
            for (u32 bi = 0; bi < blk_num_beats; ++bi) {
#pragma HLS PIPELINE II=1
                PirBeat pb;
                pb.data = field_array[iter_base + (u64)b * blk_num_beats + bi];
                pb.eos = false;
                for (int l = 0; l < FIELDS_PER_BEAT; l++) {
#pragma HLS UNROLL
                    ap_uint<128> slot = pb.data.range(128 * l + 127, 128 * l);
                    u32 header = slot.range(31, 0);
                    u32 len    = slot.range(63, 32);
                    u32 d0     = slot.range(95, 64);
                    u32 d1     = slot.range(127, 96);
                    bool present   = header & 0x01;
                    ap_uint<3> ftype = (header >> 1) & 0x07;
                    bool is_start  = (header >> 24) & 0x01;
                    bool is_end    = (header >> 25) & 0x01;
                    bool is_packed = (header >> 26) & 0x01;
                    if (present && !is_start && !is_end &&
                        (ftype == 0 || ftype == 1 || ftype == 5) && d0 == 0 && d1 == 0) present = false;

                    ap_uint<2> kind = 0;
                    u32 cnt = 0;
                    if (present && ftype == 2 && len > 0)      { kind = 1; cnt = (len + 15) >> 4; }
                    else if (present && is_packed && len > 0)  { kind = 2; cnt = (len + 1) >> 1; }
                    pb.kinds.range(2 * l + 1, 2 * l) = kind;
                    pb.cnts.range(32 * l + 31, 32 * l) = cnt;
                    pb.cnt_gt4[l] = (cnt > 4);
                }
                beat_stream.write(pb);
            }
            b++;
        }
    }
}

// Stage 1b: Parse Block. Headers, scalars and packed payload leave one 16 B slot
// per cycle. String payload needs no decoding, so it leaves as a bulk record of
// every remaining slot of the run that is in the current beat (up to 64 B).
void pir_parser(
    hls::stream<PirBeat> &beat_stream,
    hls::stream<FieldRec> &rec_stream,
    hls::stream<Chunk> &len_stream_re,
    hls::stream<BulkData> &bulk_stream
) {
    u32 count = 0;
    ap_uint<2> state = 0;          // 0: header/scalar, 1: string payload, 2: packed payload
    ap_uint<CLOSE_LEVELS_BITS> pending_close = 0;
    ap_uint<512> beat = 0;
    ap_uint<8> kinds = 0;
    ap_uint<128> cnts = 0;
    ap_uint<4> cnt_gt4 = 0;
    bool count_gt4 = false;        // count > 4, kept beside count so the loop never compares all 32 bits
    ap_uint<3> pos = 0;            // next slot of `beat`, always < 4 at the top of the loop

    // The next beat is fetched at the end of the iteration that drains the
    // current one, so the fetch is not in front of the slot logic.
    PirBeat first = beat_stream.read();
    bool eos = first.eos;
    beat = first.data;
    kinds = first.kinds;
    cnts = first.cnts;
    cnt_gt4 = first.cnt_gt4;

    PARSE_LOOP:
    while (!eos) {
#pragma HLS PIPELINE II=1

        ap_uint<512> sh;
        ap_uint<2> kind;
        u32 new_count;
        bool new_gt4;
        switch (pos) {
            case 0:  sh = beat;        kind = kinds.range(1, 0); new_count = cnts.range(31, 0);   new_gt4 = cnt_gt4[0]; break;
            case 1:  sh = beat >> 128; kind = kinds.range(3, 2); new_count = cnts.range(63, 32);  new_gt4 = cnt_gt4[1]; break;
            case 2:  sh = beat >> 256; kind = kinds.range(5, 4); new_count = cnts.range(95, 64);  new_gt4 = cnt_gt4[2]; break;
            default: sh = beat >> 384; kind = kinds.range(7, 6); new_count = cnts.range(127, 96); new_gt4 = cnt_gt4[3]; break;
        }

        // count > 4 after taking 1..4 slots, straight from the count register
        bool gt5 = (count > 5), gt6 = (count > 6), gt7 = (count > 7), gt8 = (count > 8);
        u32 count_m1 = count - 1, count_m2 = count - 2, count_m3 = count - 3, count_m4 = count - 4;
        ap_uint<3> count_low = count.range(2, 0);   // exact while !count_gt4
        bool beat_done;

        byte buf16[16];
#pragma HLS ARRAY_PARTITION variable=buf16 complete
        for (int j = 0; j < 16; j++) {
#pragma HLS UNROLL
            buf16[j] = sh.range(8 * j + 7, 8 * j);
        }

        u32 header = (u32)buf16[0] | ((u32)buf16[1] << 8) | ((u32)buf16[2] << 16) | ((u32)buf16[3] << 24);

        FieldRec fr1;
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

        Chunk ck;
        ck.data = 0;
        ck.is_bulk = false;
        BulkData bulk;
        bulk.data = 0;
        bulk.nslots = 1;
        ap_uint<3> consumed = 1;

        if (state == 0) {
            // a close on a len-delimited field fires after its payload run
            if (kind != 0) {
                state = kind;
                count = new_count;
                count_gt4 = new_gt4;
                pending_close = fr1.close_levels;
                fr1.close_levels = 0;
            }
            beat_done = (pos == 3);
        }
        else {
            fr1.present = 0; fr1.ftype = 0; fr1.is_start = false; fr1.is_end = false;
            fr1.is_packed = false; fr1.field_num = 0; fr1.len = 0;
            fr1.close_levels = 0;

            bool run_done;
            if (state == 1) {
                // string payload: take every slot of the run left in this beat
                ap_uint<3> in_beat = 4 - pos;
                run_done = !count_gt4 && (count_low <= in_beat);
                ap_uint<3> k = run_done ? count_low : in_beat;
                beat_done = !run_done || (count_low == in_beat);
                switch (in_beat) {
                    case 1:  count_gt4 = gt5; count = count_m1; break;
                    case 2:  count_gt4 = gt6; count = count_m2; break;
                    case 3:  count_gt4 = gt7; count = count_m3; break;
                    default: count_gt4 = gt8; count = count_m4; break;
                }
                if (run_done) count = 0;
                switch (k) {
                    case 1:  bulk.data = sh.range(127, 0); break;
                    case 2:  bulk.data = sh.range(255, 0); break;
                    case 3:  bulk.data = sh.range(383, 0); break;
                    default: bulk.data = sh; break;
                }
                bulk.nslots = k;
                ck.is_bulk = true;
                consumed = k;
            }
            else {
                // packed payload: one slot per cycle, encoded downstream
                ck.data = sh.range(127, 0);
                run_done = !count_gt4 && (count_low == 1);
                count_gt4 = gt5;
                count = count_m1;
                beat_done = (pos == 3);
            }

            if (run_done) { state = 0; fr1.close_levels = pending_close; pending_close = 0; }
        }

        rec_stream.write(fr1);
        len_stream_re.write(ck);
        if (ck.is_bulk) bulk_stream.write(bulk);

        if (beat_done) {
            PirBeat pb = beat_stream.read();
            eos = pb.eos;
            beat = pb.data;
            kinds = pb.kinds;
            cnts = pb.cnts;
            cnt_gt4 = pb.cnt_gt4;
            pos = 0;
        }
        else {
            pos += consumed;
        }
    }

    FieldRec dummy_fr;
    dummy_fr.present = 0;
    dummy_fr.close_levels = 0;
    dummy_fr.is_eos = true;
    Chunk dummy_ck;
    dummy_ck.data = 0;
    dummy_ck.is_bulk = false;
    rec_stream.write(dummy_fr);
    len_stream_re.write(dummy_ck);
}

void close_expander(
    hls::stream<FieldRec> &in_rec,
    hls::stream<Chunk> &in_len,
    hls::stream<FieldRec> &out_rec,
    hls::stream<Chunk> &out_len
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

            Chunk zero_ck;
            zero_ck.data = 0;
            zero_ck.is_bulk = false;

            out_rec.write(fe);
            out_len.write(zero_ck);
            pending--;
        }
        else {
            FieldRec fr = in_rec.read();
            Chunk chunk = in_len.read();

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
    hls::stream<Chunk> &len_stream_in,  
    hls::stream<Chunk> &len_stream_out
) {
    u32 packed_elements_left = 0;
    byte packed_varint_type = 0;
    
    ENCODE_LOOP:
    while (true) {
    #pragma HLS PIPELINE II=1 style=stp
        FieldRec fr = rec_stream.read();
        Chunk payload_ck = len_stream_in.read();
        hls::vector<byte,16> payload;
        for (int k = 0; k < 16; k++) {
#pragma HLS UNROLL
            payload[k] = payload_ck.data.range(8 * k + 7, 8 * k);
        }
        
        if (fr.is_eos) {
            EncodedField ef_dummy; 
            ef_dummy.is_eos = true;
            for(int i=0; i<20; i++) ef_dummy.key_val_buf[i] = 0;
            encoded_stream.write(ef_dummy);
            pass_stream.write(fr);
            len_stream_out.write(payload_ck);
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
        len_stream_out.write(payload_ck);
    }
}

// Stage 3-1: Stack Process
void length_resolver(
    hls::stream<FieldRec> &pass_stream,
    hls::stream<EncodedField> &encoded_stream,
    hls::stream<Chunk> &len_stream, 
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
        Chunk in_chunk = len_stream.read();

        CompactMergedData cm_data;
        cm_data.present      = (ap_uint<1>)in_fr.present;
        cm_data.ftype        = (ap_uint<3>)in_fr.ftype;
        cm_data.is_start     = (ap_uint<1>)in_ef.is_start;
        cm_data.is_end       = (ap_uint<1>)in_ef.is_end;
        cm_data.is_len_delim = (ap_uint<1>)in_ef.is_len_delim;
        cm_data.len          = in_fr.len;
        cm_data.key_val_len  = in_ef.key_val_len;
        cm_data.chunk        = in_chunk.data;
        cm_data.is_bulk      = (ap_uint<1>)in_chunk.is_bulk;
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
	hls::stream<BulkData> & bulk_stream,
	hls::stream<ap_uint<512>> & int_stream,
	hls::stream<ap_uint<4>> & type_stream,
	hls::stream<ExtWord> & ext_wstream,
	hls::stream<ap_uint<1>> & ext_wfifo_done
){
	ap_uint<2> state = 0;
	//0: int_fifo, 1: ext_fifo, 2: ext_fifo_zero_padding
	bool stream_data_valid = false;
	CompactMergedData stream_data;
	ap_uint<512> bulk_word = 0;    // payload of the buffered record when it is bulk
	ap_uint<3> bulk_nslots = 1;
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

			ExtWord stream_data_ext;
			stream_data_ext.word = pack_cm(stream_data, bulk_word);
			if( state == 1 && stream_data_valid == true ){
				stream_data_ext.is_valid = 1;
				type_stream.write(make_tag(1, stream_data, bulk_nslots));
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
					int_stream.write(pack_cm(stream_data, bulk_word)); 
					type_stream.write(make_tag(0, stream_data, bulk_nslots));
				}
				loop_done = true;
			}
			else if( int_stream_full == true && stream_data_valid == true ){
				ext_wfifo_done.write(0);
				state = 1;
			}
			else if( stream_data_valid == true ){
				int_stream.write(pack_cm(stream_data, bulk_word));
				type_stream.write(make_tag(0, stream_data, bulk_nslots));
				stream_data_valid = false;
			}
		}

		if( stream_data_valid == false && eos_seen == false ){
			bool read_success = int_wstream.read_nb(stream_data);
			if( read_success == true ){
				stream_data_valid = true;
				// the parser wrote this record's payload before the record
				// itself left it, so the payload is already waiting
				if( stream_data.is_bulk == 1 ){
					BulkData bd = bulk_stream.read();
					bulk_word = bd.data;
					bulk_nslots = bd.nslots;
				}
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
	hls::stream<BulkData> & bulk_out_stream,
	hls::stream<ap_uint<512>> & int_stream,
	hls::stream<ap_uint<4>> & type_stream,
	hls::stream<ap_uint<512>> & ext_rstream
){
	bool loop_done = false;

INT_RFIFO_LOOP:
	while(loop_done == false){
#pragma HLS pipeline II=1
		if( !type_stream.empty() ){
			ap_uint<4> tag = type_stream.read();
			ap_uint<512> word;

			if( tag[0] == 0 ){
				word = int_stream.read();
			}
			else{
				word = ext_rstream.read();
			}
			CompactMergedData stream_data = unpack_cm(word, tag);
			if( stream_data.is_bulk == 1 ){
				BulkData bd;
				bd.data = word;
				bd.nslots = (ap_uint<3>)tag.range(3, 2) + 1;
				bulk_out_stream.write(bd);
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
	hls::stream<ExtWord> & ext_wstream,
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
					ExtWord stream_data = ext_wstream.read();
					ext_write[EXT_FIFO_BURSTLEN*wptr+i] = stream_data.word;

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
	hls::stream<ap_uint<512>> & ext_rstream,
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

					if( i < valid_num ){
						ext_rstream.write(ext_data);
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
    hls::stream<Chunk> &out_len_stream
) {
#pragma HLS INLINE off 

    ap_uint<4> stack_ptr = 0;

FLUSH_LOOP:
    while (true) {
#pragma HLS PIPELINE II=1

        CompactMergedData cm_data = merged_stream.read();
        
        FieldRec fr;
        EncodedField ef;
        Chunk chunk;
        chunk.data = cm_data.chunk;
        chunk.is_bulk = (bool)cm_data.is_bulk;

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

// Stage 4a: Select. Decides which bytes each record contributes (its key/value,
// or string payload) and at which byte offset of the output block they start.
void pack_select(
    hls::stream<FieldRec> &fr_stream,
    hls::stream<EncodedField> &ef_stream,
    hls::stream<Chunk> &len_stream,
    hls::stream<BulkData> &bulk_out_stream,
    hls::stream<PackIn> &pack_stream
) {
    ap_uint<4> r = 0;           // bytes already in the current output block
    ap_uint<1> state = 0;
    u32 remaining_len = 0;

SELECT_LOOP:
    while (true) {
#pragma HLS PIPELINE II=1 style=stp

        FieldRec fr = fr_stream.read();
        EncodedField ef = ef_stream.read();
        Chunk ck = len_stream.read();
        BulkData bd;
        bd.data = 0;
        bd.nslots = 1;
        if (ck.is_bulk) bd = bulk_out_stream.read();

        PackIn pi;
        pi.nb = 0;
        pi.n = 0;
        pi.r = r;
        pi.eos = fr.is_eos;

        if (fr.is_eos) {
            pack_stream.write(pi);
            break;
        }

        if (state != 0 || !fr.is_end) {
            if (state == 0) {
                for (int j = 0; j < 20; j++) {
#pragma HLS UNROLL
                    pi.nb.range(j*8 + 7, j*8) = ef.key_val_buf[j];
                }
                pi.n = ef.key_val_len;

                if (fr.is_start || fr.present == 0 || fr.ftype == 0) state = 0;
                else if (fr.ftype == 2 && fr.len > 0) { state = 1; remaining_len = fr.len; }
                else state = 0;
            }
            else {
                pi.nb = bd.data;
                ap_uint<7> avail = (ap_uint<7>)bd.nslots << 4;
                if (remaining_len > (u32)avail) { pi.n = avail; remaining_len -= avail; state = 1; }
                else { pi.n = (ap_uint<7>)remaining_len; remaining_len = 0; state = 0; }
            }
        }

        r = r + (ap_uint<4>)pi.n.range(3, 0);

        if (pi.n != 0) pack_stream.write(pi);
    }
}

// Stage 4b: Align. Appends the new bytes to a residue of < 16 bytes and emits
// every complete 16 B block that forms: up to 2 for a key/value, up to 4 for a
// bulk string record. Only the residue is carried between cycles.
void output_packer(
    hls::stream<PackIn> &pack_stream,
    hls::stream<OutSeg> & output_stream
) {
    ap_uint<128> residue = 0;   // low `r` bytes are valid
    ap_uint<4> r_final = 0;

    // Placeholder: reserve a full 64 B beat (4 blocks) so the final length
    // stamp at out_array[0] cannot clobber payload.
    {
        OutSeg seg;
        seg.data = 0;
        seg.nblk = 4;
        seg.is_end = false;
        output_stream.write(seg);
    }
    u32 blk_count_total = 4;

MERGE_LOOP:
    while (true) {
#pragma HLS PIPELINE II=1 style=stp

        PackIn pi = pack_stream.read();

        if (pi.eos) {
            r_final = pi.r;
            break;
        }

        // 80 bytes: the new bytes placed at byte offset r
        ap_uint<640> shifted = ((ap_uint<640>)pi.nb) << ((ap_uint<7>)pi.r << 3);

        // first block: residue below offset r, new bytes above it
        ap_uint<128> low;
        for (int j = 0; j < 16; j++) {
#pragma HLS UNROLL
            low.range(j*8 + 7, j*8) = (j < pi.r) ? residue.range(j*8 + 7, j*8) : shifted.range(j*8 + 7, j*8);
        }

        ap_uint<7> total = (ap_uint<7>)pi.r + pi.n;   // <= 15 + 64
        ap_uint<3> nblk = total >> 4;

        switch (nblk) {
            case 0:  residue = low;                     break;
            case 1:  residue = shifted.range(255, 128); break;
            case 2:  residue = shifted.range(383, 256); break;
            case 3:  residue = shifted.range(511, 384); break;
            default: residue = shifted.range(639, 512); break;
        }

        if (nblk != 0) {
            OutSeg seg;
            seg.data.range(127, 0)   = low;
            seg.data.range(511, 128) = shifted.range(511, 128);
            seg.nblk = nblk;
            seg.is_end = false;
            output_stream.write(seg);
            blk_count_total += nblk;
        }
    }

    // End of stream: flush the partial block, then pad to a whole write burst.
    if (r_final > 0) {
        OutSeg seg;
        seg.data = 0;
        for (int j = 0; j < 16; j++) {
#pragma HLS UNROLL
            seg.data.range(j*8 + 7, j*8) = (j < r_final) ? residue.range(j*8 + 7, j*8) : ap_uint<8>(0);
        }
        seg.nblk = 1;
        seg.is_end = false;
        output_stream.write(seg);
        blk_count_total++;
    }

    u32 pad_blocks = WRITE_BURSTLEN - (blk_count_total % WRITE_BURSTLEN);
PAD_LOOP:
    while (pad_blocks > 0) {
#pragma HLS PIPELINE II=1
        ap_uint<3> k = (pad_blocks >= 4) ? (ap_uint<3>)4 : (ap_uint<3>)pad_blocks;
        OutSeg seg;
        seg.data = 0;
        seg.nblk = k;
        seg.is_end = true;
        output_stream.write(seg);
        pad_blocks -= k;
    }
}

// Stage 5a: gather 16 B blocks (0 to 4 per segment) into 64 B beats
void beat_gather(
    hls::stream<OutSeg> & output_stream,
    hls::stream<BeatData> & beat_stream,
    hls::stream<u32> & valid_blocks
) {
    ap_uint<384> pend = 0;      // low `p` blocks are valid
    ap_uint<2> p = 0;
    u32 valid_num = 0;
    bool seen_end = false;
    u32 beat_idx = 0;           // beat position within the current write burst

    // output_packer pads to a whole multiple of WRITE_BURSTLEN blocks, so the
    // stream ends exactly on a burst boundary; the beat that closes that burst
    // carries `last`.
GATHER_LOOP:
    while (true) {
#pragma HLS PIPELINE II=1
        OutSeg seg = output_stream.read();

        if (seg.is_end == false) valid_num += seg.nblk;
        else seen_end = true;

        ap_uint<512> masked = 0;
        switch (seg.nblk) {
            case 0:  masked = 0; break;
            case 1:  masked.range(127, 0) = seg.data.range(127, 0); break;
            case 2:  masked.range(255, 0) = seg.data.range(255, 0); break;
            case 3:  masked.range(383, 0) = seg.data.range(383, 0); break;
            default: masked = seg.data; break;
        }

        ap_uint<896> comb = 0;
        switch (p) {
            case 0:  comb.range(511, 0)   = masked; break;
            case 1:  comb.range(127, 0)   = pend.range(127, 0); comb.range(639, 128) = masked; break;
            case 2:  comb.range(255, 0)   = pend.range(255, 0); comb.range(767, 256) = masked; break;
            default: comb.range(383, 0)   = pend.range(383, 0); comb.range(895, 384) = masked; break;
        }

        ap_uint<4> total = (ap_uint<4>)p + seg.nblk;   // <= 3 + 4

        if (total >= 4) {
            BeatData bd;
            bd.data = comb.range(511, 0);
            bd.last = (seen_end && beat_idx == BEATS_PER_BURST - 1);
            beat_stream.write(bd);

            pend = comb.range(895, 512);
            p = total - 4;
            if (beat_idx == BEATS_PER_BURST - 1) beat_idx = 0;
            else beat_idx++;

            if (bd.last) break;
        }
        else {
            pend = comb.range(383, 0);
            p = total;
        }
    }

    valid_blocks.write(valid_num);
}

// Stage 5b: one 64 B beat per cycle; the write is unconditional so the
// WRITE_BURSTLEN/4-beat burst is inferable.
void beat_writer(
    hls::stream<BeatData> & beat_stream,
    hls::stream<u32> & valid_blocks,
    ap_uint<512>* out_array
) {
    bool loop_end = false;
    u32 burst_num = 0;

    while (loop_end == false) {
WRITE_LOOP:
        for (u32 j = 0; j < BEATS_PER_BURST; j++) {
#pragma HLS PIPELINE II=1
            BeatData bd = beat_stream.read();
            out_array[burst_num*BEATS_PER_BURST + j] = bd.data;
            if (bd.last) loop_end = true;
        }
        burst_num++;
    }

    {
        u32 valid_num = valid_blocks.read();
        u32 length_val = valid_num - 4;   // 4 reserved header blocks
        ap_uint<512> hdr = 0;
        hdr.range(31, 0) = length_val;
        out_array[0] = hdr;
    }
}

// Single PE dataflow pipeline
void serialize_single_iter(
    const ap_uint<512>* in_array,  
    ap_uint<512>* out_array, 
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
    hls::stream<Chunk> len_stream_read("len_stream_read");
#pragma HLS STREAM variable=len_stream_read depth=REC_STREAM_DEPTH

    hls::stream<FieldRec> rec_stream_x("rec_stream_x");
#pragma HLS STREAM variable=rec_stream_x depth=REC_STREAM_DEPTH
    hls::stream<Chunk> len_stream_x("len_stream_x");
#pragma HLS STREAM variable=len_stream_x depth=REC_STREAM_DEPTH

    hls::stream<FieldRec> pass_stream("pass_stream");
#pragma HLS STREAM variable=pass_stream depth=PASS_STREAM_DEPTH
    hls::stream<EncodedField> enc_stream("enc_stream");
#pragma HLS STREAM variable=enc_stream depth=ENC_STREAM_DEPTH
    hls::stream<Chunk> len_stream_enc("len_stream_enc"); 
#pragma HLS STREAM variable=len_stream_enc depth=ENC_STREAM_DEPTH

    hls::stream<sublen_type> len_streams[LEN_STREAM_COUNT];
#pragma HLS STREAM variable=len_streams depth=LEN_STREAMS_DEPTH

    hls::stream<PirBeat> pir_beat_stream("pir_beat_stream");
#pragma HLS STREAM variable=pir_beat_stream depth=4
    // String payload bypasses the stages that only pass it through. A writer
    // puts a record and its payload out in the same cycle, so a reader holding
    // a bulk record always finds its payload waiting.
    //
    // Depth matters for liveness, not just throughput. The stages in between
    // are stalling pipelines: they hold their last few records until more
    // input arrives. If a bypass FIFO could fill while every record it belongs
    // to is still held upstream of the reader, the writer would block and
    // nothing would ever push those records out. Each depth must therefore
    // exceed the records the bypassed stages (and the reader) can hold back:
    // under 10 on either side, so 32 leaves a wide margin. (A depth of 4 on
    // bulk_out_stream deadlocked in hw_emu.)
    hls::stream<BulkData> bulk_stream("bulk_stream");
#pragma HLS STREAM variable=bulk_stream depth=32
    hls::stream<BulkData> bulk_out_stream("bulk_out_stream");
#pragma HLS STREAM variable=bulk_out_stream depth=32

    hls::stream<ap_uint<512>> int_stream;
#pragma HLS STREAM variable=int_stream depth=MAX_SUBBUF_SIZE
#pragma HLS bind_storage variable=int_stream type=fifo impl=uram
    hls::stream<ap_uint<4>> type_stream;
#pragma HLS STREAM variable=type_stream depth=EXT_FIFO_SIZE
    hls::stream<ap_uint<1>> ext_wfifo_done;
#pragma HLS STREAM variable=ext_wfifo_done depth=2
    hls::stream<CompactMergedData> int_wstream;
#pragma HLS STREAM variable=int_wstream depth=8
    hls::stream<CompactMergedData> int_rstream;
#pragma HLS STREAM variable=int_rstream depth=8
    hls::stream<ExtWord> ext_wstream;
#pragma HLS STREAM variable=ext_wstream depth=2
    hls::stream<ap_uint<512>> ext_rstream;
#pragma HLS STREAM variable=ext_rstream depth=2
    hls::stream<ap_uint<LEFBL>> ext_len;
#pragma HLS STREAM variable=ext_len depth=EXT_FIFO_LEN_DEPTH

    hls::stream<FieldRec> fr_final("fr_final");
#pragma HLS STREAM variable=fr_final depth=2
    hls::stream<EncodedField> ef_final("ef_final");
#pragma HLS STREAM variable=ef_final depth=2
    hls::stream<Chunk> len_final("len_final"); 
#pragma HLS STREAM variable=len_final depth=2

    hls::stream<PackIn> pack_stream("pack_stream");
#pragma HLS STREAM variable=pack_stream depth=2
    hls::stream<OutSeg> output_stream;
#pragma HLS STREAM variable=output_stream depth=2

    hls::stream<BeatData> beat_stream("beat_stream");
#pragma HLS STREAM variable=beat_stream depth=BEAT_BUFFER_SIZE
    hls::stream<u32> valid_blocks("valid_blocks");
#pragma HLS STREAM variable=valid_blocks depth=2

    pir_loader(in_array, block_flags, pir_beat_stream, blk_logsize, flag_offset, iter, iter_beats);
    pir_parser(pir_beat_stream, rec_stream, len_stream_read, bulk_stream);
    close_expander(rec_stream, len_stream_read, rec_stream_x, len_stream_x);
    encode_block_wrapper(rec_stream_x, enc_stream, pass_stream, len_stream_x, len_stream_enc);
    length_resolver(pass_stream, enc_stream, len_stream_enc, int_wstream, len_streams);

    int_wfifo(int_wstream, bulk_stream, int_stream, type_stream, ext_wstream, ext_wfifo_done);
    int_rfifo(int_rstream, bulk_out_stream, int_stream, type_stream, ext_rstream);
    ext_wfifo(ext_write, ext_wstream, ext_len, ext_wfifo_done);
    ext_rfifo(ext_read, ext_rstream, ext_len);

    length_injector(int_rstream, len_streams, fr_final, ef_final, len_final);
    pack_select(fr_final, ef_final, len_final, bulk_out_stream, pack_stream);
    output_packer(pack_stream, output_stream);
      
    beat_gather(output_stream, beat_stream, valid_blocks);
    beat_writer(beat_stream, valid_blocks, out_array);
}

// Kernel iteration loop

void serialize(
    const ap_uint<512>* in_array,  
    ap_uint<512>* out_array, 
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
    const ap_uint<512>* in,  ap_uint<512>* out,  ap_uint<512>* ext_read,  ap_uint<512>* ext_write, volatile ap_uint<512>* block_flags,
    u32 blk_logsize,
    u32 flag_offset,
    u32 num_iterations,
    u32 iter_beats
) {
    // Port mapping
    #pragma HLS INTERFACE m_axi port=in  bundle=gmem_host max_read_burst_length=64 num_read_outstanding=16 latency=128
    #pragma HLS INTERFACE m_axi port=out bundle=gmem_out
    #pragma HLS INTERFACE m_axi port=ext_read  bundle=gmem_ext
    #pragma HLS INTERFACE m_axi port=ext_write bundle=gmem_ext
    #pragma HLS INTERFACE m_axi port=block_flags bundle=gmem_host

    serialize(in,  out,  ext_read,  ext_write,  block_flags,  blk_logsize, flag_offset, num_iterations, iter_beats);

}
