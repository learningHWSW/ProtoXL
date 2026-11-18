// Protobuf deserialization accelerator, one decode PE: types, LaneWindow, helpers, then stages wire_reader -> beat_mask -> pre_decoder -> post_decoder -> pdir_packer -> pk_splicer -> beat_pack -> pdir_writer (bulk path via bulk_align).


#include <ap_int.h>
#include <hls_stream.h>
#include <hls_vector.h>
#include <stdint.h>
#include "deserialize.h"


// ----------------------------------------------------------- 1. scalar aliases

using byte = ap_uint<8>;
using u16  = ap_uint<16>;
using u32  = ap_uint<32>;
using u64  = ap_uint<64>;

using lane_t = ap_uint<128>;    // a 16-byte word in memory

using slot_t = ap_uint<128>;    // one 16-byte PDIR slot
using beat_t = ap_uint<DE_BEAT_BITS>;   // one 64-byte memory beat, both ports


// ------------------------------------------------------------ 2. tag constants

const int EV_SCALAR   = 0;
const int EV_STRING   = 1;
const int EV_START    = 2;
const int EV_END      = 3;
const int EV_PK_START = 4;   // packed array header; elements follow as EV_PK_DATA
const int EV_PK_DATA  = 5;
const int EV_PK_END   = 6;
const int EV_EOS      = 7;
const int EV_STR_DATA = 8;   // 16 bytes of copied string payload

const int T_DATA     = 0;   // an ordinary slot, pass it through
const int T_PK_START = 1;   // packed header; count valid only if `known`
const int T_PK_PAY   = 2;   // packed payload slot
const int T_PK_END   = 3;   // packed end; `count` is the element count
const int T_EOS      = 4;   // end of stream
const int T_BULK     = 5;   // string header whose payload is on the bulk path

const int PH_KEY   = 0;   // pop finished frames, then decode one key varint
const int PH_RIDX  = 1;   // rom_index beat -> entry index; decode the value
const int PH_RENT  = 2;   // rom_entry beat -> descriptor; emit
const int PH_STR   = 3;   // copy one <=16-byte string chunk
const int PH_SKIP  = 4;   // retire one <=16-byte run of an unknown payload
const int PH_PKH   = 5;   // open a packed chunk: EV_PK_START, count not yet known
const int PH_PKF   = 6;   // decode one packed element and emit it
const int PH_PKD   = 7;   // emit EV_PK_END, which carries the count
const int PH_POP   = 8;   // emit EV_END and pop
const int PH_DRAIN = 9;   // discard lanes to the end marker
const int PH_EOS   = 10;  // emit EV_EOS and stop
const int PH_BLK_HEAD = 11;  // bulk: flush the window, forward the first beat
const int PH_BLK_CUR  = 12;  // bulk: forward the current beat (payload began in the one before)
const int PH_BLK_RUN  = 13;  // bulk: read and forward one whole beat per cycle


// ------------------------------------------------- 3. dataflow payload structs

struct Lane {
    ap_uint<128> data;
    ap_uint<5>   keep;   // valid bytes in `data`, 0..16; the end marker carries 0
    ap_uint<1>   last;
};

struct FieldEvent {
    ap_uint<4>  kind;   // 4 bits: there are 9 event kinds, not 8
    ap_uint<3>  ftype;
    ap_uint<4>  vtype;
    u16         field_num;
    u32         len;         // string bytes | packed element count
    u32         dst_offset;
    u32         wire_offset; // zero-copy string reference
    u64         value;       // scalar value, or one packed element
    ap_uint<128> chunk;      // EV_STR_DATA: 16 bytes of string payload
    ap_uint<1>  is_eos;
    ap_uint<1>  needs_conv;
    ap_uint<1>  bulk;        // EV_STRING: payload travels on the bulk path
};

struct BuiltSlot {
    slot_t     data;
    ap_uint<3> tag;
    u32        count;
    ap_uint<1> known;
};

struct OutSlot {
    slot_t     data;
    ap_uint<1> is_end;
    ap_uint<1> bulk;    // a string header; its payload follows on the bulk stream
    ap_uint<1> fin;     // the last slot of the stream; beat_pack pads from here
};

// Beat carriers give each loop one access per stream per iteration, since four accesses to one port force II>=4.
struct WBeat {              // wire_reader -> beat_mask
    beat_t     data;
    ap_uint<7> keep;        // valid BYTES in this beat, 0..64
    ap_uint<1> last;
};

struct MBeat {              // beat_mask -> pre_decoder
    beat_t      data;       // bytes at and above `keep` are zero
    ap_uint<7>  keep;
    ap_uint<20> lkeep;      // per-lane valid bytes, 4 x 5 bits, each 0..16
    ap_uint<1>  last;
};

// String bulk path: long payloads skip the lane domain (pre_decoder forwards raw beats, bulk_align aligns them, beat_pack splices them in).
struct BulkBeat {           // pre_decoder -> bulk_align
    beat_t     data;
    ap_uint<6> s;           // first: payload offset within this beat
    u32        len;         // first: payload bytes
    ap_uint<1> first;
    ap_uint<1> last;        // the beat holding the payload's final byte
    ap_uint<1> abort;       // the wire ended inside the payload
    ap_uint<1> eos;         // end of message; terminates bulk_align
};

struct BulkWord {           // bulk_align -> beat_pack
    beat_t     data;        // slot-aligned payload, zero above the last byte
    ap_uint<3> n;           // slots in this word, 0..4 (0 only on an abort)
    ap_uint<1> last;
};

struct OBeat {              // beat_pack -> pdir_writer
    beat_t     data;
    ap_uint<3> nvalid;      // slots here with is_end clear, 0..4
    ap_uint<1> last;        // this beat carries the first is_end
};


// --------------------------------------------------------------- 4. LaneWindow

class LaneWindow {
public:
    void init() {
#pragma HLS INLINE
        buf_ = 0;
        valid_ = 0;
        pos_ = 0;
    }

    void push_lane(const Lane& l) {
#pragma HLS INLINE
        buf_ |= ((ap_uint<DE_WINDOW_BITS>)l.data) << (valid_ * 8);
        valid_ += l.keep;
        if (l.last) saw_last_ = true;
    }

    void consume(ap_uint<6> k) {
#pragma HLS INLINE
        buf_ >>= (k * 8);
        valid_ -= k;
        pos_ += k;
    }

    // Bulk-path exit: the window is empty and the walk resumes at `p`.
    void set_pos(u32 p) {
#pragma HLS INLINE
        pos_ = p;
    }
    void mark_last() {
#pragma HLS INLINE
        saw_last_ = true;
    }

    byte at(ap_uint<6> i) const {
#pragma HLS INLINE
        return (byte)buf_.range(i * 8 + 7, i * 8);
    }
    ap_uint<DE_WINDOW_BITS> raw() const {
#pragma HLS INLINE
        return buf_;
    }
    ap_uint<6> avail() const {
#pragma HLS INLINE
        return valid_;
    }
    u32 pos() const {
#pragma HLS INLINE
        return pos_;
    }
    bool saw_last() const {
#pragma HLS INLINE
        return saw_last_;
    }

private:
    ap_uint<DE_WINDOW_BITS> buf_ = 0;
    ap_uint<6> valid_ = 0;
    u32 pos_ = 0;
    bool saw_last_ = false;
};


// ------------------------------------------------------------- 5. pure helpers

static ap_uint<4> popcount10(ap_uint<10> v) {
#pragma HLS INLINE
    const ap_uint<2> a  = (ap_uint<2>)v[0] + (ap_uint<2>)v[1];
    const ap_uint<2> b  = (ap_uint<2>)v[2] + (ap_uint<2>)v[3];
    const ap_uint<2> c  = (ap_uint<2>)v[4] + (ap_uint<2>)v[5];
    const ap_uint<2> d  = (ap_uint<2>)v[6] + (ap_uint<2>)v[7];
    const ap_uint<2> e  = (ap_uint<2>)v[8] + (ap_uint<2>)v[9];
    const ap_uint<3> ab = (ap_uint<3>)a + (ap_uint<3>)b;
    const ap_uint<3> cd = (ap_uint<3>)c + (ap_uint<3>)d;
    return (ap_uint<4>)ab + (ap_uint<4>)cd + (ap_uint<4>)e;
}

static ap_uint<5> varint_len(const LaneWindow& w) {
#pragma HLS INLINE
    const ap_uint<6> avail = w.avail();
    ap_uint<10> term = 0;
TERM_BITS:
    for (int i = 0; i < 10; i++) {
#pragma HLS UNROLL
        term[i] = ((w.at((ap_uint<6>)i) & 0x80) == 0) && ((ap_uint<6>)i < avail);
    }
    if (term == 0) return 0;                       // no terminator in reach
    const ap_uint<10> below = (ap_uint<10>)(term - (ap_uint<10>)1) &
                              (ap_uint<10>)(~term);
    return (ap_uint<5>)(popcount10(below) + (ap_uint<4>)1);
}

static u64 decode_varint(const LaneWindow& w, ap_uint<5> len) {
#pragma HLS INLINE
    ap_uint<70> acc = 0;
DVAR_FIELDS:
    for (int i = 0; i < 10; i++) {
#pragma HLS UNROLL
        acc.range(7 * i + 6, 7 * i) =
            ((ap_uint<5>)i < len) ? (ap_uint<7>)(w.at((ap_uint<6>)i) & 0x7F)
                                  : (ap_uint<7>)0;
    }
    return (u64)acc;                               // the 10th byte's top bits drop
}

// Callers pass 4 or 8, so this is one concatenation and one mask.
static u64 decode_fixed(const LaneWindow& w, int nbytes) {
#pragma HLS INLINE
    ap_uint<64> full = 0;
DFIX_BYTES:
    for (int i = 0; i < 8; i++) {
#pragma HLS UNROLL
        full.range(8 * i + 7, 8 * i) = w.at((ap_uint<6>)i);
    }
    return (nbytes >= 8) ? (u64)full : (u64)(full & (ap_uint<64>)0xFFFFFFFFull);
}

static ap_int<32> zigzag_dec32(u32 v) {
#pragma HLS INLINE
    return (ap_int<32>)((v >> 1) ^ (~(v & 1) + 1));
}

static ap_int<64> zigzag_dec64(u64 v) {
#pragma HLS INLINE
    return (ap_int<64>)((v >> 1) ^ (~(v & 1) + 1));
}

static u64 to_app_value(u64 raw, ap_uint<4> vtype) {
#pragma HLS INLINE
    switch (vtype) {
        case 2:  return (u64)(u32)raw;                             // int32: truncate
        case 4:  return (u64)(u32)zigzag_dec32((u32)raw);          // sint32
        case 5:  return (u64)zigzag_dec64(raw);                    // sint64
        case 6:  return raw ? (u64)1 : (u64)0;                     // bool
        case 0:  return (u64)(u32)raw;                             // uint32
        default: return raw;                                       // int64/uint64
    }
}

static void charge_levels(u32 st_remaining[DE_MAX_STACK_DEPTH], ap_uint<5> sp,
                          u32 n, bool& malformed) {
#pragma HLS INLINE
CHARGE_LEVELS:
    for (int d = 0; d < DE_MAX_STACK_DEPTH; d++) {
#pragma HLS UNROLL
        if (d <= sp) {
            if (st_remaining[d] < n) malformed = true;
            else st_remaining[d] -= n;
        }
    }
}


// --------------------------------------- 6. pipeline stages, in dataflow order

// Streaming ingest: spins on host flag words and reads exactly each chunk's declared bytes in 64-beat bursts at II=1 until EOS.
void wire_reader(
    const beat_t* wire_in,
    volatile u32* in_flags,
    hls::stream<WBeat>& beat_out,
    u32 in_flag_base,
    u32 in_flag_offset,
    u32 iter
) {
    // Same addressing as the output side; see pdir_writer.
    const u32 flag_off = in_flag_base + in_flag_offset * iter;

    bool eos = false;
    u32 beat_base = 0;      // beats already consumed, i.e. where this chunk starts
    u32 c = 0;              // chunk index into the flag run

    CHUNK_LOOP:
    while (!eos) {
#pragma HLS LOOP_TRIPCOUNT min=1 max=4

        // Spin until the host publishes this chunk; the volatile local stops the load being hoisted (the host must eventually send EOS).
        u32 fw = 0;
        BREADY_LOOP:
        while (fw == 0) {
            volatile unsigned int idx = flag_off + c;
            fw = ((volatile u32*)in_flags)[idx];
        }

        eos = ((fw & (u32)DE_IN_STATUS_MASK) == (u32)DE_FLAG_EOS);
        const u32 nbytes = fw >> DE_IN_BYTES_SHIFT;
        // Round up to whole beats; only the EOS chunk ends mid-beat and beat_mask masks it.
        const u32 nbeats =
            (nbytes + (u32)(DE_BEAT_BYTES - 1)) >> DE_BEAT_SHIFT;

        // Fixed base plus a zero-based count: the shape burst inference wants.
        BEAT_LOOP:
        for (u32 i = 0; i < nbeats; ++i) {
#pragma HLS PIPELINE II=1
#pragma HLS LOOP_TRIPCOUNT min=1 max=1024
            const u32 off = i << DE_BEAT_SHIFT;        // bytes before this beat
            const u32 left = (nbytes > off) ? (u32)(nbytes - off) : (u32)0;
            WBeat b;
            b.data = wire_in[beat_base + i];
            b.keep = (left >= (u32)DE_BEAT_BYTES) ? (ap_uint<7>)DE_BEAT_BYTES
                                                  : (ap_uint<7>)left;
            b.last = 0;
            beat_out.write(b);
        }

        beat_base += nbeats;
        ++c;
    }

    WBeat fin;
    fin.data = 0;
    fin.keep = 0;
    fin.last = 1;
    beat_out.write(fin);
}


// Zeroes bytes above `keep` and precomputes lane byte counts here, off WALK_LOOP's critical path (the mask keeps push_lane from ORing in stray bytes).
void beat_mask(
    hls::stream<WBeat>& beat_in,
    hls::stream<MBeat>& beat_out
) {
#pragma HLS INLINE off
    bool done = false;

MASK_LOOP:
    while (!done) {
#pragma HLS PIPELINE II=1
#pragma HLS LOOP_TRIPCOUNT min=1 max=16384
        const WBeat b = beat_in.read();
        MBeat m;
        m.data = 0;
    BEAT_MASK:
        for (int bb = 0; bb < DE_BEAT_BYTES; bb++) {
#pragma HLS UNROLL
            m.data.range(bb * 8 + 7, bb * 8) =
                ((ap_uint<7>)bb < b.keep) ? b.data.range(bb * 8 + 7, bb * 8)
                                          : (ap_uint<8>)0;
        }
        m.lkeep = 0;
    LANE_KEEP:
        for (int l = 0; l < DE_LANES_PER_BEAT; l++) {
#pragma HLS UNROLL
            const ap_uint<7> off  = (ap_uint<7>)(l * DE_LANE_BYTES);
            const ap_uint<7> left = (b.keep > off) ? (ap_uint<7>)(b.keep - off)
                                                   : (ap_uint<7>)0;
            m.lkeep.range(l * 5 + 4, l * 5) =
                (left >= (ap_uint<7>)DE_LANE_BYTES) ? (ap_uint<5>)DE_LANE_BYTES
                                                    : (ap_uint<5>)left;
        }
        m.keep = b.keep;
        m.last = b.last;
        if (b.last) done = true;
        beat_out.write(m);
    }
}


// The walk: feeds a 48-byte window one 16-byte lane at a time, switching to whole-beat moves (PH_BLK_HEAD/CUR/RUN) for long length-delimited payloads.
void pre_decoder(
    hls::stream<MBeat>& beat_in,
    const ap_uint<512>* rom_index,
    const ap_uint<512>* rom_entry,
    hls::stream<FieldEvent>& ev_out,
    hls::stream<BulkBeat>& bulk_out,
    u32 root_msg_id
) {
    LaneWindow win;
    win.init();

    // Current beat, previous beat and lane cursor; lane_j == DE_LANES_PER_BEAT means the next push reads a beat.
    MBeat cur;
    cur.data = 0; cur.keep = 0; cur.lkeep = 0; cur.last = 0;
    beat_t prev_data = 0;
    ap_uint<3> lane_j = (ap_uint<3>)DE_LANES_PER_BEAT;
    u32 beat_idx = 0xFFFFFFFFu;           // index of `cur`; wraps to 0 on the first read

    // Bulk walk, latched at PH_RENT.
    ap_uint<6> bulk_s = 0;                // payload offset in its first beat
    u32        bulk_len = 0;
    bool       bulk_prev = false;         // payload starts in prev_data, not cur
    u32        bulk_left = 0;             // beats still to read
    ap_uint<7> bulk_need = 0;             // payload bytes in the last beat, 1..64
    ap_uint<3> bulk_j = 0;                // lane cursor after the last beat
    u32        bulk_pos = 0;              // window position after the last beat
    ap_uint<5> bulk_res = 0;              // payload bytes left for PH_SKIP, 0..15
    u32        bulk_charge = 0;           // bytes charged up front (len - bulk_res)
    bool       bulk_copy = false;         // forward the beats (string) or drop them

    // Depth stack. DE_MAX_STACK_DEPTH matches serialize.h; the corpus reaches 14.
    u32 st_remaining[DE_MAX_STACK_DEPTH];
    u16 st_msg[DE_MAX_STACK_DEPTH];
    u32 st_base[DE_MAX_STACK_DEPTH];
    u16 st_field[DE_MAX_STACK_DEPTH];
    ap_uint<3> st_ftype[DE_MAX_STACK_DEPTH];
    ap_uint<4> st_vtype[DE_MAX_STACK_DEPTH];
    u32 st_dstoff[DE_MAX_STACK_DEPTH];
#pragma HLS ARRAY_PARTITION variable=st_remaining complete
#pragma HLS ARRAY_PARTITION variable=st_msg complete
#pragma HLS ARRAY_PARTITION variable=st_base complete
#pragma HLS ARRAY_PARTITION variable=st_field complete
#pragma HLS ARRAY_PARTITION variable=st_ftype complete
#pragma HLS ARRAY_PARTITION variable=st_vtype complete
#pragma HLS ARRAY_PARTITION variable=st_dstoff complete

    ap_uint<5> sp = 0;                    // stack pointer; 0 = root frame at [0]
    bool malformed = false;               // set when a charge would underflow
    // Streaming ingest passes no length, so the root budget is saturated and the end marker delimits the root (nested truncation is still caught).
    st_remaining[0] = (u32)DE_ROOT_BUDGET;
    st_msg[0]    = (u16)root_msg_id;
    st_base[0]   = 0;
    st_field[0]  = 0;
    st_ftype[0]  = 0;
    st_vtype[0]  = 0;
    st_dstoff[0] = 0;

    ap_uint<4> phase = PH_KEY;
    bool done = false;

    // Field context, carried from the key across the ROM lookup into the value.
    u16        cur_field = 0;
    ap_uint<3> cur_wtype = 0;
    ap_uint<3> cur_ftype = 0;
    ap_uint<4> cur_vtype = 0;
    ap_uint<3> cur_kind  = 0;
    u16        cur_child = 0;
    u32        cur_dstoff = 0;
    bool       cur_known = false;
    u32        rom_li = 0;                // rom_index linear index
    ap_uint<16> rom_ridx = DE_ROM_ABSENT;
    u64        val_raw = 0;               // value decoded in PH_RIDX, emitted in PH_RENT

    u32 pay_left = 0;                     // PH_STR / PH_SKIP bytes still to move
    // Bytes left in the packed run, decremented by `take` to keep the window-position add off WALK_LOOP's tail.
    u32 pk_room  = 0;
    u32 pk_dst   = 0;
    u32 pk_n     = 0;                     // elements emitted in this chunk
    bool pk_first = true;
    // Set when a packed element cannot decode within the run, so the packed path drains instead of reopening forever.
    bool pk_bad  = false;

WALK_LOOP:
    while (!done) {
#pragma HLS PIPELINE II=1 style=stp
#pragma HLS LOOP_TRIPCOUNT min=1 max=131072

        // ---- shared front end: computed every cycle, one instance each ----
        const ap_uint<6> avail = win.avail();
        const ap_uint<5> vlen = varint_len(win);
        const u64  vraw = decode_varint(win, vlen);
        const u64  f8   = decode_fixed(win, 8);
        const u64  f4   = decode_fixed(win, 4);

        // Everything this cycle may do, all predicated; PH_BLK_HEAD's window retire is seeded here from registers as the default.
        const bool head_now = (phase == (ap_uint<4>)PH_BLK_HEAD);
        // The payload's charge to every open level, from registered budgets (see BULK_CHARGE).
        u32 st_bulk[DE_MAX_STACK_DEPTH];
    BULK_CHARGE_PRE:
        for (int d = 0; d < DE_MAX_STACK_DEPTH; d++) {
#pragma HLS UNROLL
            st_bulk[d] = st_remaining[d] - bulk_charge;
        }
        ap_uint<6> take = head_now ? win.avail() : (ap_uint<6>)0;   // bytes to retire
        bool pk_open = false;             // a packed run opened this iteration
        u32  pk_open_len = 0;
        u32 charge = 0;                   // bytes to charge to the open levels
        const ap_uint<5> charge_sp = sp;  // levels open *before* any push
        bool out_valid = false;

        FieldEvent out;
        out.kind = 0; out.ftype = 0; out.vtype = 0; out.field_num = 0;
        out.len = 0; out.dst_offset = 0; out.wire_offset = 0; out.value = 0;
        out.chunk = 0; out.is_eos = 0; out.needs_conv = 0; out.bulk = 0;

        bool bulk_valid = false;
        BulkBeat bo;
        bo.data = 0; bo.s = 0; bo.len = 0;
        bo.first = 0; bo.last = 0; bo.abort = 0; bo.eos = 0;
        bool blk_exit = false;            // last bulk beat: reposition the window
        bool blk_mark_last = false;       // bulk read hit the end marker

        const bool has_room =
            (avail <= (ap_uint<6>)(DE_WINDOW_BYTES - DE_LANE_BYTES)) &&
            !win.saw_last();
        const bool starved =
            (avail <= (ap_uint<6>)DE_LANE_BYTES) && !win.saw_last();

        const bool is_drain = (phase == (ap_uint<4>)PH_DRAIN);
        const bool is_bulk  = (phase == (ap_uint<4>)PH_BLK_HEAD) ||
                              (phase == (ap_uint<4>)PH_BLK_CUR)  ||
                              (phase == (ap_uint<4>)PH_BLK_RUN);

        // The single read site, decided from registers only; lane push, drain and bulk reads are mutually exclusive by phase.
        const bool do_push  = has_room && !is_drain && !is_bulk;
        const bool rd_push  = do_push && (lane_j >= (ap_uint<3>)DE_LANES_PER_BEAT);
        const bool rd_drain = is_drain && !win.saw_last();
        // No read once the end marker is in; PH_BLK_RUN sees its `last` and closes the string.
        const bool rd_bulk  = (phase == (ap_uint<4>)PH_BLK_RUN) && !win.saw_last();
        const bool rd       = rd_push || rd_drain || rd_bulk;
        const bool is_head = (phase == (ap_uint<4>)PH_BLK_HEAD);
        const bool is_cur  = (phase == (ap_uint<4>)PH_BLK_CUR);
        const bool is_run  = (phase == (ap_uint<4>)PH_BLK_RUN);
        const bool eos_now = (phase == (ap_uint<4>)PH_EOS) && !starved;
        // Bulk state as of the top of the iteration, so PH_RENT's same-iteration latch does not chain into the bulk logic.
        const ap_uint<6> blk_s      = bulk_s;
        const u32        blk_len    = bulk_len;
        const bool       blk_prev   = bulk_prev;
        const ap_uint<7> blk_need   = bulk_need;
        const ap_uint<5> blk_res    = bulk_res;
        const bool       blk_copy   = bulk_copy;
        const u32        blk_left   = bulk_left;
        const bool       run_last   = is_run && (blk_left == 1);

        if (is_drain) {
            if (win.saw_last()) phase = PH_EOS;
        } else if (!is_bulk && !starved) {
            switch ((int)phase) {

            case PH_KEY: {
                if (st_remaining[sp] == 0) {
                    phase = (sp == 0) ? (ap_uint<4>)PH_DRAIN : (ap_uint<4>)PH_POP;
                } else if (vlen == 0) {
                    phase = PH_DRAIN;                  // truncated: stop cleanly
                } else {
                    cur_field = (u16)(vraw >> 3);
                    cur_wtype = (ap_uint<3>)(vraw & 0x7);
                    take   = vlen;
                    charge = vlen;
                    cur_known = (cur_field < DE_ROM_FIELDS);
                    rom_li = st_msg[sp] * DE_ROM_FIELDS + cur_field;
                    phase  = PH_RIDX;
                }
            } break;

            case PH_RIDX: {
                rom_ridx = DE_ROM_ABSENT;
                if (cur_known) {
                    ap_uint<512> ibeat = rom_index[rom_li >> 5];
                    ap_uint<5> isel = (ap_uint<5>)(rom_li & 31);
                ROM_IDX_SEL:
                    for (int k = 0; k < 32; k++) {
#pragma HLS UNROLL
                        if (k == isel)
                            rom_ridx = (ap_uint<16>)ibeat.range(k * 16 + 15, k * 16);
                    }
                    cur_known = (rom_ridx != (ap_uint<16>)DE_ROM_ABSENT);
                }

                if (cur_wtype == 0 || cur_wtype == 2) {        // VARINT or LEN
                    if (vlen == 0) {
                        phase = PH_DRAIN;                      // truncated
                    } else {
                        val_raw = vraw;
                        take = vlen; charge = vlen;
                        phase = PH_RENT;
                    }
                } else if (cur_wtype == 1 || cur_wtype == 5) { // I64 / I32
                    const ap_uint<6> nb = (cur_wtype == 1) ? (ap_uint<6>)8
                                                           : (ap_uint<6>)4;
                    val_raw = (cur_wtype == 1) ? f8 : f4;
                    take = nb; charge = nb;
                    phase = PH_RENT;
                } else {
                    phase = PH_DRAIN;                          // wire types 3,4,6,7
                }
            } break;

            case PH_RENT: {
                cur_ftype = 0; cur_vtype = 0; cur_kind = 0;
                cur_child = 0; cur_dstoff = 0;
                if (cur_known) {
                    ap_uint<512> ebeat = rom_entry[rom_ridx >> 3];
                    ap_uint<3> esel = (ap_uint<3>)(rom_ridx & 7);
                    ap_uint<64> ent = 0;
                ROM_ENT_SEL:
                    for (int k = 0; k < 8; k++) {
#pragma HLS UNROLL
                        if (k == esel)
                            ent = (ap_uint<64>)ebeat.range(k * 64 + 63, k * 64);
                    }
                    cur_ftype  = (ap_uint<3>)ent.range(DE_ROM_SHIFT_FTYPE  + DE_ROM_BITS_FTYPE  - 1, DE_ROM_SHIFT_FTYPE);
                    cur_vtype  = (ap_uint<4>)ent.range(DE_ROM_SHIFT_VTYPE  + DE_ROM_BITS_VTYPE  - 1, DE_ROM_SHIFT_VTYPE);
                    cur_kind   = (ap_uint<3>)ent.range(DE_ROM_SHIFT_KIND   + DE_ROM_BITS_KIND   - 1, DE_ROM_SHIFT_KIND);
                    cur_child  = (u16)ent.range(DE_ROM_SHIFT_CHILD  + DE_ROM_BITS_CHILD  - 1, DE_ROM_SHIFT_CHILD);
                    cur_dstoff = (u32)ent.range(DE_ROM_SHIFT_DSTOFF + DE_ROM_BITS_DSTOFF - 1, DE_ROM_SHIFT_DSTOFF);
                }

                if (cur_wtype != 2) {                          // scalar
                    if (cur_known) {
                        out.kind = EV_SCALAR;
                        out.ftype = cur_ftype; out.vtype = cur_vtype;
                        out.field_num = cur_field;
                        out.dst_offset = st_base[sp] + cur_dstoff;
                        out.value = val_raw;
                        out.needs_conv = (cur_wtype == 0);
                        out_valid = true;
                    }

                    if (st_remaining[sp] == 0) {
                        phase = (sp == 0) ? (ap_uint<4>)PH_DRAIN
                                          : (ap_uint<4>)PH_POP;
                    } else if (vlen == 0) {
                        phase = PH_DRAIN;
                    } else {
                        cur_field = (u16)(vraw >> 3);
                        cur_wtype = (ap_uint<3>)(vraw & 0x7);
                        take   = vlen;
                        charge = vlen;
                        cur_known = (cur_field < DE_ROM_FIELDS);
                        rom_li = st_msg[sp] * DE_ROM_FIELDS + cur_field;
                        phase  = PH_RIDX;
                    }
                } else {                                       // LEN
                    {
                        const u32 plen = (u32)val_raw;
                        const bool is_sub = cur_known &&
                            (cur_kind == DE_KIND_SUBMSG || cur_kind == DE_KIND_REP_SUBMSG);
                        const bool is_str = cur_known &&
                            (cur_kind == DE_KIND_STRING || cur_kind == DE_KIND_REP_STRING);
                        const bool is_pk  = cur_known && (cur_kind == DE_KIND_PACKED);

                        // Latch the payload's bulk geometry (win.pos() is its first byte); only the bulk phases use it.
                        const u32 spos = win.pos();
                        const u32 send = spos + plen;
                        const ap_uint<6> e = (ap_uint<6>)(send & 63);
                        bulk_s      = (ap_uint<6>)(spos & 63);
                        bulk_len    = plen;
                        // Measured against the beat current after this iteration's lane push, since PH_RENT can share a cycle with a read.
                        const u32 bi = rd ? (u32)(beat_idx + 1) : beat_idx;
                        bulk_prev   = (((spos >> DE_BEAT_SHIFT) & 1) != (bi & 1));
                        bulk_left   = ((send - 1) >> DE_BEAT_SHIFT) - bi;
                        bulk_need   = (e == 0) ? (ap_uint<7>)DE_BEAT_BYTES : (ap_uint<7>)e;
                        bulk_j      = (e == 0) ? (ap_uint<3>)DE_LANES_PER_BEAT
                                               : (ap_uint<3>)(e >> 4);
                        bulk_res    = (ap_uint<5>)(e & 15);
                        bulk_pos    = send & ~(u32)15;
                        bulk_charge = plen - (u32)(e & 15);
                        // Bulk requires the whole payload to fit every open frame now; otherwise it takes the chunked path.
                        bool bulk_fit = true;
                    BULK_FIT:
                        for (int d = 0; d < DE_MAX_STACK_DEPTH; d++) {
#pragma HLS UNROLL
                            if (d <= sp && st_remaining[d] < plen) bulk_fit = false;
                        }
                        // Not after the end marker: the payload cannot be whole then.
                        const bool bulk_ok = (DE_STRING_BULK != 0) &&
                            (plen >= (u32)DE_BULK_MIN_BYTES) &&
                            (plen < ((u32)1 << 30)) &&
                            !win.saw_last() && bulk_fit;

                        if (is_sub) {
                            out.kind = EV_START;
                            out.ftype = cur_ftype; out.vtype = cur_vtype;
                            out.field_num = cur_field;
                            out.dst_offset = st_base[sp] + cur_dstoff;
                            out_valid = true;
                            if (sp < DE_MAX_STACK_DEPTH - 1) {
                                const u32 nbase = st_base[sp] + cur_dstoff;
                                sp++;
                                st_remaining[sp] = plen;
                                st_msg[sp]       = cur_child;
                                st_base[sp]      = nbase;
                                st_field[sp]     = cur_field;
                                st_ftype[sp]     = cur_ftype;
                                st_vtype[sp]     = cur_vtype;
                                st_dstoff[sp]    = nbase;
                            }
                            phase = PH_KEY;
                        } else if (is_str) {
                            out.kind = EV_STRING;
                            out.ftype = cur_ftype; out.vtype = cur_vtype;
                            out.field_num = cur_field;
                            out.len = plen;
                            out.dst_offset = st_base[sp] + cur_dstoff;
                            out.wire_offset = win.pos();
                            out_valid = true;
                            pay_left = plen;
#if DE_STRING_COPY
                            if (bulk_ok) {
                                out.bulk  = 1;
                                bulk_copy = true;
                                phase = PH_BLK_HEAD;
                            } else {
                                phase = (plen > 0) ? (ap_uint<4>)PH_STR
                                                   : (ap_uint<4>)PH_KEY;
                            }
#else
                            if (bulk_ok) {
                                bulk_copy = false;     // zero-copy: skip, a beat at a time
                                phase = PH_BLK_HEAD;
                            } else {
                                phase = (plen > 0) ? (ap_uint<4>)PH_SKIP
                                                   : (ap_uint<4>)PH_KEY;
                            }
#endif
                        } else if (is_pk) {
                            pk_open     = true;    // reload pk_room at the bottom
                            pk_open_len = plen;
                            pk_dst   = st_base[sp] + cur_dstoff;
                            pk_first = true;
                            pk_n     = 0;
                            pk_bad   = false;
                            phase    = PH_PKH;
                        } else {
                            pay_left = plen;               // unknown: skip it
                            if (bulk_ok) {
                                bulk_copy = false;
                                phase = PH_BLK_HEAD;
                            } else {
                                phase = (plen > 0) ? (ap_uint<4>)PH_SKIP
                                                   : (ap_uint<4>)PH_KEY;
                            }
                        }
                    }
                }
            } break;

            case PH_STR: {
                const ap_uint<6> t = (pay_left < (u32)DE_SLOT_BYTES)
                                         ? (ap_uint<6>)pay_left
                                         : (ap_uint<6>)DE_SLOT_BYTES;
                if (t > avail) {
                    phase = PH_DRAIN;              // truncated payload
                } else {
                    ap_uint<128> c = 0;
                STR_CHUNK:
                    for (int b = 0; b < DE_SLOT_BYTES; b++) {
#pragma HLS UNROLL
                        c.range(b * 8 + 7, b * 8) =
                            ((ap_uint<6>)b < t) ? win.at((ap_uint<6>)b) : (byte)0;
                    }
                    out.kind = EV_STR_DATA;
                    out.chunk = c;
                    out_valid = true;
                    take = t; charge = t;
                    pay_left -= t;
                    if (pay_left == 0) phase = PH_KEY;
                }
            } break;

            case PH_SKIP: {
                const ap_uint<6> t = (pay_left < (u32)DE_LANE_BYTES)
                                         ? (ap_uint<6>)pay_left
                                         : (ap_uint<6>)DE_LANE_BYTES;
                if (t > avail) {
                    phase = PH_DRAIN;
                } else {
                    take = t; charge = t;
                    pay_left -= t;
                    if (pay_left == 0) phase = PH_KEY;
                }
            } break;

            case PH_PKH: {
                out.kind = EV_PK_START;
                out.ftype = cur_ftype; out.vtype = cur_vtype;
                out.field_num = cur_field;
                out.dst_offset = pk_dst;
                out.value = pk_first ? 0 : 1;      // continuation marker

                if (cur_ftype == 1 || cur_ftype == 5) {
                    const u32 span = pk_room;
                    const u32 have = (cur_ftype == 1) ? (u32)(span >> 3)
                                                      : (u32)(span >> 2);
                    out.len = (have > (u32)DE_PK_CHUNK_ELEMS)
                                  ? (u32)DE_PK_CHUNK_ELEMS : have;
                    out.wire_offset = 1;           // count is authoritative
                } else {
                    out.len = 0;                   // varint: the packer counts
                    out.wire_offset = 0;
                }
                out_valid = true;
                phase = PH_PKF;
            } break;

            case PH_PKF: {
                if (pk_n >= (u32)DE_PK_CHUNK_ELEMS || pk_room == 0) {
                    phase = PH_PKD;
                } else {
                    bool ok = false;
                    u64 ev = 0;
                    ap_uint<6> adv = 0;
                    if (cur_ftype == 0) {
                        // Consume at most one lane so a single refill restores it.
                        if (vlen != 0 && vlen <= (ap_uint<5>)DE_LANE_BYTES &&
                            vlen <= pk_room) {
                            ev = vraw; adv = vlen; ok = true;
                        }
                    } else {
                        const ap_uint<6> nb = (cur_ftype == 1) ? (ap_uint<6>)8
                                                               : (ap_uint<6>)4;
                        if (nb <= avail && nb <= pk_room) {
                            ev = (cur_ftype == 1) ? f8 : f4;
                            adv = nb; ok = true;
                        }
                    }
                    if (ok) {
                        out.kind = EV_PK_DATA;
                        out.ftype = cur_ftype; out.vtype = cur_vtype;
                        out.field_num = cur_field;
                        out.value = ev;
                        out.needs_conv = (cur_ftype == 0);   // varint element
                        out_valid = true;
                        pk_n++;
                        take = adv; charge = adv;
                    } else {
                        pk_bad = true;
                        phase  = PH_PKD;
                    }
                }
            } break;

            case PH_PKD: {
                out.kind = EV_PK_END;
                out.ftype = cur_ftype; out.vtype = cur_vtype;
                out.field_num = cur_field;
                out.len = pk_n;                    // the count, for the packer
                out.dst_offset = pk_dst;
                out_valid = true;
                pk_first = false;
                if (pk_bad)                  phase = PH_DRAIN;
                else if (pk_room != 0)       { pk_n = 0; phase = PH_PKH; }
                else                         phase = PH_KEY;
            } break;

            case PH_POP: {
                // Pop a finished frame, emitting the end event the opener implies.
                out.kind = EV_END;
                out.ftype = st_ftype[sp]; out.vtype = st_vtype[sp];
                out.field_num = st_field[sp];
                out.dst_offset = st_dstoff[sp];
                out_valid = true;
                sp--;
                phase = PH_KEY;
            } break;

            case PH_EOS: {
                out.kind = EV_EOS;
                out.is_eos = 1;
                out_valid = true;
                done = true;
            } break;

            default: break;
            }
        }

        // The read and bulk phases, as straight-line selects outside the switch so the FIFO read is not chained behind the varint decode (8.2 ns -> 6.7 ns).
        MBeat nb = cur;                   // the beat in play this iteration
        if (rd) nb = beat_in.read();

        const ap_uint<7> need = run_last ? blk_need : (ap_uint<7>)DE_BEAT_BYTES;
        // Wire ended inside the payload: close the bulk string short and stop, as PH_STR does.
        const bool run_trunc = is_run && (nb.last || nb.keep < need);
        const bool run_exit  = run_last && !run_trunc;

        // PH_BLK_HEAD's flush and charge were seeded at the top; the flushed bytes are copied from prev_data/cur.
        if (is_bulk) {
            bo.data  = is_head ? (blk_prev ? prev_data : cur.data)
                     : is_cur  ? cur.data
                               : nb.data;
            bo.first = is_head ? (ap_uint<1>)1 : (ap_uint<1>)0;
            bo.s     = blk_s;
            bo.len   = blk_len;
            bo.abort = run_trunc ? (ap_uint<1>)1 : (ap_uint<1>)0;
            bo.last  = run_exit  ? (ap_uint<1>)1 : (ap_uint<1>)0;
            bulk_valid = blk_copy;
            phase = is_head   ? (blk_prev ? (ap_uint<4>)PH_BLK_CUR : (ap_uint<4>)PH_BLK_RUN)
                  : is_cur    ? (ap_uint<4>)PH_BLK_RUN
                  : run_trunc ? (ap_uint<4>)PH_DRAIN
                  : run_exit  ? ((blk_res != 0) ? (ap_uint<4>)PH_SKIP : (ap_uint<4>)PH_KEY)
                              : (ap_uint<4>)PH_BLK_RUN;
        }
        if (is_run)   bulk_left = blk_left - 1;
        if (run_exit) pay_left = (u32)blk_res;
        blk_exit      = run_exit;
        blk_mark_last = is_run && (nb.last != 0);
        if (eos_now) {
            bo.eos = 1;                   // terminates bulk_align
            bulk_valid = true;
        }

        // ---- the single sites, in order ----
        if (rd) {
            prev_data = cur.data;
            cur = nb;
            beat_idx++;
        }
        if (do_push) {
            // A fresh beat is sliced from lane 0 in the same cycle it is read.
            const ap_uint<3> jj = rd_push ? (ap_uint<3>)0 : lane_j;
            Lane l;
            if (nb.last) {
                l.data = 0; l.keep = 0; l.last = 1;    // the end marker
            } else {
                switch ((int)jj) {
                    case 0:  l.data = nb.data.range(127,   0);
                             l.keep = nb.lkeep.range( 4,  0); break;
                    case 1:  l.data = nb.data.range(255, 128);
                             l.keep = nb.lkeep.range( 9,  5); break;
                    case 2:  l.data = nb.data.range(383, 256);
                             l.keep = nb.lkeep.range(14, 10); break;
                    default: l.data = nb.data.range(511, 384);
                             l.keep = nb.lkeep.range(19, 15); break;
                }
                l.last = 0;
            }
            win.push_lane(l);
            lane_j = jj + 1;
        }
        // A drain that swallows the end marker records it, or PH_EOS would read a finished stream and hang.
        if (rd_drain && nb.last) {
            phase = PH_EOS;
            win.mark_last();
        }
        if (take != 0) win.consume(take);
        if (blk_exit) {
            win.set_pos(bulk_pos);
            lane_j = bulk_j;
        }
        if (blk_mark_last) win.mark_last();
        // take is 0 when a run opens, so plen loads exactly; saturate at zero so a malformed run cannot wrap.
        {
            const u32 room_base = pk_open ? pk_open_len : pk_room;
            pk_room = (room_base > (u32)take) ? (u32)(room_base - (u32)take) : (u32)0;
        }
        // Bulk payload charge kept out of charge_levels (keeps its compare narrow on the clock path); it reads only registers and cannot underflow.
        if (head_now) {
        BULK_CHARGE:
            for (int d = 0; d < DE_MAX_STACK_DEPTH; d++) {
#pragma HLS UNROLL
                if (d <= charge_sp) st_remaining[d] = st_bulk[d];
            }
        }
        charge_levels(st_remaining, charge_sp, charge, malformed);
        // Apply `malformed` here so `phase` is a clean register next iteration, taking the lane-fetch decision off the decode chain.
        if (malformed && phase != (ap_uint<4>)PH_DRAIN && phase != (ap_uint<4>)PH_EOS)
            phase = PH_DRAIN;
        if (out_valid) ev_out.write(out);
        if (bulk_valid) bulk_out.write(bo);
    }
}


// Raw beats -> slot-aligned words via one funnel shift by the fixed offset s; the last word is zeroed past the payload.
void bulk_align(
    hls::stream<BulkBeat>& in,
    hls::stream<BulkWord>& out
) {
#pragma HLS INLINE off
    beat_t     prev  = 0;
    ap_uint<6> s     = 0;
    u32        left  = 0;         // payload bytes not yet emitted
    bool       flush = false;     // emit the tail held in `prev`, no read
    bool       done  = false;

ALIGN_LOOP:
    while (!done) {
        // Flushable pipeline: a stalling one holds its last item until another arrives, which on the bulk path never comes (hung in RTL cosim).
#pragma HLS PIPELINE II=1 style=flp
#pragma HLS LOOP_TRIPCOUNT min=1 max=16384
        // Straight-line read then selects, so the FIFO read is not chained behind the shifter.
        BulkBeat r;
        r.data = 0; r.s = 0; r.len = 0;
        r.first = 0; r.last = 0; r.abort = 0; r.eos = 0;
        const bool rd = !flush;
        if (rd) r = in.read();

        const bool is_first = rd && r.first && !r.eos && !r.abort;
        const bool cut      = rd && r.abort && !r.eos;   // close the string short
        const bool emit     = flush || (rd && !r.eos && !r.abort && !r.first);
        const beat_t hi     = r.data;                    // zero on a flush
        if (rd && r.eos) done = true;

        const ap_uint<2 * DE_BEAT_BITS> cat = (hi, prev);
        const beat_t w = (beat_t)(cat >> ((ap_uint<10>)s * 8));
        const ap_uint<7> n = (left < (u32)DE_BEAT_BYTES)
                                 ? (ap_uint<7>)left : (ap_uint<7>)DE_BEAT_BYTES;
        BulkWord o;
        o.data = 0;
    WORD_MASK:
        for (int bb = 0; bb < DE_BEAT_BYTES; bb++) {
#pragma HLS UNROLL
            o.data.range(bb * 8 + 7, bb * 8) =
                (emit && ((ap_uint<7>)bb < n)) ? w.range(bb * 8 + 7, bb * 8)
                                               : (ap_uint<8>)0;
        }
        // An abort sends n = 0, last = 1: nothing more, release beat_pack.
        o.n    = emit ? (ap_uint<3>)((n + (ap_uint<7>)(DE_SLOT_BYTES - 1)) >> 4)
                      : (ap_uint<3>)0;
        o.last = (cut || left <= (u32)DE_BEAT_BYTES) ? (ap_uint<1>)1 : (ap_uint<1>)0;

        // After the last beat at most one word is still owed.
        const bool more = (left > (u32)DE_BEAT_BYTES);
        flush = emit && more && (flush || (r.last != 0));
        if (is_first)   { s = r.s; left = r.len; prev = r.data; }
        else if (cut)   { left = 0; }
        else if (emit)  { left -= (u32)n; prev = hi; }

        if (emit || cut) out.write(o);
    }
}


void post_decoder(
    hls::stream<FieldEvent>& ev_in,
    hls::stream<FieldEvent>& ev_out
) {
#pragma HLS INLINE off
    bool done = false;
POST_LOOP:
    while (!done) {
        // Flushable pipeline: a stalling one holds its last item until another arrives, which on the bulk path never comes (hung in RTL cosim).
#pragma HLS PIPELINE II=1 style=flp
#pragma HLS LOOP_TRIPCOUNT min=1 max=65536
        FieldEvent e = ev_in.read();
        if (e.needs_conv) e.value = to_app_value(e.value, e.vtype);
        if (e.is_eos) done = true;
        ev_out.write(e);
    }
}


void pdir_packer(
    hls::stream<FieldEvent>& ev_in,
    hls::stream<BuiltSlot>& slot_out
) {
    ap_uint<128> pk_acc = 0;
    ap_uint<6> pk_bytes = 0;

    BuiltSlot pending;
    bool pending_valid = false;

    bool finished = false;

PACK_LOOP:
    while (!finished) {
        // Flushable pipeline: a stalling one holds its last item until another arrives, which on the bulk path never comes (hung in RTL cosim).
#pragma HLS PIPELINE II=1 style=flp
#pragma HLS LOOP_TRIPCOUNT min=1 max=65536

        BuiltSlot ob;
        ob.data = 0; ob.tag = T_DATA; ob.count = 0; ob.known = 0;
        bool out_valid = false;

        if (pending_valid) {
            ob = pending;
            out_valid = true;
            pending_valid = false;
            if (ob.tag == (ap_uint<3>)T_EOS) finished = true;
        } else {
            FieldEvent e = ev_in.read();

            if (e.is_eos) {
                BuiltSlot eos;
                eos.data = 0; eos.tag = T_EOS; eos.count = 0; eos.known = 0;
                if (pk_bytes > 0) {            // flush a partial packed slot
                    ob.data = pk_acc; ob.tag = T_PK_PAY;
                    out_valid = true;
                    pk_acc = 0; pk_bytes = 0;
                    pending = eos;
                    pending_valid = true;      // finish once that is emitted
                } else {
                    ob = eos;
                    out_valid = true;
                    finished = true;
                }
            } else if (e.kind == (ap_uint<4>)EV_STR_DATA) {
                // Copied string payload: no header, located by the preceding string slot's length.
                ob.data = e.chunk; ob.tag = T_DATA;
                out_valid = true;
            } else if (e.kind == (ap_uint<4>)EV_PK_DATA) {
                ap_uint<6> w = DE_PK_W8;
#if DE_PACKED_WIDTH_AWARE
                w = (ap_uint<6>)de_packed_width(e.ftype, e.vtype);
#endif
                u64 masked = (w >= (ap_uint<6>)DE_PK_W8) ? e.value
                           : (w >= (ap_uint<6>)DE_PK_W4)
                                 ? (u64)(e.value & (u64)0xFFFFFFFFull)
                                 : (u64)(e.value & (u64)0xFFull);
                pk_acc |= ((ap_uint<128>)masked << (pk_bytes * 8));
                pk_bytes += w;
                if (pk_bytes >= DE_SLOT_BYTES) {
                    ob.data = pk_acc; ob.tag = T_PK_PAY;
                    out_valid = true;
                    pk_acc = 0;
                    pk_bytes = 0;
                }
            } else {
                ap_uint<32> header = 1;                 // present
                header |= ((ap_uint<32>)e.ftype)     << DE_SHIFT_FTYPE;
                header |= ((ap_uint<32>)e.vtype)     << DE_SHIFT_VARINT_TYPE;
                header |= ((ap_uint<32>)e.field_num) << DE_SHIFT_FIELD_NUM;

                ap_uint<32> len_word = 0, d0 = 0, d1 = 0;
                switch ((int)e.kind) {
                    case EV_SCALAR:
                        len_word = DE_EMIT_DST_OFFSET ? e.dst_offset : (ap_uint<32>)0;
                        d0 = (ap_uint<32>)(e.value & 0xFFFFFFFF);
                        d1 = (ap_uint<32>)(e.value >> 32);
                        break;
                    case EV_STRING:
                        len_word = e.len;
#if DE_STRING_COPY
                        d0 = DE_EMIT_DST_OFFSET ? e.dst_offset : (ap_uint<32>)0;
                        d1 = 0;
#else
                        d0 = e.wire_offset;
                        d1 = DE_EMIT_DST_OFFSET ? e.dst_offset : (ap_uint<32>)0;
#endif
                        break;
                    case EV_START:
                        header |= (ap_uint<32>)1 << DE_BIT_IS_START;
                        len_word = DE_EMIT_DST_OFFSET ? e.dst_offset : (ap_uint<32>)0;
                        break;
                    case EV_END:
                        header |= (ap_uint<32>)1 << DE_BIT_IS_END;
                        len_word = DE_EMIT_DST_OFFSET ? e.dst_offset : (ap_uint<32>)0;
                        break;
                    case EV_PK_START:
                        header |= (ap_uint<32>)1 << DE_BIT_IS_START;
                        header |= (ap_uint<32>)1 << DE_BIT_IS_PACKED;
                        if (e.value) header |= (ap_uint<32>)1 << DE_BIT_PK_MORE;
                        len_word = e.len;
                        d0 = DE_EMIT_DST_OFFSET ? e.dst_offset : (ap_uint<32>)0;
                        break;
                    case EV_PK_END:
                        header |= (ap_uint<32>)1 << DE_BIT_IS_END;
                        header |= (ap_uint<32>)1 << DE_BIT_IS_PACKED;
                        len_word = 0;
                        break;
                    default:
                        break;
                }

                slot_t hdr_slot = 0;
                hdr_slot.range(31, 0)   = header;
                hdr_slot.range(63, 32)  = len_word;
                hdr_slot.range(95, 64)  = d0;
                hdr_slot.range(127, 96) = d1;

                BuiltSlot hs;
                hs.data  = hdr_slot;
                hs.count = e.len;
                hs.known = 0;
                if (e.kind == (ap_uint<4>)EV_PK_START) {
                    hs.tag   = T_PK_START;
                    hs.known = (ap_uint<1>)(e.wire_offset ? 1 : 0);
                } else if (e.kind == (ap_uint<4>)EV_PK_END) {
                    hs.tag = T_PK_END;
                } else if (e.kind == (ap_uint<4>)EV_STRING && e.bulk) {
                    hs.tag = T_BULK;
                } else {
                    hs.tag = T_DATA;
                }

                if (pk_bytes > 0) {
                    ob.data = pk_acc; ob.tag = T_PK_PAY;
                    out_valid = true;
                    pk_acc = 0;
                    pk_bytes = 0;
                    pending = hs;
                    pending_valid = true;
                } else {
                    ob = hs;
                    out_valid = true;
                }
            }
        }

        if (out_valid) slot_out.write(ob);
    }
}


void pk_splicer(
    hls::stream<BuiltSlot>& in,
    hls::stream<OutSlot>& slot_out
) {
#pragma HLS INLINE off
    // Worst case is DE_PK_CHUNK_ELEMS 8-byte elements, two to a slot.
    slot_t pk_hold[DE_PK_CHUNK_ELEMS / 2];
#pragma HLS BIND_STORAGE variable=pk_hold type=ram_2p impl=bram
    slot_t hold_hdr = 0;
    slot_t hold_end = 0;
    u32 hold_n = 0;                   // slots parked
    u32 hold_k = 0;                   // drain cursor
    // pk_hold[hold_k] prefetched last iteration, taking a 1.2 ns BRAM read off SPLICE_LOOP's critical path.
    slot_t hold_pref = 0;
    ap_uint<2> drain = 0;             // 0 accept, 1 header, 2 payload, 3 end
    bool pk_stream = false;
    bool primed = false;
    bool finished = false;

SPLICE_LOOP:
    while (!finished) {
        // Flushable pipeline: a stalling one holds its last item until another arrives, which on the bulk path never comes (hung in RTL cosim).
#pragma HLS PIPELINE II=1 style=flp
#pragma HLS LOOP_TRIPCOUNT min=1 max=65536

        slot_t out_val = 0;
        ap_uint<1> out_end = 0;
        ap_uint<1> out_bulk = 0;
        bool out_valid = false;

        if (!primed) {
            out_val = 0;                   // the slot-0 placeholder
            out_valid = true;
            primed = true;
        } else if (drain != 0) {
            if (drain == 1) {
                out_val = hold_hdr; out_valid = true;
                hold_k = 0;
                drain = (hold_n > 0) ? (ap_uint<2>)2 : (ap_uint<2>)3;
            } else if (drain == 2) {
                out_val = hold_pref; out_valid = true;
                hold_k++;
                if (hold_k == hold_n) drain = 3;
            } else {
                out_val = hold_end; out_valid = true;
                drain = 0;
            }
        } else {
            BuiltSlot b = in.read();
            switch ((int)b.tag) {
                case T_PK_START:
                    if (b.known) {             // count came with the header
                        pk_stream = true;
                        out_val = b.data; out_valid = true;
                    } else {
                        pk_stream = false;
                        hold_hdr = b.data;     // count still unknown
                        hold_n = 0;
                    }
                    break;
                case T_PK_PAY:
                    if (pk_stream) { out_val = b.data; out_valid = true; }
                    else           { pk_hold[hold_n] = b.data; hold_n++; }
                    break;
                case T_PK_END:
                    if (pk_stream) {
                        out_val = b.data; out_valid = true;
                        pk_stream = false;
                    } else {
                        hold_hdr.range(63, 32) = b.count;   // the count, at last
                        hold_end = b.data;
                        drain = 1;
                    }
                    break;
                case T_BULK:                   // header now, payload at beat_pack
                    out_val = b.data; out_valid = true;
                    out_bulk = 1;
                    break;
                case T_EOS:
                    // The first end slot; beat_pack pads to a whole burst since only it knows the slot count.
                    out_val = 0; out_end = 1; out_valid = true;
                    finished = true;
                    break;
                default:                       // T_DATA
                    out_val = b.data; out_valid = true;
                    break;
            }
        }

        if (out_valid) {
            OutSlot o;
            o.data = out_val;
            o.is_end = out_end;
            o.bulk = out_bulk;
            o.fin = out_end;
            slot_out.write(o);
        }

        // Unconditional prefetch at a register address, masked to the power-of-two array size.
        hold_pref = pk_hold[hold_k & (u32)(DE_PK_CHUNK_ELEMS / 2 - 1)];
    }
}


// Slot -> beat packing and the bulk merge point at II=1: bulk words are placed with a 4:1 slot shift, and the stream is padded to whole 64-beat bursts; real slots = sum(nvalid) - 1.
void beat_pack(
    hls::stream<OutSlot>&  slot_in,
    hls::stream<BulkWord>& bulk_in,
    hls::stream<OBeat>&    beat_out
) {
#pragma HLS INLINE off
    beat_t acc = 0;
    ap_uint<3> j = 0;                 // slots in `acc`, 0..3
    ap_uint<3> nv = 0;                // ... of which are not end slots
    // Position within the burst, so the exit test is a register compare.
    ap_uint<16> burst_pos = 0;
    bool bulk = false;                // reading the bulk stream
    bool padding = false;             // past `fin`: generate end slots
    bool seen_end = false;
    bool done = false;

PACK_BEAT_LOOP:
    while (!done) {
#pragma HLS PIPELINE II=1
#pragma HLS LOOP_TRIPCOUNT min=1 max=65536
        // Straight-line: two exclusive conditional reads, then selects on registers.
        const bool rd_bulk = bulk;
        const bool rd_slot = !bulk && !padding;
        const bool bulk_was = bulk;       // `bulk` is updated below

        BulkWord w;
        w.data = 0; w.n = 0; w.last = 0;
        if (rd_bulk) w = bulk_in.read();

        OutSlot d;
        d.data = 0; d.is_end = 1; d.bulk = 0; d.fin = 0;       // a padding slot
        if (rd_slot) d = slot_in.read();

        // Bulk: place the word j slots up; what does not fit carries over.
        beat_t lo = 0, carry = 0;
        switch ((int)j) {
            case 0:  lo = w.data;         carry = 0;                               break;
            case 1:  lo = w.data << 128;  carry = w.data >> (DE_BEAT_BITS - 128);  break;
            case 2:  lo = w.data << 256;  carry = w.data >> (DE_BEAT_BITS - 256);  break;
            default: lo = w.data << 384;  carry = w.data >> (DE_BEAT_BITS - 384);  break;
        }
        const ap_uint<4> t = (ap_uint<4>)j + (ap_uint<4>)w.n;
        const bool b_full  = (t >= (ap_uint<4>)DE_SLOTS_PER_BEAT);

        // Slot: place one slot at j.
        beat_t one = 0;
        switch ((int)j) {
            case 0:  one.range(127,   0) = d.data; break;
            case 1:  one.range(255, 128) = d.data; break;
            case 2:  one.range(383, 256) = d.data; break;
            default: one.range(511, 384) = d.data; break;
        }
        const bool s_full = (j == (ap_uint<3>)(DE_SLOTS_PER_BEAT - 1));
        const ap_uint<3> s_nv = d.is_end ? nv : (ap_uint<3>)(nv + 1);

        const beat_t merged = acc | (bulk ? lo : one);
        const bool emit = bulk ? b_full : s_full;
        OBeat ob;
        ob.data   = merged;
        // Bulk payload is all real slots, and never follows an end slot.
        ob.nvalid = bulk ? (ap_uint<3>)DE_SLOTS_PER_BEAT : s_nv;

        if (!bulk && d.is_end) seen_end = true;

        if (bulk) {
            acc = b_full ? carry : merged;
            j   = b_full ? (ap_uint<3>)(t - (ap_uint<4>)DE_SLOTS_PER_BEAT)
                         : (ap_uint<3>)t;
            nv  = j;
            if (w.last) bulk = false;
        } else {
            acc = s_full ? (beat_t)0 : merged;
            nv  = s_full ? (ap_uint<3>)0 : s_nv;
            j   = s_full ? (ap_uint<3>)0 : (ap_uint<3>)(j + 1);
            if (d.fin)  padding = true;
            if (d.bulk) bulk = true;
        }

        // Only a slot can end the stream, so the exit test stays off the bulk FIFO read.
        const bool stream_end = !bulk_was && s_full && seen_end &&
            (burst_pos == (ap_uint<16>)(DE_WRITE_BURST_BEATS - 1));

        if (emit) {
            // `last` stays set once the end is seen; pdir_writer ORs it across the burst.
            ob.last = seen_end ? (ap_uint<1>)1 : (ap_uint<1>)0;
            beat_out.write(ob);
            const bool burst_end =
                (burst_pos == (ap_uint<16>)(DE_WRITE_BURST_BEATS - 1));
            burst_pos = burst_end ? (ap_uint<16>)0 : (ap_uint<16>)(burst_pos + 1);
            // Run to the end of the burst, or pdir_writer blocks on a beat that never arrives.
            if (stream_end) done = true;
        }
    }
}


// One beat read and one sequential AXI write per iteration, so 64-beat bursts run at II=1; memory bytes match the old slot writes.
void pdir_writer(
    hls::stream<OBeat>& beat_in,
    beat_t* pdir_out,
    u32 flag_base,      // in beats, not slots
    u32 flag_offset,    // in beats, not slots
    u32 iter
) {
    const u32 beats_per_block =
        (u32)((1 << DE_BLK_SIZE_LOG) / DE_BEAT_BYTES);
    const u32 flag_beat = flag_base + flag_offset * iter;
    const u32 bursts_per_block = beats_per_block / (u32)DE_WRITE_BURST_BEATS;

    bool loop_end = false;
    u32 burst_num = 0;
    u32 valid_num = 0;
    u32 block = 0;
    u32 in_block = 0;
    // Slots 0-3 are beat 0, so the header patch is one beat.
    beat_t head = 0;

CHUNK_LOOP:
    while (!loop_end) {
#pragma HLS LOOP_TRIPCOUNT min=1 max=1024
    BURST_LOOP:
        for (u32 i = 0; i < (u32)DE_WRITE_BURST_BEATS; i++) {
#pragma HLS PIPELINE II=1
            OBeat b = beat_in.read();
            pdir_out[burst_num * (u32)DE_WRITE_BURST_BEATS + i] = b.data;
            valid_num += b.nvalid;
            if (b.last) loop_end = true;
            if (burst_num == 0 && i == 0) head = b.data;
        }
        burst_num++;
        in_block++;

        if (in_block == bursts_per_block) {
            pdir_out[flag_beat + block] = (beat_t)DE_FLAG_READY;
            block++;
            in_block = 0;
        }
    }

    head.range(31, 0) = valid_num - 1;
    pdir_out[0] = head;

    pdir_out[flag_beat + block] = (beat_t)DE_FLAG_EOS;
}


// ---------------------------------------------------------- 7. dataflow region

void deserialize_single_iter(
    const beat_t* wire_in,
    volatile u32* in_flags,
    beat_t* pdir_out,
    const ap_uint<512>* rom_index,
    const ap_uint<512>* rom_entry,
    u32 flag_base,
    u32 flag_offset,
    u32 root_msg_id,
    u32 in_flag_base,
    u32 in_flag_offset,
    u32 iter
) {
#pragma HLS INLINE off
#pragma HLS DATAFLOW

    hls::stream<WBeat> wbeats("wbeats");
#pragma HLS STREAM variable=wbeats depth=DE_WBEAT_STREAM_DEPTH
    hls::stream<MBeat> mbeats("mbeats");
#pragma HLS STREAM variable=mbeats depth=DE_WIRE_STREAM_DEPTH
    hls::stream<BulkBeat> bulk_raw("bulk_raw");
#pragma HLS STREAM variable=bulk_raw depth=DE_BULK_STREAM_DEPTH
    hls::stream<BulkWord> bulk_words("bulk_words");
#pragma HLS STREAM variable=bulk_words depth=DE_BULK_STREAM_DEPTH
    hls::stream<FieldEvent> events_raw("events_raw");
#pragma HLS STREAM variable=events_raw depth=DE_FIELD_STREAM_DEPTH
    hls::stream<FieldEvent> events("events");
#pragma HLS STREAM variable=events depth=DE_FIELD_STREAM_DEPTH
    hls::stream<BuiltSlot> built("built");
#pragma HLS STREAM variable=built depth=DE_SLOT_STREAM_DEPTH
    hls::stream<OutSlot> slots("slots");
#pragma HLS STREAM variable=slots depth=DE_SLOT_STREAM_DEPTH
    hls::stream<OBeat> obeats("obeats");
#pragma HLS STREAM variable=obeats depth=DE_OBEAT_STREAM_DEPTH

    wire_reader(wire_in, in_flags, wbeats,
                in_flag_base, in_flag_offset, iter);
    beat_mask(wbeats, mbeats);
    pre_decoder(mbeats, rom_index, rom_entry, events_raw, bulk_raw, root_msg_id);
    bulk_align(bulk_raw, bulk_words);
    post_decoder(events_raw, events);
    pdir_packer(events, built);
    pk_splicer(built, slots);
    beat_pack(slots, bulk_words, obeats);
    pdir_writer(obeats, pdir_out, flag_base, flag_offset, iter);
}


// --------------------------------------------------------------- 8. kernel top

extern "C" void protoxl_de(
    const beat_t* wire_in,
    beat_t* pdir_out,
    const ap_uint<512>* rom_index,
    const ap_uint<512>* rom_entry,
    u32 flag_base,
    u32 flag_offset,
    u32 root_msg_id,
    u32 rom_index_beats,
    u32 rom_entry_beats,
    u32 num_iterations,
    volatile u32* in_flags,
    u32 in_flag_base,
    u32 in_flag_offset
) {
// 512-bit data ports with explicit burst lengths and enough outstanding transactions to cover HBM/host latency.
#pragma HLS INTERFACE m_axi port=wire_in    bundle=gmem_wire   depth=2048 \
    max_read_burst_length=64 num_read_outstanding=32
#pragma HLS INTERFACE m_axi port=pdir_out   bundle=gmem_pdir   depth=4608 \
    max_write_burst_length=64 num_write_outstanding=32
#pragma HLS INTERFACE m_axi port=rom_index  bundle=gmem_rom    depth=1024
#pragma HLS INTERFACE m_axi port=rom_entry  bundle=gmem_rom    depth=1024
// Own bundle for in_flags so flag polling does not queue behind wire burst reads.
#pragma HLS INTERFACE m_axi port=in_flags   bundle=gmem_inflag depth=64

    static ap_uint<512> rom_idx_bram[DE_ROM_INDEX_SIZE / 32];
    static ap_uint<512> rom_ent_bram[DE_MAX_ROM_ENTRIES / 8];
#pragma HLS BIND_STORAGE variable=rom_idx_bram type=ram_2p impl=bram
#pragma HLS BIND_STORAGE variable=rom_ent_bram type=ram_2p impl=bram

ROM_IDX_LOAD:
    for (u32 i = 0; i < rom_index_beats; i++) {
#pragma HLS PIPELINE II=1
#pragma HLS LOOP_TRIPCOUNT min=1 max=1024
        rom_idx_bram[i] = rom_index[i];
    }
ROM_ENT_LOAD:
    for (u32 i = 0; i < rom_entry_beats; i++) {
#pragma HLS PIPELINE II=1
#pragma HLS LOOP_TRIPCOUNT min=1 max=1024
        rom_ent_bram[i] = rom_entry[i];
    }

ITER_LOOP:
    for (u32 iter = 0; iter < num_iterations; iter++) {
        deserialize_single_iter(wire_in, in_flags, pdir_out,
                                rom_idx_bram, rom_ent_bram,
                                flag_base, flag_offset, root_msg_id,
                                in_flag_base, in_flag_offset, iter);
    }
}
