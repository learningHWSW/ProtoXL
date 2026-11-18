#ifndef _DESERIALIZE_H
#define _DESERIALIZE_H

#include <ap_int.h>
#include <stdint.h>

// Parameters and PDIR slot layout shared by the deserialize kernel and its host.

// ---------------------------------------------------------------- core scale

#ifndef DE_PE_COUNT
#define DE_PE_COUNT 8
#endif
const int NUM_DE_PES = DE_PE_COUNT;

// DE_PE_COUNT is a -D hook: the co-resident host is built with fewer decode PEs, and opening a CU the bitstream lacks throws.

// The host link, not the fabric, caps decode at about 6 PEs (inbound about 2.7), so tune this on a real co-resident build.

// ------------------------------------------------------------ block and flags

// Must match serialize.h: one block/flag convention serves both directions.
const int DE_BLK_SIZE_LOG = 14;
const int DE_BLOCK_SIZE   = 1 << DE_BLK_SIZE_LOG;

// Flag values are the same in both directions: the host writes input flags, the kernel writes output flags.
const int DE_FLAG_EMPTY = 0;
const int DE_FLAG_READY = 1;
const int DE_FLAG_EOS   = 2;

// Ingest contract: one 32-bit word per chunk, (bytes << 2) | READY or | EOS; an EOS chunk must arrive, earlier chunks are whole 64-byte beats, and the buffer is beat-padded.
const int DE_IN_STATUS_MASK = 0x3;
const int DE_IN_BYTES_SHIFT = 2;

const unsigned int DE_ROOT_BUDGET = 0xFFFFFFFFu;

// ------------------------------------------------------------ lane alignment

// A varint is at most 10 bytes and key+length at most 20, so this window always holds one whole field header.
const int DE_LANE_BYTES   = 16;
const int DE_WINDOW_BYTES = 48;
const int DE_WINDOW_BITS  = DE_WINDOW_BYTES * 8;

const int DE_READ_BURSTLEN     = 256;
const int DE_WRITE_BURSTLEN    = 256;
const int DE_WRITE_BUFFER_SIZE = 512;

// Beat alignment: memory ports move 64-byte beats for full AXI width while the decoder keeps 16-byte lanes (a wider lane would worsen the WALK_LOOP critical path).
const int DE_BEAT_BYTES     = 64;
const int DE_BEAT_BITS      = DE_BEAT_BYTES * 8;
const int DE_BEAT_SHIFT     = 6;                              // log2(DE_BEAT_BYTES)
const int DE_LANES_PER_BEAT = DE_BEAT_BYTES / DE_LANE_BYTES;  // 4

// Must match MAX_STACK_DEPTH in serialize.h.
const int DE_MAX_STACK_DEPTH = 15;

// PDIR slot: 16 bytes mirroring PIR (header, len/dst_offset, d0, d1); packed start carries the chunk's element count since payload slots have no header.

const int DE_SLOT_BYTES = 16;

// Four 16-byte slots per 64-byte beat; the PDIR byte layout is unchanged, only the write width.
const int DE_SLOTS_PER_BEAT    = DE_BEAT_BYTES / DE_SLOT_BYTES;      // 4
const int DE_WRITE_BURST_BEATS = DE_WRITE_BURSTLEN / DE_SLOTS_PER_BEAT;

// Output flags are one per 64-byte beat, since a 128-bit slot is not addressable through the 512-bit port.
const int DE_FLAG_STRIDE_BYTES = DE_BEAT_BYTES;

// Header bit positions. Must match gen_wrapper.py's header_raw and pir_reader().
const int DE_BIT_PRESENT        = 0;
const int DE_SHIFT_FTYPE        = 1;
const int DE_SHIFT_VARINT_TYPE  = 4;
const int DE_SHIFT_FIELD_NUM    = 8;
const int DE_BIT_IS_START       = 24;
const int DE_BIT_IS_END         = 25;
const int DE_BIT_IS_PACKED      = 26;
const int DE_SHIFT_CLOSE_LEVELS = 27;   // must match CLOSE_LEVELS_SHIFT
const int DE_CLOSE_LEVELS_BITS  = 4;

// Packed runs are emitted in bounded chunks of start(count)+payload+end, because counts are unknown until the payload ends (2048 elements = 16 KB BRAM per PE).
const int DE_PK_CHUNK_ELEMS = 2048;

// Packed elements per loop iteration stays 1: widening adds a serial chain on WALK_LOOP, the critical path.
const int DE_PK_UNROLL = 1;

// Header bit 31 marks a continuation chunk, telling the host to append to the vector it is building.
const int DE_BIT_PK_MORE = 31;


// Format modes: STRING_COPY=1, EMIT_DST_OFFSET=0 is byte-identical to PIR (bring-up); EMIT_DST_OFFSET=1 is production.

#ifndef DE_STRING_COPY
#define DE_STRING_COPY 1
#endif

// Long strings bypass the 16 B/cycle decoder via a raw-beat side channel spliced back in; 0 keeps every string on the decoder path.
#ifndef DE_STRING_BULK
#define DE_STRING_BULK 1
#endif
// Shortest payload taking the bulk path: it must end beyond window + current beat (>= 113 B), rounded to 128.
const int DE_BULK_MIN_BYTES = 128;

#ifndef DE_EMIT_DST_OFFSET
#define DE_EMIT_DST_OFFSET 1
#endif

#ifndef DE_PACKED_WIDTH_AWARE
#define DE_PACKED_WIDTH_AWARE 1
#endif

// Packed element widths in bytes, and how many fit one slot.
const int DE_PK_W1 = 1;   const int DE_PK_PER_SLOT_W1 = DE_SLOT_BYTES / DE_PK_W1;
const int DE_PK_W4 = 4;   const int DE_PK_PER_SLOT_W4 = DE_SLOT_BYTES / DE_PK_W4;
const int DE_PK_W8 = 8;   const int DE_PK_PER_SLOT_W8 = DE_SLOT_BYTES / DE_PK_W8;

// Packed element width; test ftype before vtype, since fixed64/sfixed64/double share varint_type 0 with uint32.
static inline int de_packed_width(int ftype, int vtype) {
    if (ftype == 1) return DE_PK_W8;          // I64:  fixed64, sfixed64, double
    if (ftype == 5) return DE_PK_W4;          // I32:  fixed32, sfixed32, float
    if (vtype == 6) return DE_PK_W1;          // bool
    if (vtype == 1 || vtype == 3 || vtype == 5) return DE_PK_W8;  // 64-bit varints
    return DE_PK_W4;                          // uint32/int32/sint32/enum
}


// Schema ROM: host-uploaded two-level table (rom_index[msg*FIELDS+field] -> entry, rom_entry -> descriptor) that tells LEN fields apart without baking the schema into the bitstream.

const int DE_MAX_MSG_TYPES   = 512;
const int DE_ROM_FIELDS      = 64;
const int DE_MAX_ROM_ENTRIES = 8192;

const int DE_ROM_INDEX_SIZE = DE_MAX_MSG_TYPES * DE_ROM_FIELDS;
const int DE_ROM_ABSENT     = 0xFFFF;

// Field numbers >= DE_ROM_FIELDS are not indexed; the host rejects such schemas rather than silently dropping data.

// 64-bit ROM entry. 32 bits does not fit: child needs 9 bits, dst_offset 16.
const int DE_ROM_SHIFT_FTYPE  = 0;   const int DE_ROM_BITS_FTYPE  = 3;
const int DE_ROM_SHIFT_VTYPE  = 3;   const int DE_ROM_BITS_VTYPE  = 4;
const int DE_ROM_SHIFT_KIND   = 7;   const int DE_ROM_BITS_KIND   = 3;
const int DE_ROM_SHIFT_CHILD  = 10;  const int DE_ROM_BITS_CHILD  = 9;
const int DE_ROM_SHIFT_DSTOFF = 19;  const int DE_ROM_BITS_DSTOFF = 16;

// Field kinds. Must match the K_* constants in gen_schema_rom.py.
const int DE_KIND_SCALAR     = 0;
const int DE_KIND_STRING     = 1;
const int DE_KIND_SUBMSG     = 2;
const int DE_KIND_PACKED     = 3;
const int DE_KIND_REP_STRING = 4;
const int DE_KIND_REP_SUBMSG = 5;

// ---------------------------------------------------------- stream depths

// Beat FIFOs hold one full 64-beat burst so the II=1 AXI loops never stall.
const int DE_WBEAT_STREAM_DEPTH  = DE_WRITE_BURST_BEATS;
const int DE_OBEAT_STREAM_DEPTH  = DE_WRITE_BURST_BEATS;

const int DE_WIRE_STREAM_DEPTH   = 8;     // masked beats into pre_decoder
// Bulk beat FIFOs cover the string header's event-path latency so bulk beats queue instead of stalling the decoder.
const int DE_BULK_STREAM_DEPTH   = 16;
const int DE_FIELD_STREAM_DEPTH  = 8;
const int DE_SLOT_STREAM_DEPTH   = 16;
// Completed block indices to flag_writer; shallow because flag_writer retires one per AXI write.
const int DE_BLOCK_STREAM_DEPTH  = 16;
const int DE_OUTPUT_STREAM_DEPTH = DE_WRITE_BURSTLEN * 2;

// No spill FIFO: nested lengths arrive on the wire, so decode needs no length stack, URAM queue or ext HBM ports.

#endif
