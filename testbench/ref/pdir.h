#ifndef _PROTOXL_REF_PDIR_H
#define _PROTOXL_REF_PDIR_H

#include <cstdint>
#include <cstring>
#include <vector>

// PDIR slot, byte-identical to a PIR slot: header (present, ftype, varint_type, field_num, start/end/packed, close_levels), len, d0, d1; payload slots carry raw bytes.

#include "de_params.h"

namespace protoxl {
namespace ref {

constexpr int kSlotBytes = 16;

// Generated from the same hw_config.json as the kernel, so these cannot drift from deserialize.h.
constexpr int DE_PK_CHUNK_ELEMS = kPkChunkElems;
constexpr int DE_BIT_PK_MORE = kBitPkMore;

// Header bit positions mirror gen_wrapper.py's header_raw and pir_reader(); change both together.
constexpr int kBitPresent      = 0;
constexpr int kShiftFtype      = 1;
constexpr int kShiftVarintType = 4;
constexpr int kShiftFieldNum   = 8;
constexpr int kBitIsStart      = 24;
constexpr int kBitIsEnd        = 25;
constexpr int kBitIsPacked     = 26;
constexpr int kShiftCloseLevels = 27;   // matches CLOSE_LEVELS_SHIFT
constexpr int kCloseLevelsBits  = 4;

// ftype -- the wire-type category, as encoded in the PIR header.
constexpr uint8_t FT_VARINT = 0;
constexpr uint8_t FT_I64    = 1;
constexpr uint8_t FT_LEN    = 2;
constexpr uint8_t FT_I32    = 5;

// varint_type: the value transform applied before encoding (matches TYPE_MAP in gen_wrapper.py).
constexpr uint8_t VT_UINT32 = 0;
constexpr uint8_t VT_UINT64 = 1;
constexpr uint8_t VT_INT32  = 2;
constexpr uint8_t VT_INT64  = 3;
constexpr uint8_t VT_SINT32 = 4;
constexpr uint8_t VT_SINT64 = 5;
constexpr uint8_t VT_BOOL   = 6;

struct Slot {
    uint32_t header = 0;
    uint32_t len    = 0;
    uint32_t d0     = 0;
    uint32_t d1     = 0;

    static Slot raw16(const uint8_t* p) {
        Slot s;
        std::memcpy(&s.header, p + 0, 4);
        std::memcpy(&s.len,    p + 4, 4);
        std::memcpy(&s.d0,     p + 8, 4);
        std::memcpy(&s.d1,     p + 12, 4);
        return s;
    }

    void store(uint8_t* p) const {
        std::memcpy(p + 0,  &header, 4);
        std::memcpy(p + 4,  &len,    4);
        std::memcpy(p + 8,  &d0,     4);
        std::memcpy(p + 12, &d1,     4);
    }

    bool present()  const { return (header >> kBitPresent) & 1u; }
    uint8_t ftype() const { return (uint8_t)((header >> kShiftFtype) & 0x7u); }
    uint8_t vtype() const { return (uint8_t)((header >> kShiftVarintType) & 0xFu); }
    uint32_t field_num() const { return (header >> kShiftFieldNum) & 0xFFFFu; }
    bool is_start()  const { return (header >> kBitIsStart) & 1u; }
    bool is_end()    const { return (header >> kBitIsEnd) & 1u; }
    bool is_packed() const { return (header >> kBitIsPacked) & 1u; }

    uint64_t value64() const { return ((uint64_t)d1 << 32) | (uint64_t)d0; }
    void set_value64(uint64_t v) { d0 = (uint32_t)v; d1 = (uint32_t)(v >> 32); }
};

inline uint32_t make_header(uint8_t ftype, uint8_t vtype, uint32_t field_num,
                            bool is_start = false, bool is_end = false,
                            bool is_packed = false) {
    uint32_t h = 1u;                                  // present
    h |= (uint32_t)(ftype & 0x7u) << kShiftFtype;
    h |= (uint32_t)(vtype & 0xFu) << kShiftVarintType;
    h |= (field_num & 0xFFFFu) << kShiftFieldNum;
    if (is_start)  h |= 1u << kBitIsStart;
    if (is_end)    h |= 1u << kBitIsEnd;
    if (is_packed) h |= 1u << kBitIsPacked;
    return h;
}

// A PDIR buffer is just bytes; slots are appended 16 at a time.
class PdirWriter {
public:
    void slot(const Slot& s) {
        size_t at = buf_.size();
        buf_.resize(at + kSlotBytes);
        s.store(buf_.data() + at);
        ++slots_;
    }

    // Raw payload bytes zero-padded to whole slots, as copy_with_flags() lays them down.
    void payload(const uint8_t* p, size_t n) {
        size_t padded = ((n + kSlotBytes - 1) / kSlotBytes) * kSlotBytes;
        size_t at = buf_.size();
        buf_.resize(at + padded, 0);
        if (n) std::memcpy(buf_.data() + at, p, n);
        slots_ += padded / kSlotBytes;
    }

    const std::vector<uint8_t>& bytes() const { return buf_; }
    size_t slots() const { return slots_; }

private:
    std::vector<uint8_t> buf_;
    size_t slots_ = 0;
};

}  // namespace ref
}  // namespace protoxl

#endif
