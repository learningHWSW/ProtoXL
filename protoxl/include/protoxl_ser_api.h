#pragma once
// protoxl_ser_api.h: protobuf-style encode API (Encoder/BatchEncoder::SerializeToString) over the protoxl kernel; include after benchmark_data.h and runtime_parser.h.

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#include <immintrin.h>

#include "xcl2.hpp"
#include "serialize.h"
#include "workload.h"
#include "runtime_populate.h"

namespace protoxl {

// Type binding: a type's PIR layout is its build_table_generic<T> table (close levels folded under COUNTED_DEPTH), built once per type.
template <class T>
class EncodeTypeInfo {
public:
    static const EncodeTypeInfo& get() {
        static const EncodeTypeInfo info;
        return info;
    }
    const std::vector<FieldEntry>& table() const { return table_; }

private:
    EncodeTypeInfo() {
        build_table_generic<T>(table_);
#if COUNTED_DEPTH
        fold_close_levels(table_);
#endif
    }
    std::vector<FieldEntry> table_;
};

// PIR sizing: exact bytes runtime_populate_pir() would write, so oversized messages are rejected before the unchecked fill.
inline size_t PirBytes(const std::vector<FieldEntry>& table, const void* base_obj) {
    auto packed = [](size_t n) -> size_t {
        size_t slots = 1 + (n + 1) / 2;          // length slot + element slots
#if !COUNTED_DEPTH
        slots += 1;                              // trailing end slot
#endif
        return slots * 16;
    };
    auto str = [](size_t len) -> size_t { return 16 + ((len + 15) / 16) * 16; };

    size_t bytes = 0;
    for (const auto& e : table) {
        const uint8_t* at = (const uint8_t*)base_obj + e.offset;
        switch (e.type) {
            case FT_STRING:
            case FT_BYTES:
                bytes += str(reinterpret_cast<const std::string*>(at)->size());
                break;
            case FT_REPEATED_STRING:
            case FT_REPEATED_BYTES:
                for (const auto& s : *reinterpret_cast<const std::vector<std::string>*>(at))
                    bytes += str(s.size());
                break;
            case FT_INT32_PACKED: case FT_UINT32_PACKED: case FT_SINT32_PACKED:
            case FT_FIXED32_PACKED: case FT_SFIXED32_PACKED: case FT_FLOAT_PACKED:
                bytes += packed(reinterpret_cast<const std::vector<uint32_t>*>(at)->size());
                break;
            case FT_ENUM_PACKED:
                bytes += packed(reinterpret_cast<const std::vector<int32_t>*>(at)->size());
                break;
            case FT_INT64_PACKED: case FT_UINT64_PACKED: case FT_SINT64_PACKED:
            case FT_FIXED64_PACKED: case FT_SFIXED64_PACKED: case FT_DOUBLE_PACKED:
                bytes += packed(reinterpret_cast<const std::vector<uint64_t>*>(at)->size());
                break;
            case FT_BOOL_PACKED:
                bytes += packed(reinterpret_cast<const std::vector<bool>*>(at)->size());
                break;
            case FT_REPEATED_SUBMSG:
                break;                           // emits nothing, as in the fill
            default:
                bytes += 16;                     // scalar, submessage start/end
                break;
        }
    }
    return bytes;
}

// Output trimming: a tag's first byte is never 0x00, so walking top-level fields to the first zero byte finds the exact end of the zero-padded output.
inline bool TrimWirePadding(const uint8_t* p, size_t n, size_t* exact, std::string* err) {
    auto varint = [&](size_t& pos, uint64_t& v) -> bool {
        v = 0;
        for (int shift = 0; shift < 64; shift += 7) {
            if (pos >= n) return false;
            const uint8_t b = p[pos++];
            v |= (uint64_t)(b & 0x7f) << shift;
            if (!(b & 0x80)) return true;
        }
        return false;
    };
    size_t pos = 0;
    while (pos < n && p[pos] != 0) {
        uint64_t tag = 0, v = 0;
        if (!varint(pos, tag) || (tag >> 3) == 0) {
            if (err) *err = "malformed tag at byte " + std::to_string(pos);
            return false;
        }
        switch (tag & 7) {
            case 0: if (!varint(pos, v)) { if (err) *err = "truncated varint"; return false; } break;
            case 1: pos += 8; break;
            case 2:
                if (!varint(pos, v)) { if (err) *err = "truncated length"; return false; }
                pos += (size_t)v;
                break;
            case 5: pos += 4; break;
            default:
                if (err) *err = "unsupported wire type " + std::to_string(tag & 7);
                return false;
        }
        if (pos > n) {
            if (err) *err = "field runs past the kernel output";
            return false;
        }
    }
    for (size_t i = pos; i < n; ++i) {
        if (p[i] != 0) {
            if (err) *err = "non-zero byte after the message end at " + std::to_string(i);
            return false;
        }
    }
    *exact = pos;
    return true;
}

// PIR fill: host.cpp's per-message sequence (fill, pad to 16 B and to a block, publish end flag 2); in/flags must start zeroed.
inline bool FillPirMessage(const std::vector<FieldEntry>& table, const void* obj,
                           uint8_t* in, volatile uint8_t* flags, size_t* used_out) {
    Cursor c(in, in, flags, 0, PIR_PASS_ALL);
    runtime_populate_pir(c, table, obj);
    const size_t used = (size_t)(c.ptr - in);
    if (used != PirBytes(table, obj)) return false;
    pir_advance(c, ((used + 15) / 16) * 16 - used);
    const size_t tail = (size_t)(c.ptr - in) % BLOCK_SIZE;
    if (tail > 0) pir_advance(c, BLOCK_SIZE - tail);
    publish_flag(flags, c.current_block_idx, 2);
    *used_out = (size_t)(c.ptr - in);
    return true;
}

// Buffer layout: Encoder buffer sizes and flag stride from its PIR ceiling (pure arithmetic, testable without a device).
struct EncoderLayout {
    size_t in_bytes;        // PIR buffer: ceiling rounded to a block, plus one
    uint32_t flag_offset;   // flags per iteration, a multiple of 64
    size_t flag_bytes;      // flag buffer
    size_t out_bytes;       // header beat + wire + burst padding

    static EncoderLayout For(size_t max_pir_bytes) {
        auto up = [](size_t n, size_t u) { return ((n + u - 1) / u) * u; };
        EncoderLayout l;
        // One extra block: the fill pads the message to a block boundary.
        l.in_bytes = up(max_pir_bytes, BLOCK_SIZE) + BLOCK_SIZE;
        l.flag_offset = (uint32_t)up(l.in_bytes / BLOCK_SIZE + 1, 64);
        l.flag_bytes = up(l.flag_offset, 4096);
        // Wire exceeds PIR only for packed 64-bit varints (10 B per 8 B element), so 2x plus header and burst padding is enough.
        l.out_bytes = up(2 * l.in_bytes + 64 + (size_t)WRITE_BURSTLEN * 16, 4096);
        return l;
    }
};

// Encoder: one per CU, one message per launch; args in, out, ext_read, ext_write, block_flags, blk_logsize, flag_offset, num_iterations=1, iter_beats; out[0] holds the block count, wire starts at byte 64.

class Encoder {
public:
    Encoder(cl::Context& ctx, cl::CommandQueue& q, cl::Program& prog,
            int pe_index, size_t max_pir_bytes)
        : q_(q), pe_index_(pe_index) {
        cl_int err = CL_SUCCESS;

        const EncoderLayout l = EncoderLayout::For(max_pir_bytes);
        in_bytes_ = l.in_bytes;
        flag_offset_ = l.flag_offset;
        flag_bytes_ = l.flag_bytes;
        out_bytes_ = l.out_bytes;
        const size_t ext_bytes = (size_t)EXT_FIFO_SIZE * 64;

        const std::string nm = "protoxl:{protoxl_" + std::to_string(pe_index + 1) + "}";
        krnl_ = cl::Kernel(prog, nm.c_str(), &err);
        if (err != CL_SUCCESS) { fail("missing kernel " + nm); return; }

        // PIR and flags live in host RAM: the host writes them in place and the kernel reads them over PCIe.
        cl_mem_ext_ptr_t host_ext = {0};
        host_ext.param = krnl_.get();
        host_ext.flags = XCL_MEM_EXT_HOST_ONLY;
        b_in_ = cl::Buffer(ctx, CL_MEM_READ_ONLY | CL_MEM_EXT_PTR_XILINX,
                           in_bytes_, &host_ext, &err);
        if (err != CL_SUCCESS) { fail("in alloc"); return; }
        b_flags_ = cl::Buffer(ctx, CL_MEM_READ_WRITE | CL_MEM_EXT_PTR_XILINX,
                              flag_bytes_, &host_ext, &err);
        if (err != CL_SUCCESS) { fail("block_flags alloc"); return; }

        // Output and spill FIFO go in device memory, pinned to each argument's bank (.param = kernel, .flags = arg index).
        auto dev_ext = [&](unsigned argidx) {
            cl_mem_ext_ptr_t e = {0};
            e.obj = nullptr;
            e.flags = argidx;
            e.param = krnl_.get();
            return e;
        };
        cl_mem_ext_ptr_t eo = dev_ext(1), ex = dev_ext(2);
        b_out_ = cl::Buffer(ctx, CL_MEM_WRITE_ONLY | CL_MEM_EXT_PTR_XILINX,
                            out_bytes_, &eo, &err);
        if (err != CL_SUCCESS) { fail("out alloc"); return; }
        b_ext_ = cl::Buffer(ctx, CL_MEM_READ_WRITE | CL_MEM_EXT_PTR_XILINX,
                            ext_bytes, &ex, &err);
        if (err != CL_SUCCESS) { fail("ext fifo alloc"); return; }

        // Bind before touching, so every buffer gets its argument's bank.
        krnl_.setArg(0, b_in_);
        krnl_.setArg(1, b_out_);
        krnl_.setArg(2, b_ext_);
        krnl_.setArg(3, b_ext_);
        krnl_.setArg(4, b_flags_);
        krnl_.setArg(5, (uint32_t)BLK_SIZE_LOG);
        krnl_.setArg(6, (uint32_t)flag_offset_);
        krnl_.setArg(7, (uint32_t)1);                       // num_iterations
        krnl_.setArg(8, (uint32_t)(in_bytes_ / 64));        // iter_beats

        in_ = (uint8_t*)q_.enqueueMapBuffer(b_in_, CL_TRUE, CL_MAP_WRITE, 0,
                                            in_bytes_, nullptr, nullptr, &err);
        if (err != CL_SUCCESS) { fail("in map"); return; }
        flags_ = (volatile uint8_t*)q_.enqueueMapBuffer(b_flags_, CL_TRUE,
                                                        CL_MAP_READ | CL_MAP_WRITE, 0,
                                                        flag_bytes_, nullptr, nullptr, &err);
        if (err != CL_SUCCESS) { fail("block_flags map"); return; }
        std::memset(in_, 0, in_bytes_);
        std::memset((void*)flags_, 0, flag_bytes_);
        _mm_sfence();

        std::vector<cl::Memory> dev{b_out_, b_ext_};
        q_.enqueueMigrateMemObjects(dev, CL_MIGRATE_MEM_OBJECT_CONTENT_UNDEFINED);
        q_.finish();
        ok_ = true;
    }

    // The protobuf-shaped call: *out becomes the wire bytes of src.
    template <class T>
    bool SerializeToString(const T& src, std::string* out) {
        cl::Event ev;
        if (!Launch<T>(src, &ev)) return false;
        ev.wait();
        return Harvest(out);
    }

    // Split form for BatchEncoder: Launch() fills and queues, Harvest() reads back; harvest before relaunching since buffers are reused.

    template <class T>
    bool Launch(const T& src, cl::Event* ev) {
        if (!ok_) return false;
        const std::vector<FieldEntry>& table = EncodeTypeInfo<T>::get().table();

        const size_t pir = PirBytes(table, &src);
        if (pir + BLOCK_SIZE > in_bytes_) {
            return fail("PIR of " + std::to_string(pir) + " bytes exceeds encoder capacity " +
                        std::to_string(in_bytes_ - BLOCK_SIZE));
        }

        // Header-only slots leave the payload lane untouched, so clear the previous message's PIR first.
        std::memset(in_, 0, round_up(last_pir_, BLOCK_SIZE));
        std::memset((void*)flags_, 0, flag_offset_);
        _mm_sfence();

        size_t used = 0;
        if (!FillPirMessage(table, &src, in_, flags_, &used))
            return fail("PIR fill does not match its measured size");
        last_pir_ = used;
        last_pir_bytes_ = pir;

        q_.enqueueTask(krnl_, nullptr, ev);
        return true;
    }

    bool Harvest(std::string* out) {
        uint32_t hdr[16] = {0};
        q_.enqueueReadBuffer(b_out_, CL_TRUE, 0, 64, hdr);
        const size_t bytes = (size_t)hdr[0] * 16;
        if (64 + bytes > out_bytes_) {
            return fail("implausible output block count " + std::to_string(hdr[0]));
        }
        stage_.resize(bytes);
        if (bytes) q_.enqueueReadBuffer(b_out_, CL_TRUE, 64, bytes, stage_.data());

        size_t exact = 0;
        std::string why;
        if (!TrimWirePadding(stage_.data(), bytes, &exact, &why)) return fail(why);
        out->assign((const char*)stage_.data(), exact);
        last_wire_bytes_ = exact;
        return true;
    }

    const std::string& last_error() const { return err_; }
    size_t last_pir_bytes() const { return last_pir_bytes_; }
    size_t last_wire_bytes() const { return last_wire_bytes_; }
    int pe_index() const { return pe_index_; }
    bool ok() const { return ok_; }

private:
    static size_t round_up(size_t n, size_t unit) { return ((n + unit - 1) / unit) * unit; }
    bool fail(const std::string& why) { err_ = why; return false; }

    cl::CommandQueue& q_;
    cl::Kernel krnl_;
    cl::Buffer b_in_, b_out_, b_ext_, b_flags_;
    uint8_t* in_ = nullptr;
    volatile uint8_t* flags_ = nullptr;
    std::vector<uint8_t> stage_;

    size_t in_bytes_ = 0, out_bytes_ = 0, flag_bytes_ = 0;
    uint32_t flag_offset_ = 0;
    size_t last_pir_ = 0;

    int pe_index_ = 0;
    bool ok_ = false;
    std::string err_;
    size_t last_pir_bytes_ = 0, last_wire_bytes_ = 0;
};

// BatchEncoder: launches a whole wave across PEs before waiting on any, so the kernels overlap.

class BatchEncoder {
public:
    BatchEncoder(cl::Context& ctx, cl::CommandQueue& q, cl::Program& prog,
                 size_t max_pir_bytes, int num_pes = NUM_PES) {
        pes_.reserve(num_pes);
        for (int p = 0; p < num_pes; ++p) {
            pes_.emplace_back(new Encoder(ctx, q, prog, p, max_pir_bytes));
            if (!pes_.back()->ok()) { err_ = pes_.back()->last_error(); return; }
        }
        ok_ = true;
    }

    ~BatchEncoder() { for (Encoder* e : pes_) delete e; }

    BatchEncoder(const BatchEncoder&) = delete;
    BatchEncoder& operator=(const BatchEncoder&) = delete;

    // Encodes srcs[i] into (*outs)[i]; returns the success count and marks failures in failed[i].
    template <class T>
    size_t SerializeToStrings(const std::vector<T>& srcs, std::vector<std::string>* outs,
                              std::vector<bool>* failed = nullptr) {
        if (!ok_) return 0;
        const size_t n = srcs.size();
        outs->assign(n, std::string());
        if (failed) failed->assign(n, false);

        const size_t lanes = pes_.size();
        std::vector<cl::Event> ev(lanes);
        std::vector<bool> live(lanes, false);
        size_t done = 0;

        for (size_t base = 0; base < n; base += lanes) {
            const size_t wave = std::min(lanes, n - base);
            for (size_t l = 0; l < wave; ++l) {
                live[l] = pes_[l]->Launch<T>(srcs[base + l], &ev[l]);
                if (!live[l]) {
                    if (failed) (*failed)[base + l] = true;
                    err_ = pes_[l]->last_error();
                }
            }
            for (size_t l = 0; l < wave; ++l) {
                if (!live[l]) continue;
                ev[l].wait();
                if (pes_[l]->Harvest(&(*outs)[base + l])) {
                    ++done;
                } else {
                    if (failed) (*failed)[base + l] = true;
                    err_ = pes_[l]->last_error();
                }
            }
        }
        return done;
    }

    const std::string& last_error() const { return err_; }
    bool ok() const { return ok_; }

private:
    std::vector<Encoder*> pes_;
    bool ok_ = false;
    std::string err_;
};

}  // namespace protoxl
