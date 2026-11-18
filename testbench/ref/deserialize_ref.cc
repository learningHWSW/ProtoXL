#include "deserialize_ref.h"

#include <cstdio>
#include <sstream>

namespace protoxl {
namespace ref {

namespace {

struct Frame {
    uint32_t msg_id;
    uint64_t remaining;             // wire bytes left in this message
    const SchemaField* opener;      // field that opened it; null for the root
    uint32_t base;                  // accumulated destination offset
    uint32_t opener_abs;            // absolute offset of the opening field
};

// Wire type implied by a field's PIR ftype, matching encode_field()'s mapping.
inline uint32_t wire_type_of(uint8_t ftype) {
    switch (ftype) {
        case FT_I64: return 1;
        case FT_LEN: return 2;
        case FT_I32: return 5;
        default:     return 0;
    }
}

}  // namespace

uint64_t fnv1a64(const uint8_t* p, size_t n) {
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i) {
        h ^= (uint64_t)p[i];
        h *= 1099511628211ull;
    }
    return h;
}

bool walk_message(const Schema& schema,
                  const uint8_t* wire, size_t n,
                  uint32_t root_msg_id,
                  Visitor& sink,
                  DecodeStats& stats,
                  std::string& err) {
    LaneAligner al(wire, n);
    std::vector<Frame> stack;
    stack.push_back({root_msg_id, (uint64_t)n, nullptr, 0, 0});
    stats.wire_bytes += n;

    // Every consumed byte is charged to every open frame, so one counter per level replaces serialization's two-pass length logic.
    auto charge = [&](uint64_t k) -> bool {
        for (auto& f : stack) {
            if (f.remaining < k) return false;
            f.remaining -= k;
        }
        return true;
    };

    auto read_varint = [&](uint64_t& out_val, int& out_len) -> bool {
        uint32_t mask = continuation_mask(al.window(), al.avail());
        int len = varint_len_from_mask(mask, 0, al.avail());
        if (len <= 0) return false;
        out_val = decode_varint(al.window(), len);
        out_len = len;
        stats.varint_len_hist[len - 1]++;
        return true;
    };

    while (!stack.empty()) {
        if (stack.back().remaining == 0) {
            const SchemaField* opener = stack.back().opener;
            uint32_t opener_abs = stack.back().opener_abs;
            stack.pop_back();
            if (opener) sink.on_submsg_end(*opener, opener_abs);
            continue;
        }

        stats.max_depth = std::max(stats.max_depth, stack.size());

        // --- key ---
        uint64_t key = 0; int klen = 0;
        if (!read_varint(key, klen)) { err = "truncated key varint"; return false; }
        al.consume(klen);
        if (!charge((uint64_t)klen)) { err = "key crosses a message boundary"; return false; }

        uint32_t field_num = (uint32_t)(key >> 3);
        uint32_t wtype     = (uint32_t)(key & 0x7u);
        if (field_num == 0) { err = "field number 0 is not legal"; return false; }

        const SchemaField* sf = schema.find(stack.back().msg_id, field_num);

        // --- unknown field: skip by wire type alone ---
        if (!sf) {
            stats.unknown_fields++;
            sink.on_unknown(field_num, wtype);
            uint64_t skip = 0;
            if (wtype == 0) {
                uint64_t v; int l;
                if (!read_varint(v, l)) { err = "truncated unknown varint"; return false; }
                al.consume(l); skip = (uint64_t)l;
            } else if (wtype == 1) {
                al.skip(8); skip = 8;
            } else if (wtype == 5) {
                al.skip(4); skip = 4;
            } else if (wtype == 2) {
                uint64_t len; int l;
                if (!read_varint(len, l)) { err = "truncated unknown length"; return false; }
                al.consume(l);
                al.skip(len);
                skip = (uint64_t)l + len;
            } else {
                err = "unsupported wire type " + std::to_string(wtype);
                return false;
            }
            if (!charge(skip)) { err = "unknown field overruns its message"; return false; }
            continue;
        }

        stats.fields++;

        // A wire type that disagrees with the schema means mismatched message and schema: fail loudly.
        if (wtype != wire_type_of(sf->ftype) &&
            !(sf->kind == KIND_PACKED && wtype == 2)) {
            // A packed field may also arrive unpacked (one record per element).
            if (!(sf->kind == KIND_PACKED && wtype == wire_type_of(sf->ftype))) {
                err = "wire type " + std::to_string(wtype) + " does not match schema for " +
                      schema.msgs[stack.back().msg_id].name + "." + sf->name;
                return false;
            }
        }

        switch (wtype) {
            case 0: {   // VARINT
                uint64_t raw; int l;
                if (!read_varint(raw, l)) { err = "truncated varint value"; return false; }
                al.consume(l);
                if (!charge((uint64_t)l)) { err = "varint overruns its message"; return false; }
                uint64_t app = varint_to_app_value(raw, sf->vtype);
                sink.on_scalar(*sf, app, stack.back().base + sf->dst_offset);
                stats.scalars++;
                stats.slots_scalar++;
                if (app <= 0xFFFFFFFFull) stats.scalars_fit32++;
                break;
            }
            case 1: {   // I64
                if (al.avail() < 8) { err = "truncated fixed64"; return false; }
                uint64_t v = decode_fixed(al.window(), 8);
                al.consume(8);
                if (!charge(8)) { err = "fixed64 overruns its message"; return false; }
                sink.on_scalar(*sf, v, stack.back().base + sf->dst_offset);
                stats.scalars++;
                stats.slots_scalar++;
                if (v <= 0xFFFFFFFFull) stats.scalars_fit32++;
                break;
            }
            case 5: {   // I32
                if (al.avail() < 4) { err = "truncated fixed32"; return false; }
                uint64_t v = decode_fixed(al.window(), 4);
                al.consume(4);
                if (!charge(4)) { err = "fixed32 overruns its message"; return false; }
                sink.on_scalar(*sf, v, stack.back().base + sf->dst_offset);
                stats.scalars++;
                stats.slots_scalar++;
                stats.scalars_fit32++;
                break;
            }
            case 2: {   // LEN -- submessage, string/bytes, or packed array
                uint64_t len; int l;
                if (!read_varint(len, l)) { err = "truncated length varint"; return false; }
                al.consume(l);
                if (!charge((uint64_t)l)) { err = "length overruns its message"; return false; }
                if (al.pos() + len > n) { err = "length runs past end of buffer"; return false; }

                if (sf->kind == KIND_SUBMSG || sf->kind == KIND_REP_SUBMSG) {
                    if (sf->child < 0 || (size_t)sf->child >= schema.msgs.size()) {
                        err = "submessage field " + sf->name + " has no child type";
                        return false;
                    }
                    uint32_t child_abs = stack.back().base + sf->dst_offset;
                    sink.on_submsg_start(*sf, child_abs);
                    stats.submsgs++;
                    stats.slots_submsg += 2;      // start now, end on pop
                    // Push after charging the header so the child's budget is exactly its payload.
                    stack.push_back({(uint32_t)sf->child, len, sf, child_abs, child_abs});
                    break;
                }

                if (sf->kind == KIND_STRING || sf->kind == KIND_REP_STRING) {
                    uint32_t wire_off = (uint32_t)al.pos();
                    const uint8_t* data = al.raw(al.pos());
                    sink.on_string(*sf, data, (size_t)len, wire_off, stack.back().base + sf->dst_offset);
                    al.skip(len);
                    if (!charge(len)) { err = "string overruns its message"; return false; }
                    stats.strings++;
                    stats.string_bytes += (size_t)len;
                    stats.slots_string_hdr++;
                    stats.slots_string_payload += (size_t)((len + 15) / 16);
                    if (len <= 8) stats.strings_le8++;
                    break;
                }

                if (sf->kind == KIND_PACKED) {
                    // PIR's length slot holds an element count, so elements are decoded before the start slot is emitted.
                    size_t end = al.pos() + (size_t)len;
                    std::vector<uint64_t> vals;
                    while (al.pos() < end) {
                        uint64_t v = 0;
                        if (sf->ftype == FT_VARINT) {
                            uint64_t raw; int el;
                            if (!read_varint(raw, el)) { err = "truncated packed varint"; return false; }
                            al.consume(el);
                            v = varint_to_app_value(raw, sf->vtype);
                        } else if (sf->ftype == FT_I64) {
                            if (al.avail() < 8) { err = "truncated packed fixed64"; return false; }
                            v = decode_fixed(al.window(), 8);
                            al.consume(8);
                        } else if (sf->ftype == FT_I32) {
                            if (al.avail() < 4) { err = "truncated packed fixed32"; return false; }
                            v = decode_fixed(al.window(), 4);
                            al.consume(4);
                        } else {
                            err = "packed field " + sf->name + " has non-numeric ftype";
                            return false;
                        }
                        vals.push_back(v);
                    }
                    if (al.pos() != end) { err = "packed payload did not end on an element boundary"; return false; }
                    if (!charge(len)) { err = "packed array overruns its message"; return false; }
                    sink.on_packed(*sf, vals, stack.back().base + sf->dst_offset);
                    stats.packed_arrays++;
                    stats.packed_elements += vals.size();
                    stats.slots_packed_hdr += 2;
                    stats.slots_packed_payload += (vals.size() + 1) / 2;
                    switch (packed_width(sf->ftype, sf->vtype)) {
                        case 1:  stats.pk_elems_w1 += vals.size(); break;
                        case 4:  stats.pk_elems_w4 += vals.size(); break;
                        default: stats.pk_elems_w8 += vals.size(); break;
                    }
                    break;
                }

                err = "LEN field " + sf->name + " has unexpected kind " + std::to_string(sf->kind);
                return false;
            }
            default:
                err = "unsupported wire type " + std::to_string(wtype);
                return false;
        }
    }

    if (al.pos() != n) {
        err = "trailing bytes after the root message";
        return false;
    }
    stats.lane_loads += al.lane_loads();
    return true;
}

// ------------------------------------------------------------------ PDIR sink

void PdirVisitor::on_scalar(const SchemaField& f, uint64_t v, uint32_t abs_offset) {
    Slot s;
    s.header = make_header(f.ftype, f.vtype, f.num);
    // A scalar's unused `len` carries dst_offset at no bandwidth cost.
    s.len = opt_.emit_dst_offset ? abs_offset : 0u;
    s.set_value64(v);
    out_.slot(s);
}

void PdirVisitor::on_string(const SchemaField& f, const uint8_t* data, size_t len,
                            uint32_t wire_offset, uint32_t abs_offset) {
    Slot s;
    s.header = make_header(f.ftype, f.vtype, f.num);
    s.len = (uint32_t)len;
    if (opt_.string_copy) {
        // String payload follows, so dst_offset rides in d0 (len holds the byte length).
        s.d0 = opt_.emit_dst_offset ? abs_offset : 0u;
        s.d1 = 0;
        out_.slot(s);
        if (len) out_.payload(data, len);
    } else {
        // Zero-copy: a reference into the wire buffer replaces the copied payload slots (250x on string-heavy suites).
        s.d0 = wire_offset;
        s.d1 = opt_.emit_dst_offset ? abs_offset : 0u;
        out_.slot(s);
    }
}

void PdirVisitor::on_submsg_start(const SchemaField& f, uint32_t abs_offset) {
    Slot s;
    s.header = make_header(f.ftype, f.vtype, f.num, /*start=*/true);
    s.len = opt_.emit_dst_offset ? abs_offset : 0u;
    out_.slot(s);
}

void PdirVisitor::on_submsg_end(const SchemaField& f, uint32_t abs_offset) {
    Slot s;
    s.header = make_header(f.ftype, f.vtype, f.num, /*start=*/false, /*end=*/true);
    s.len = opt_.emit_dst_offset ? abs_offset : 0u;
    out_.slot(s);
}

void PdirVisitor::on_packed(const SchemaField& f, const std::vector<uint64_t>& vals,
                            uint32_t abs_offset) {
    // Packed runs are chunked with the count in the start slot (bit 31 marks continuation); element width tests ftype before vtype.
    size_t w = 8;
    if (opt_.packed_width_aware) w = (size_t)packed_width(f.ftype, f.vtype);

    size_t done = 0;
    bool first = true;
    while (done < vals.size() || first) {
        size_t n = std::min((size_t)DE_PK_CHUNK_ELEMS, vals.size() - done);

        Slot start;
        start.header = make_header(f.ftype, f.vtype, f.num,
                                   /*start=*/true, /*end=*/false, /*packed=*/true);
        if (!first) start.header |= (1u << DE_BIT_PK_MORE);
        start.len = (uint32_t)n;
        start.d0 = opt_.emit_dst_offset ? abs_offset : 0u;
        start.d1 = 0;
        out_.slot(start);

        if (n) {
            if (w == 8) {
                // Two 64-bit lanes per slot; an odd tail leaves the high lane zero.
                std::vector<uint8_t> raw(n * 8, 0);
                for (size_t i = 0; i < n; ++i)
                    for (int b = 0; b < 8; ++b)
                        raw[i * 8 + b] = (uint8_t)(vals[done + i] >> (8 * b));
                out_.payload(raw.data(), raw.size());
            } else {
                std::vector<uint8_t> raw(n * w, 0);
                for (size_t i = 0; i < n; ++i)
                    for (size_t b = 0; b < w; ++b)
                        raw[i * w + b] = (uint8_t)(vals[done + i] >> (8 * b));
                out_.payload(raw.data(), raw.size());
            }
        }

        Slot end;
        end.header = make_header(f.ftype, f.vtype, f.num,
                                 /*start=*/false, /*end=*/true, /*packed=*/true);
        end.len = 0;
        out_.slot(end);

        done += n;
        first = false;
    }
}

// ------------------------------------------------------------------ dump sink

size_t& DumpVisitor::count_for(const std::string& key) {
    for (auto& kv : counts_)
        if (kv.first == key) return kv.second;
    counts_.emplace_back(key, 0);
    return counts_.back().second;
}

std::string DumpVisitor::path_of(const SchemaField& f) {
    std::string prefix;
    for (const auto& p : path_) { prefix += p; prefix += '.'; }
    return prefix + f.name;
}

void DumpVisitor::on_scalar(const SchemaField& f, uint64_t v, uint32_t abs_offset) {
    (void)abs_offset;
    char buf[128];
    const char* tag = (f.ftype == FT_I64) ? "f64" : (f.ftype == FT_I32) ? "f32" : "v";
    std::snprintf(buf, sizeof(buf), "%s %s %016llx",
                  path_of(f).c_str(), tag, (unsigned long long)v);
    lines_.emplace_back(buf);
}

void DumpVisitor::on_string(const SchemaField& f, const uint8_t* data, size_t len,
                            uint32_t wire_offset, uint32_t abs_offset) {
    (void)wire_offset; (void)abs_offset;
    std::string p = path_of(f);
    size_t idx = count_for(p)++;
    char buf[256];
    std::snprintf(buf, sizeof(buf), "%s[%zu] s %zu %016llx",
                  p.c_str(), idx, len, (unsigned long long)fnv1a64(data, len));
    lines_.emplace_back(buf);
}

void DumpVisitor::on_submsg_start(const SchemaField& f, uint32_t abs_offset) {
    (void)abs_offset;
    std::string p = path_of(f);
    size_t idx = count_for(p)++;
    path_.push_back(f.name + "[" + std::to_string(idx) + "]");
}

void DumpVisitor::on_submsg_end(const SchemaField& f, uint32_t abs_offset) {
    (void)f; (void)abs_offset;
    if (!path_.empty()) path_.pop_back();
}

void DumpVisitor::on_packed(const SchemaField& f, const std::vector<uint64_t>& vals,
                            uint32_t abs_offset) {
    (void)abs_offset;
    // Hash little-endian 64-bit values, a representation the Python oracle reproduces exactly.
    std::vector<uint8_t> le(vals.size() * 8);
    for (size_t i = 0; i < vals.size(); ++i)
        for (int b = 0; b < 8; ++b)
            le[i * 8 + b] = (uint8_t)(vals[i] >> (8 * b));

    std::string p = path_of(f);
    size_t idx = count_for(p)++;
    char buf[256];
    std::snprintf(buf, sizeof(buf), "%s[%zu] p %zu %016llx",
                  p.c_str(), idx, vals.size(),
                  (unsigned long long)fnv1a64(le.data(), le.size()));
    lines_.emplace_back(buf);
}

std::vector<std::string> DumpVisitor::sorted_lines() const {
    std::vector<std::string> out = lines_;
    std::sort(out.begin(), out.end());
    return out;
}

}  // namespace ref
}  // namespace protoxl
