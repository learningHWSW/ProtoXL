#ifndef _PROTOXL_DESERIALIZE_REF_H
#define _PROTOXL_DESERIALIZE_REF_H

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#include "pdir.h"
#include "ref_schema.h"

// Scalar reference model of the decode kernel, one class per HLS stage (LaneAligner, TagScanner, FieldDecoder, walk_message, Visitor sinks) for stage-by-stage csim comparison.

namespace protoxl {
namespace ref {

// ---------------------------------------------------------------- D1 aligner

// Two 16-byte lanes: a 32-byte window always holds a whole field header (varint <= 10 B, key+length <= 20 B).
constexpr size_t kWindowBytes = 32;
constexpr size_t kLaneBytes   = 16;

class LaneAligner {
public:
    LaneAligner(const uint8_t* src, size_t n) : src_(src), n_(n) { fill(); }

    size_t pos()   const { return base_; }
    size_t avail() const { return valid_; }
    bool   eof()   const { return base_ >= n_; }

    const uint8_t* window() const { return win_; }
    uint8_t at(size_t i) const { return win_[i]; }

    void consume(size_t k) {
        if (k > valid_) k = valid_;
        base_ += k;
        valid_ -= k;
        if (valid_) std::memmove(win_, win_ + k, valid_);
        fill();
    }

    // Bulk advance past string/packed payload runs, which bypass the alignment window as in hardware.
    void skip(size_t k) {
        size_t target = std::min(n_, base_ + k);
        base_ = target;
        valid_ = 0;
        fill();
    }

    const uint8_t* raw(size_t abs) const { return src_ + abs; }
    size_t total() const { return n_; }
    size_t lane_loads() const { return lane_loads_; }

private:
    void fill() {
        while (valid_ + kLaneBytes <= kWindowBytes && base_ + valid_ < n_) {
            size_t take = std::min(kLaneBytes, n_ - (base_ + valid_));
            std::memcpy(win_ + valid_, src_ + base_ + valid_, take);
            valid_ += take;
            ++lane_loads_;
            if (take < kLaneBytes) break;   // last, partial lane
        }
        if (valid_ < kWindowBytes)
            std::memset(win_ + valid_, 0, kWindowBytes - valid_);
    }

    const uint8_t* src_;
    size_t n_;
    size_t base_ = 0;
    size_t valid_ = 0;
    size_t lane_loads_ = 0;
    uint8_t win_[kWindowBytes] = {0};
};

// ---------------------------------------------------------------- D2 scanner

// One MSB-clear mask over the window locates all varint boundaries at once, the same mask the hardware priority-encodes.
inline uint32_t continuation_mask(const uint8_t* win, size_t width) {
    uint32_t m = 0;
    for (size_t i = 0; i < width && i < 32; ++i)
        if ((win[i] & 0x80u) == 0) m |= (1u << i);
    return m;
}

// Length of the varint at window offset `off`, or 0 if it does not end inside the window.
inline int varint_len_from_mask(uint32_t mask, size_t off, size_t width) {
    if (off >= width) return 0;
    uint32_t tail = mask >> off;
    if (tail == 0) return 0;
    int len = __builtin_ctz(tail) + 1;
    if (off + (size_t)len > width) return 0;
    if (len > 10) return 0;                 // varints are at most 10 bytes
    return len;
}

// ---------------------------------------------------------------- D3 decoder

inline uint64_t decode_varint(const uint8_t* p, int len) {
    uint64_t v = 0;
    for (int i = 0; i < len; ++i)
        v |= (uint64_t)(p[i] & 0x7Fu) << (7 * i);
    return v;
}

inline uint64_t decode_fixed(const uint8_t* p, int nbytes) {
    uint64_t v = 0;
    for (int i = 0; i < nbytes; ++i) v |= (uint64_t)p[i] << (8 * i);
    return v;
}

inline int32_t zigzag_decode32(uint32_t v) {
    return (int32_t)((v >> 1) ^ (~(v & 1u) + 1u));
}

inline int64_t zigzag_decode64(uint64_t v) {
    return (int64_t)((v >> 1) ^ (~(v & 1ull) + 1ull));
}

// Packed element width; test ftype before vtype (fixed64/sfixed64/double share varint_type 0), mirroring de_packed_width().
inline int packed_width(uint8_t ftype, uint8_t vtype) {
    if (ftype == FT_I64) return 8;
    if (ftype == FT_I32) return 4;
    if (vtype == VT_BOOL) return 1;
    if (vtype == VT_UINT64 || vtype == VT_INT64 || vtype == VT_SINT64) return 8;
    return 4;
}

// Inverts encode_field()'s transform to the raw value as memcpy'd into PIR (negative int32 narrows back to 0x00000000FFFFFFFF).
inline uint64_t varint_to_app_value(uint64_t raw, uint8_t vtype) {
    switch (vtype) {
        case VT_INT32:  return (uint64_t)(uint32_t)raw;                       // truncate
        case VT_SINT32: return (uint64_t)(uint32_t)zigzag_decode32((uint32_t)raw);
        case VT_SINT64: return (uint64_t)zigzag_decode64(raw);
        case VT_BOOL:   return raw ? 1ull : 0ull;
        case VT_UINT32: return (uint64_t)(uint32_t)raw;
        case VT_INT64:
        case VT_UINT64:
        default:        return raw;
    }
}

// ---------------------------------------------------------------- D4/D5 sink

// Typed schema-walk events; app_value is always the raw 64-bit application value.
struct Visitor {
    virtual ~Visitor() = default;
    // abs_offset includes the parent chain like the kernel's depth stack; sinks must use it, not the message-relative dst_offset.
    virtual void on_scalar(const SchemaField& f, uint64_t app_value,
                           uint32_t abs_offset) = 0;
    virtual void on_string(const SchemaField& f, const uint8_t* data, size_t len,
                           uint32_t wire_offset, uint32_t abs_offset) = 0;
    virtual void on_submsg_start(const SchemaField& f, uint32_t abs_offset) = 0;
    virtual void on_submsg_end(const SchemaField& f, uint32_t abs_offset) = 0;
    virtual void on_packed(const SchemaField& f,
                           const std::vector<uint64_t>& app_values,
                           uint32_t abs_offset) = 0;
    virtual void on_unknown(uint32_t field_num, uint32_t wire_type) { (void)field_num; (void)wire_type; }
};

struct DecodeStats {
    size_t wire_bytes      = 0;
    size_t fields          = 0;
    size_t scalars         = 0;
    size_t strings         = 0;
    size_t string_bytes    = 0;
    size_t submsgs         = 0;
    size_t packed_arrays   = 0;
    size_t packed_elements = 0;
    size_t unknown_fields  = 0;
    size_t max_depth       = 0;
    size_t lane_loads      = 0;

    // Slot counts by class, measured so candidate PDIR formats can be repriced.
    size_t slots_scalar         = 0;   // one per scalar field
    size_t slots_submsg         = 0;   // start + end
    size_t slots_string_hdr     = 0;   // the length slot
    size_t slots_string_payload = 0;   // ceil(len/16) copied payload slots
    size_t slots_packed_hdr     = 0;   // start + end
    size_t slots_packed_payload = 0;   // ceil(n/2) element-pair slots

    // Scalars that fit in 32 bits, which decides whether a compact slot pays off.
    size_t scalars_fit32   = 0;
    // Strings short enough to inline into a slot's 8-byte payload lane.
    size_t strings_le8     = 0;

    // Packed elements by natural width, pricing what width-aware packing saves over PIR's 64-bit lanes.
    size_t pk_elems_w1 = 0;   // bool
    size_t pk_elems_w4 = 0;   // 32-bit
    size_t pk_elems_w8 = 0;   // 64-bit
    // Index i counts varints of length i+1; feeds the task 2 width histogram.
    size_t varint_len_hist[10] = {0};
};

// Walks one wire message strictly, returning false with `err` on malformed input.
bool walk_message(const Schema& schema,
                  const uint8_t* wire, size_t n,
                  uint32_t root_msg_id,
                  Visitor& sink,
                  DecodeStats& stats,
                  std::string& err);

// ---------------------------------------------------------------- D5/D6 PDIR

// Emits the PIR-shaped slot stream with explicit submessage ends; "pir" mode is byte-identical to PIR, "fast" takes the measured bandwidth wins.
struct PdirOptions {
    // Copy strings by default: the wire buffer is device-resident, so the host cannot follow a reference into it.
    bool string_copy        = true;
    bool emit_dst_offset    = true;   // ship the host struct offset in the slot
    bool packed_width_aware = true;   // pack elements at their declared width

    static PdirOptions pir_identical() {
        PdirOptions o;
        o.string_copy = true;
        o.emit_dst_offset = false;
        o.packed_width_aware = false;
        return o;
    }
};

class PdirVisitor : public Visitor {
public:
    explicit PdirVisitor(const PdirOptions& opt = PdirOptions()) : opt_(opt) {}

    void on_scalar(const SchemaField& f, uint64_t v, uint32_t abs_offset) override;
    void on_string(const SchemaField& f, const uint8_t* data, size_t len,
                   uint32_t wire_offset, uint32_t abs_offset) override;
    void on_submsg_start(const SchemaField& f, uint32_t abs_offset) override;
    void on_submsg_end(const SchemaField& f, uint32_t abs_offset) override;
    void on_packed(const SchemaField& f, const std::vector<uint64_t>& vals,
                   uint32_t abs_offset) override;

    const std::vector<uint8_t>& bytes() const { return out_.bytes(); }
    size_t slots() const { return out_.slots(); }

private:
    PdirOptions opt_;
    PdirWriter out_;
};

// One canonical text line per field with raw-hex values, for diffing against an independent protobuf parse.
class DumpVisitor : public Visitor {
public:
    void on_scalar(const SchemaField& f, uint64_t v, uint32_t abs_offset) override;
    void on_string(const SchemaField& f, const uint8_t* data, size_t len,
                   uint32_t wire_offset, uint32_t abs_offset) override;
    void on_submsg_start(const SchemaField& f, uint32_t abs_offset) override;
    void on_submsg_end(const SchemaField& f, uint32_t abs_offset) override;
    void on_packed(const SchemaField& f, const std::vector<uint64_t>& vals,
                   uint32_t abs_offset) override;

    // Sorted so wire order and field-number order compare equal.
    std::vector<std::string> sorted_lines() const;

private:
    std::string path_of(const SchemaField& f);

    std::vector<std::string> path_;                 // enclosing field names
    std::vector<std::string> lines_;
    // Per (path, field) occurrence counter giving repeated fields stable [i] indices.
    std::vector<std::pair<std::string, size_t>> counts_;
    size_t& count_for(const std::string& key);
};

uint64_t fnv1a64(const uint8_t* p, size_t n);

}  // namespace ref
}  // namespace protoxl

#endif
