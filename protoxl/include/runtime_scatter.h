#pragma once

#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#include "deserialize.h"
// Included from workload.h after FieldEntry is defined; do not include workload.h here (cycle).

// Host mirror of runtime_populate.h: stores each PDIR slot at its kernel-resolved dst_offset, using an offset -> kind table built once from FieldEntry.

namespace protoxl {

// Host storage width of a scalar from its PDIR header; ftype before vtype since fixed64/sfixed64/double use varint_type 0.
inline int scalar_store_width(uint8_t ftype, uint8_t vtype) {
    if (ftype == 1) return 8;
    if (ftype == 5) return 4;
    if (vtype == 6) return 1;                      // bool
    if (vtype == 1 || vtype == 3 || vtype == 5) return 8;
    return 4;
}

// Offset -> field kind, built once from the host's own field table.
class ScatterTable {
public:
    void build(const std::vector<FieldEntry>& table, size_t struct_bytes) {
        kind_.assign(struct_bytes, K_NONE);
        scalars_.clear(); strings_.clear(); rep_strings_.clear();
        for (const auto& e : table) {
            if (e.type == FT_SUBMSG_START || e.type == FT_SUBMSG_END) continue;
            if (e.offset >= struct_bytes) continue;
            Kind k = classify(e.type);
            kind_[e.offset] = k;
            if (k == K_SCALAR)          scalars_.emplace_back((uint32_t)e.offset, scalar_bytes(e.type));
            else if (k == K_STRING)     strings_.push_back((uint32_t)e.offset);
            else if (k == K_REP_STRING) rep_strings_.push_back((uint32_t)e.offset);
        }
    }

    // Reset data but keep capacity: absent proto3 defaults must not keep old values, and repeated fields must not accumulate.
    void reset(void* base_obj) const {
        uint8_t* base = static_cast<uint8_t*>(base_obj);
        for (const auto& e : scalars_) std::memset(base + e.first, 0, e.second);
        for (uint32_t off : strings_) reinterpret_cast<std::string*>(base + off)->clear();
        // Repeated strings are trimmed by the scatter cursor; clearing here would free their buffers.
    }

    const std::vector<uint32_t>& rep_string_offsets() const { return rep_strings_; }

    enum Kind : uint8_t {
        K_NONE = 0, K_SCALAR, K_STRING, K_REP_STRING, K_PACKED, K_REP_SUBMSG
    };

    Kind at(uint32_t off) const {
        return (off < kind_.size()) ? (Kind)kind_[off] : K_NONE;
    }

private:
    static Kind classify(FieldType t) {
        switch (t) {
            case FT_STRING:
            case FT_BYTES:            return K_STRING;
            case FT_REPEATED_STRING:
            case FT_REPEATED_BYTES:   return K_REP_STRING;
            case FT_REPEATED_SUBMSG:  return K_REP_SUBMSG;
            default:
                if (t >= FT_INT32_PACKED && t <= FT_ENUM_PACKED) return K_PACKED;
                return K_SCALAR;
        }
    }
    static uint32_t scalar_bytes(FieldType t) {
        switch (t) {
            case FT_BOOL: return 1;
            case FT_INT32: case FT_UINT32: case FT_SINT32:
            case FT_FIXED32: case FT_SFIXED32: case FT_FLOAT: return 4;
            default: return 8;
        }
    }
    std::vector<uint8_t> kind_;
    std::vector<std::pair<uint32_t, uint32_t>> scalars_;   // offset, width
    std::vector<uint32_t> strings_;
    std::vector<uint32_t> rep_strings_;
};

// Pre-shaping (decode's PIR_PASS_HEADER): size every vector and string once so the scatter allocates nothing; the destination must start zeroed.
class ShapePlan {
public:
    // Walk a representative PDIR and record what each destination needs.
    void observe(const uint8_t* pdir, size_t n_slots, const ScatterTable& kinds) {
        for (size_t i = 0; i < n_slots; ++i) {
            const uint8_t* s = pdir + i * DE_SLOT_BYTES;
            uint32_t header, len_word, d0;
            std::memcpy(&header, s + 0, 4);
            std::memcpy(&len_word, s + 4, 4);
            std::memcpy(&d0, s + 8, 4);
            if ((header & 1u) == 0) continue;

            const uint8_t ftype = (uint8_t)((header >> DE_SHIFT_FTYPE) & 0x7u);
            const uint8_t vtype = (uint8_t)((header >> DE_SHIFT_VARINT_TYPE) & 0xFu);
            const bool is_start  = (header >> DE_BIT_IS_START) & 1u;
            const bool is_end    = (header >> DE_BIT_IS_END) & 1u;
            const bool is_packed = (header >> DE_BIT_IS_PACKED) & 1u;

            if (is_packed && is_start) {
                int w = de_packed_width(ftype, vtype);
                size_t payload_slots = ((size_t)len_word * w + DE_SLOT_BYTES - 1) / DE_SLOT_BYTES;
                bump(vec_elems_, d0, len_word);
                i += payload_slots + 1;
                continue;
            }
            if (is_start || is_end) continue;

            if (ftype == 2) {
                uint32_t byte_len = len_word;
#if DE_STRING_COPY
                uint32_t dst = d0;
                i += (byte_len + DE_SLOT_BYTES - 1) / DE_SLOT_BYTES;
#else
                uint32_t d1v;
                std::memcpy(&d1v, s + 12, 4);
                uint32_t dst = d1v;
#endif
                if (kinds.at(dst) == ScatterTable::K_REP_STRING) {
                        bump(rep_count_, dst, 1);
                    rep_lens_[dst].push_back(byte_len);   // exact size of THIS element
                } else {
                    max_at(str_bytes_, dst, byte_len);
                }
            }
        }
    }

    // Size everything once. After this the scatter allocates nothing.
    void apply(void* base_obj, const ScatterTable& kinds) const {
        uint8_t* base = static_cast<uint8_t*>(base_obj);
        for (const auto& kv : vec_elems_) {
            uint32_t off = kv.first;
            if (kinds.at(off) != ScatterTable::K_PACKED) continue;
            // Reserve on the widest representation; capacity survives clear().
            reinterpret_cast<std::vector<uint64_t>*>(base + off)->reserve(kv.second);
        }
        for (const auto& kv : rep_count_) {
            uint32_t off = kv.first;
            if (kinds.at(off) != ScatterTable::K_REP_STRING) continue;
            auto* v = reinterpret_cast<std::vector<std::string>*>(base + off);
            v->reserve(kv.second);
            // Materialise and size each element too, so assignments in place reuse buffers and the steady state allocates nothing.
            v->resize(kv.second);
            // Size each element to its own length, not the field maximum (max sizing cost 65 ms on stackoverflow).
            const auto lit = rep_lens_.find(off);
            if (lit != rep_lens_.end()) {
                const std::vector<uint32_t>& L = lit->second;
                const size_t n = (L.size() < v->size()) ? L.size() : v->size();
                for (size_t i = 0; i < n; ++i) (*v)[i].reserve(L[i]);
            }
        }
        for (const auto& kv : str_bytes_) {
            uint32_t off = kv.first;
            if (kinds.at(off) != ScatterTable::K_STRING) continue;
            reinterpret_cast<std::string*>(base + off)->reserve(kv.second);
        }
    }

    size_t entries() const { return vec_elems_.size() + rep_count_.size() + str_bytes_.size(); }

private:
    // Hashed lookup: a linear scan made observe() O(fields x offsets), 50.6 ms on stackoverflow.
    using OffMap = std::unordered_map<uint32_t, size_t>;
    static void bump(OffMap& m, uint32_t k, size_t v)   { m[k] += v; }
    static void max_at(OffMap& m, uint32_t k, size_t v) { size_t& e = m[k]; if (v > e) e = v; }
    OffMap vec_elems_;    // packed element counts
    OffMap rep_count_;    // repeated string counts
    // Per-element lengths so apply() can size each string exactly.
    std::unordered_map<uint32_t, std::vector<uint32_t> > rep_lens_;
    OffMap str_bytes_;    // longest singular string
};

// Compares one field between two objects of the same type (scatter result vs benchmark.inc source).
inline bool field_equal(const FieldEntry& e, const uint8_t* a, const uint8_t* b) {
    const uint8_t* pa = a + e.offset;
    const uint8_t* pb = b + e.offset;
    switch (e.type) {
        case FT_SUBMSG_START:
        case FT_SUBMSG_END:
        case FT_REPEATED_SUBMSG:
            return true;
        case FT_STRING:
        case FT_BYTES:
            return *reinterpret_cast<const std::string*>(pa) ==
                   *reinterpret_cast<const std::string*>(pb);
        case FT_REPEATED_STRING:
        case FT_REPEATED_BYTES:
            return *reinterpret_cast<const std::vector<std::string>*>(pa) ==
                   *reinterpret_cast<const std::vector<std::string>*>(pb);
        default: break;
    }
    if (e.type >= FT_INT32_PACKED && e.type <= FT_ENUM_PACKED) {
        if (e.type == FT_BOOL_PACKED)
            return *reinterpret_cast<const std::vector<bool>*>(pa) ==
                   *reinterpret_cast<const std::vector<bool>*>(pb);
        if (e.type == FT_INT64_PACKED || e.type == FT_UINT64_PACKED ||
            e.type == FT_SINT64_PACKED || e.type == FT_FIXED64_PACKED ||
            e.type == FT_SFIXED64_PACKED || e.type == FT_DOUBLE_PACKED)
            return *reinterpret_cast<const std::vector<uint64_t>*>(pa) ==
                   *reinterpret_cast<const std::vector<uint64_t>*>(pb);
        return *reinterpret_cast<const std::vector<uint32_t>*>(pa) ==
               *reinterpret_cast<const std::vector<uint32_t>*>(pb);
    }
    int w = 8;
    switch (e.type) {
        case FT_BOOL: w = 1; break;
        case FT_INT32: case FT_UINT32: case FT_SINT32:
        case FT_FIXED32: case FT_SFIXED32: case FT_FLOAT: w = 4; break;
        default: w = 8; break;
    }
    return std::memcmp(pa, pb, w) == 0;
}

struct ScatterStats {
    size_t slots = 0;
    size_t scalars = 0;
    size_t strings = 0;
    size_t packed_arrays = 0;
    size_t packed_elements = 0;
    size_t skipped = 0;      // fields with no entry in the offset table
};

// Consumes n_slots PDIR slots into base_obj; string payloads are copied out of `wire`.
namespace detail {
inline size_t& cursor_for(std::vector<std::pair<uint32_t, size_t>>& v, uint32_t off) {
    for (auto& e : v) if (e.first == off) return e.second;
    v.emplace_back(off, (size_t)0);
    return v.back().second;
}
}  // namespace detail

inline bool runtime_scatter_pdir(const uint8_t* pdir, size_t n_slots,
                                 const uint8_t* wire, size_t wire_len,
                                 void* base_obj, const ScatterTable& kinds,
                                 ScatterStats& st, std::string& err) {
    using detail::cursor_for;
    uint8_t* base = static_cast<uint8_t*>(base_obj);

    // Scattering a PDIR replaces the object's contents. Reset data, keep shape.
    kinds.reset(base_obj);
    std::vector<std::pair<uint32_t, size_t>> rep_cursors;

    for (size_t i = 0; i < n_slots; ++i) {
        const uint8_t* s = pdir + i * DE_SLOT_BYTES;
        uint32_t header, len_word, d0, d1;
        std::memcpy(&header,   s + 0,  4);
        std::memcpy(&len_word, s + 4,  4);
        std::memcpy(&d0,       s + 8,  4);
        std::memcpy(&d1,       s + 12, 4);
        st.slots++;

        if ((header & 1u) == 0) continue;                  // payload slot
        const uint8_t ftype = (uint8_t)((header >> DE_SHIFT_FTYPE) & 0x7u);
        const uint8_t vtype = (uint8_t)((header >> DE_SHIFT_VARINT_TYPE) & 0xFu);
        const bool is_start  = (header >> DE_BIT_IS_START) & 1u;
        const bool is_end    = (header >> DE_BIT_IS_END) & 1u;
        const bool is_packed = (header >> DE_BIT_IS_PACKED) & 1u;

        if (is_packed && is_start) {
            // The start slot carries the element count, so the headerless payload run is located without scanning.
            uint32_t count = len_word;
            uint32_t dst = d0;
            const bool continuation = (header >> DE_BIT_PK_MORE) & 1u;
            int w = de_packed_width(ftype, vtype);
            size_t payload_slots = (size_t)(((size_t)count * w + DE_SLOT_BYTES - 1) / DE_SLOT_BYTES);

            if (kinds.at(dst) == ScatterTable::K_PACKED) {
                // Elements are little-endian at their declared width and contiguous, so a chunk moves with one memcpy; continuation chunks append.
                const uint8_t* pay = pdir + (i + 1) * DE_SLOT_BYTES;
                if (w == 8) {
                    auto* v = reinterpret_cast<std::vector<uint64_t>*>(base + dst);
                    if (!continuation) v->clear();
                    size_t at = v->size();
                    v->resize(at + count);
                    if (count) std::memcpy(&(*v)[at], pay, (size_t)count * 8);
                } else if (w == 4) {
                    auto* v = reinterpret_cast<std::vector<uint32_t>*>(base + dst);
                    if (!continuation) v->clear();
                    size_t at = v->size();
                    v->resize(at + count);
                    if (count) std::memcpy(&(*v)[at], pay, (size_t)count * 4);
                } else {
                    auto* v = reinterpret_cast<std::vector<bool>*>(base + dst);
                    if (!continuation) v->clear();
                    for (uint32_t k = 0; k < count; ++k) v->push_back(pay[k] != 0);
                }
                st.packed_arrays++;
                st.packed_elements += count;
            } else {
                st.skipped++;
            }
            // Skip the payload slots and this chunk's end slot.
            i += payload_slots + 1;
            continue;
        }

        if (is_start || is_end) continue;   // singular submessages need no work

        if (ftype == 2) {                   // string or bytes
            uint32_t byte_len = len_word;
#if DE_STRING_COPY
            // Payload follows inline in the next slots; dst_offset rides in d0.
            uint32_t dst = d0;
            const uint8_t* src = s + DE_SLOT_BYTES;
            (void)wire; (void)wire_len; (void)d1;
#else
            uint32_t wire_off = d0;
            uint32_t dst = d1;
            if ((size_t)wire_off + byte_len > wire_len) {
                err = "string reference runs past the wire buffer";
                return false;
            }
            const uint8_t* src = wire + wire_off;
#endif
            ScatterTable::Kind k = kinds.at(dst);
            if (k == ScatterTable::K_STRING) {
                reinterpret_cast<std::string*>(base + dst)->assign((const char*)src, byte_len);
            } else if (k == ScatterTable::K_REP_STRING) {
                // Assign in place under a per-field cursor: emplace_back would accumulate on reuse and clearing would free buffers.
                auto* v = reinterpret_cast<std::vector<std::string>*>(base + dst);
                size_t& idx = cursor_for(rep_cursors, dst);
                if (idx < v->size()) (*v)[idx].assign((const char*)src, byte_len);
                else                 v->emplace_back((const char*)src, byte_len);
                ++idx;
            } else {
                st.skipped++;
            }
            st.strings++;
#if DE_STRING_COPY
            i += (byte_len + DE_SLOT_BYTES - 1) / DE_SLOT_BYTES;
#endif
            continue;
        }

        // Scalar: a typed store at a known offset, no schema traversal.
        uint32_t dst = len_word;
        if (kinds.at(dst) != ScatterTable::K_SCALAR) { st.skipped++; continue; }
        uint64_t value = ((uint64_t)d1 << 32) | (uint64_t)d0;
        switch (scalar_store_width(ftype, vtype)) {
            case 1: { uint8_t v = (uint8_t)value;  std::memcpy(base + dst, &v, 1); break; }
            case 4: { uint32_t v = (uint32_t)value; std::memcpy(base + dst, &v, 4); break; }
            default:{ std::memcpy(base + dst, &value, 8); break; }
        }
        st.scalars++;
    }

    // Trim repeated string vectors to this message's count; kept elements keep their buffers.
    for (const auto& c : rep_cursors) {
        auto* v = reinterpret_cast<std::vector<std::string>*>(base + c.first);
        if (v->size() > c.second) v->resize(c.second);
    }
    return true;
}

}  // namespace protoxl
