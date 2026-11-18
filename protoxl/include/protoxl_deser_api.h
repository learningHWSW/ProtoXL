#pragma once
// protoxl_deser_api.h: protobuf-style decode API (Decoder/BatchDecoder::ParseFromString) over protoxl_de; include after benchmark_data.h, runtime_parser.h, schema_rom.h, workload.h, deserialize.h, runtime_scatter.h.

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#include <immintrin.h>

#include "xcl2.hpp"

namespace protoxl {

// Type binding: register each RawData_* type's schema root name once with PROTOXL_MESSAGE; a missing registration is a compile error.

template <class T>
struct MessageTraits;

#define PROTOXL_MESSAGE(RawT, schema_name)                    \
    namespace protoxl {                                       \
    template <>                                               \
    struct MessageTraits<RawT> {                              \
        static constexpr const char* root_name = schema_name; \
    };                                                        \
    }

// Per-type schema root and scatter table, resolved once on first use (thread-safe function-local static).
template <class T>
class TypeInfo {
public:
    static const TypeInfo& get() {
        static const TypeInfo info;
        return info;
    }

    const ScatterTable& kinds() const { return kinds_; }
    int root() const { return root_; }
    bool valid() const { return root_ >= 0; }

private:
    TypeInfo() {
        std::vector<FieldEntry> tbl;
        build_table_generic<T>(tbl);          // generated per RawData_* type
        kinds_.build(tbl, sizeof(T));
        root_ = protoxl_schema::schema_root_id(MessageTraits<T>::root_name);
    }

    ScatterTable kinds_;
    int root_ = -1;
};

// ROM pack: schema ROM packed into 512-bit beats, sending only the populated prefix.
inline bool BuildSchemaRom(std::vector<uint64_t>& romi_w,
                           std::vector<uint64_t>& rome_w,
                           std::string& err) {
    std::vector<uint16_t> rom_index(DE_ROM_INDEX_SIZE);
    std::vector<uint64_t> rom_entry(DE_MAX_ROM_ENTRIES);
    int rom_entries = 0;
    if (!protoxl_schema::build_schema_rom(rom_index.data(), rom_entry.data(),
                                          rom_entries, err)) {
        return false;
    }

    const size_t idx_used = (size_t)protoxl_schema::ROM_MSG_COUNT * DE_ROM_FIELDS;
    romi_w.assign((idx_used + 31) / 32 * 8, 0);
    for (size_t i = 0; i < idx_used; ++i)
        ((uint16_t*)romi_w.data())[i] = rom_index[i];
    rome_w.assign(((size_t)rom_entries + 7) / 8 * 8, 0);
    for (int i = 0; i < rom_entries; ++i) rome_w[i] = rom_entry[i];

    // Verify the packed ROM unpacks the way the kernel indexes it; a silent packing error would misclassify every field.
    const uint16_t* iw = (const uint16_t*)romi_w.data();
    size_t bad = 0;
    for (size_t i = 0; i < idx_used; ++i) if (iw[i] != rom_index[i]) ++bad;
    for (int i = 0; i < rom_entries; ++i) if (rome_w[i] != rom_entry[i]) ++bad;
    if (bad) {
        err = "schema ROM packing is wrong in " + std::to_string(bad) + " place(s)";
        return false;
    }
    return true;
}

// Buffer layout: Decoder buffer sizes and flag placement from its wire ceiling, same arithmetic as host_de.cpp.
struct DecoderLayout {
    size_t wire_bytes;      // wire buffer: ceiling rounded to a block
    size_t pdir_bytes;      // PDIR data region
    size_t flag_count;      // output flags (one per 64-byte beat)
    uint32_t flag_base;     // first flag, in beats of pdir_out
    size_t pdir_alloc;      // PDIR data + flags
    size_t pdir_slots;      // capacity in 16-byte slots

    static DecoderLayout For(size_t max_wire_bytes) {
        DecoderLayout l;
        l.wire_bytes = ((max_wire_bytes + DE_BLOCK_SIZE - 1) / DE_BLOCK_SIZE) * DE_BLOCK_SIZE;
        // PDIR sized at 12x wire (worst measured 8.4x); one flag per PDIR block, stored one per 64-byte beat after the data.
        l.pdir_bytes = ((l.wire_bytes * 12) + DE_BLOCK_SIZE) & ~(size_t)(DE_BLOCK_SIZE - 1);
        l.flag_count = ((l.wire_bytes * 12 + DE_BLOCK_SIZE) >> DE_BLK_SIZE_LOG) + 8;
        l.flag_base = (uint32_t)(l.pdir_bytes / DE_BEAT_BYTES);
        l.pdir_alloc = l.pdir_bytes + l.flag_count * DE_BEAT_BYTES;
        l.pdir_slots = l.pdir_bytes / DE_SLOT_BYTES;
        return l;
    }
};

// Input flag words per iteration (one EOS chunk + one guard word) and the page holding them, as in host_de.cpp.
const size_t kDeInFlagWords = 2;
const size_t kDeInFlagBytes = 4096;

// The single input flag word for a whole message: its exact byte count and EOS.
inline uint32_t DeInFlagWord(size_t wire_len) {
    return ((uint32_t)wire_len << DE_IN_BYTES_SHIFT) | (uint32_t)DE_FLAG_EOS;
}

// Decoder: one per CU with fixed buffers; args wire_in, pdir_out, rom_index, rom_entry, flag_base, flag_offset, root_msg_id, rom beats x2, num_iterations=1, in_flags, in_flag_base, in_flag_offset; the message length rides in one EOS input flag word.

class Decoder {
public:
    // rom_index / rom_entry are BuildSchemaRom() words, uploaded once here.
    Decoder(cl::Context& ctx, cl::CommandQueue& q, cl::Program& prog,
            int pe_index, size_t max_wire_bytes,
            const std::vector<uint64_t>& rom_index,
            const std::vector<uint64_t>& rom_entry)
        : q_(q), pe_index_(pe_index) {
        cl_int err = CL_SUCCESS;

        const DecoderLayout l = DecoderLayout::For(max_wire_bytes);
        wire_bytes_ = l.wire_bytes;
        flag_count_ = l.flag_count;
        flag_base_  = l.flag_base;
        pdir_slots_ = l.pdir_slots;
        const size_t pdir_alloc = l.pdir_alloc;

        const std::string nm =
            "protoxl_de:{protoxl_de_" + std::to_string(pe_index + 1) + "}";
        krnl_ = cl::Kernel(prog, nm.c_str(), &err);
        if (err != CL_SUCCESS) { fail("missing kernel " + nm); return; }

        // XRT: .param = kernel and .flags = arg index place the buffer in that argument's bank.
        auto dev_ext = [&](unsigned argidx) {
            cl_mem_ext_ptr_t e = {0};
            e.obj = nullptr;
            e.flags = argidx;
            e.param = krnl_.get();
            return e;
        };
        cl_mem_ext_ptr_t ew = dev_ext(0), ei = dev_ext(2), ee = dev_ext(3),
                         ef = dev_ext(10);

        b_wire_ = cl::Buffer(ctx, CL_MEM_READ_ONLY | CL_MEM_EXT_PTR_XILINX,
                             wire_bytes_, &ew, &err);
        if (err != CL_SUCCESS) { fail("wire_in alloc"); return; }
        b_romi_ = cl::Buffer(ctx, CL_MEM_READ_ONLY | CL_MEM_EXT_PTR_XILINX,
                             rom_index.size() * 8, &ei, &err);
        if (err != CL_SUCCESS) { fail("rom_index alloc"); return; }
        b_rome_ = cl::Buffer(ctx, CL_MEM_READ_ONLY | CL_MEM_EXT_PTR_XILINX,
                             rom_entry.size() * 8, &ee, &err);
        if (err != CL_SUCCESS) { fail("rom_entry alloc"); return; }
        in_flags_.assign(kDeInFlagBytes / 4, 0);
        b_infl_ = cl::Buffer(ctx, CL_MEM_READ_ONLY | CL_MEM_EXT_PTR_XILINX,
                             kDeInFlagBytes, &ef, &err);
        if (err != CL_SUCCESS) { fail("in_flags alloc"); return; }

        // PDIR lives in host RAM so the scatter can read it without a migrate.
        cl_mem_ext_ptr_t ext_p = {0};
        ext_p.flags = XCL_MEM_EXT_HOST_ONLY;
        b_pdir_ = cl::Buffer(ctx, CL_MEM_READ_WRITE | CL_MEM_EXT_PTR_XILINX,
                             pdir_alloc, &ext_p, &err);
        if (err != CL_SUCCESS) { fail("pdir_out alloc"); return; }

        // Bind buffers to arguments before mapping or writing them, or they get no bank and the CU rejects them.
        krnl_.setArg(0, b_wire_);
        krnl_.setArg(1, b_pdir_);
        krnl_.setArg(2, b_romi_);
        krnl_.setArg(3, b_rome_);
        krnl_.setArg(10, b_infl_);

        pdir_ = (uint8_t*)q_.enqueueMapBuffer(b_pdir_, CL_TRUE,
                                              CL_MAP_READ | CL_MAP_WRITE, 0,
                                              pdir_alloc, nullptr, nullptr, &err);
        if (err != CL_SUCCESS) { fail("pdir map"); return; }
        out_flags_ = (volatile uint8_t*)(pdir_ + (size_t)flag_base_ * DE_BEAT_BYTES);

        q_.enqueueWriteBuffer(b_romi_, CL_FALSE, 0, rom_index.size() * 8, rom_index.data());
        q_.enqueueWriteBuffer(b_rome_, CL_FALSE, 0, rom_entry.size() * 8, rom_entry.data());

        // Per-decoder constant args; ROM sizes are passed in 512-bit beats (8 words each).
        krnl_.setArg(4,  (uint32_t)flag_base_);
        krnl_.setArg(5,  (uint32_t)flag_count_);
        krnl_.setArg(7,  (uint32_t)(rom_index.size() / 8));
        krnl_.setArg(8,  (uint32_t)(rom_entry.size() / 8));
        krnl_.setArg(9,  (uint32_t)1);                     // num_iterations
        krnl_.setArg(11, (uint32_t)0);                     // in_flag_base
        krnl_.setArg(12, (uint32_t)kDeInFlagWords);          // in_flag_offset
        q_.finish();

        ok_ = true;
    }

    // protobuf-style call: clears *dst, decodes the whole buffer into it, false on any failure.
    template <class T>
    bool ParseFromString(const char* wire, size_t wire_len, T* dst) {
        cl::Event ev;
        if (!Launch<T>(wire, wire_len, &ev)) return false;
        ev.wait();
        return Harvest<T>(wire, wire_len, dst);
    }

    template <class T>
    bool ParseFromString(const std::string& wire, T* dst) {
        return ParseFromString<T>(wire.data(), wire.size(), dst);
    }

    // Split form for BatchDecoder: Launch() queues, Harvest() scatters after the event; harvest before relaunching since buffers are reused.

    template <class T>
    bool Launch(const char* wire, size_t wire_len, cl::Event* ev) {
        if (!ok_) return false;
        const auto& info = TypeInfo<T>::get();
        if (!info.valid()) {
            return fail(std::string("no schema root for ") + MessageTraits<T>::root_name);
        }
        if (wire_len == 0 || wire_len > wire_bytes_) {
            return fail("wire length " + std::to_string(wire_len) +
                        " exceeds decoder capacity " + std::to_string(wire_bytes_));
        }

        // Pad the wire to a whole beat with zeros; the kernel reads the last beat whole and masks it.
        const size_t padded = round_up(wire_len, DE_BEAT_BYTES);
        stage_.assign(padded, 0);
        std::memcpy(stage_.data(), wire, wire_len);

        // One EOS chunk word with the exact byte count; the second word stays EMPTY so an overrun spins instead of decoding garbage.
        in_flags_[0] = DeInFlagWord(wire_len);
        in_flags_[1] = (uint32_t)DE_FLAG_EMPTY;

        std::memset((void*)out_flags_, DE_FLAG_EMPTY, flag_count_ * DE_BEAT_BYTES);
        _mm_sfence();

        cl::Event wev, fev;
        q_.enqueueWriteBuffer(b_wire_, CL_FALSE, 0, padded, stage_.data(), nullptr, &wev);
        std::vector<cl::Event> wdep{wev};
        q_.enqueueWriteBuffer(b_infl_, CL_FALSE, 0, kDeInFlagBytes, in_flags_.data(), &wdep, &fev);

        krnl_.setArg(6, (uint32_t)info.root());
        std::vector<cl::Event> deps{fev};
        q_.enqueueTask(krnl_, &deps, ev);
        return true;
    }

    template <class T>
    bool Harvest(const char* wire, size_t wire_len, T* dst) {
        uint32_t slots = 0;
        std::memcpy(&slots, pdir_, 4);

        // Like protobuf's EndedAtLimit(): fail unless the decode produced a sane slot count.
        if (slots == 0 || slots > pdir_slots_) {
            return fail("implausible slot count " + std::to_string(slots));
        }

        ScatterStats st;
        std::string err;
        // Resets *dst internally -- data cleared, capacity kept.
        if (!runtime_scatter_pdir(pdir_ + DE_SLOT_BYTES, slots,
                                  (const uint8_t*)wire, wire_len,
                                  dst, TypeInfo<T>::get().kinds(), st, err)) {
            return fail(err);
        }
        last_slots_ = slots;
        last_stats_ = st;
        return true;
    }

    // Error detail is exposed beside the bool result instead of widening the protobuf-style signature.
    const std::string& last_error() const { return err_; }
    size_t last_slots() const { return last_slots_; }
    const ScatterStats& last_stats() const { return last_stats_; }
    int pe_index() const { return pe_index_; }
    bool ok() const { return ok_; }

private:
    static size_t round_up(size_t n, size_t unit) {
        return ((n + unit - 1) / unit) * unit;
    }
    bool fail(const std::string& why) { err_ = why; return false; }

    cl::CommandQueue& q_;
    cl::Kernel krnl_;
    cl::Buffer b_wire_, b_pdir_, b_romi_, b_rome_, b_infl_;
    uint8_t* pdir_ = nullptr;
    volatile uint8_t* out_flags_ = nullptr;
    std::vector<uint8_t> stage_;
    std::vector<uint32_t> in_flags_;

    size_t wire_bytes_ = 0;
    size_t pdir_slots_ = 0;
    uint32_t flag_base_ = 0;
    size_t flag_count_ = 0;

    int pe_index_ = 0;
    bool ok_ = false;
    std::string err_;
    size_t last_slots_ = 0;
    ScatterStats last_stats_;
};

// BatchDecoder: deals messages across PEs so each scatter overlaps the other PEs' decodes; the API to benchmark.

class BatchDecoder {
public:
    BatchDecoder(cl::Context& ctx, cl::CommandQueue& q, cl::Program& prog,
                 size_t max_wire_bytes,
                 const std::vector<uint64_t>& rom_index,
                 const std::vector<uint64_t>& rom_entry,
                 int num_pes = NUM_DE_PES) {
        pes_.reserve(num_pes);
        for (int p = 0; p < num_pes; ++p) {
            pes_.emplace_back(new Decoder(ctx, q, prog, p, max_wire_bytes,
                                          rom_index, rom_entry));
            if (!pes_.back()->ok()) { err_ = pes_.back()->last_error(); return; }
        }
        ok_ = true;
    }

    ~BatchDecoder() { for (Decoder* d : pes_) delete d; }

    BatchDecoder(const BatchDecoder&) = delete;
    BatchDecoder& operator=(const BatchDecoder&) = delete;

    // Decodes wires[i] into dsts[i]; returns the success count and marks failures in failed[i].
    template <class T>
    size_t ParseFromStrings(const std::vector<std::string>& wires,
                            std::vector<T>& dsts,
                            std::vector<bool>* failed = nullptr) {
        if (!ok_ || wires.size() != dsts.size()) return 0;
        const size_t n = wires.size();
        if (failed) failed->assign(n, false);

        const size_t lanes = pes_.size();
        std::vector<cl::Event> ev(lanes);
        std::vector<bool> live(lanes, false);
        std::vector<size_t> job(lanes, 0);
        size_t done = 0;

        for (size_t base = 0; base < n; base += lanes) {
            const size_t wave = std::min(lanes, n - base);

            // Fill the wave: every PE gets work before any of them is waited on.
            for (size_t l = 0; l < wave; ++l) {
                const size_t i = base + l;
                live[l] = pes_[l]->Launch<T>(wires[i].data(), wires[i].size(), &ev[l]);
                job[l] = i;
                if (!live[l] && failed) (*failed)[i] = true;
            }

            // Drain in order. PE 0's scatter overlaps PEs 1..N-1 still decoding.
            for (size_t l = 0; l < wave; ++l) {
                if (!live[l]) continue;
                ev[l].wait();
                const size_t i = job[l];
                if (pes_[l]->Harvest<T>(wires[i].data(), wires[i].size(), &dsts[i])) {
                    ++done;
                } else {
                    if (failed) (*failed)[i] = true;
                    err_ = pes_[l]->last_error();
                }
            }
        }
        return done;
    }

    const std::string& last_error() const { return err_; }
    bool ok() const { return ok_; }

private:
    std::vector<Decoder*> pes_;
    bool ok_ = false;
    std::string err_;
};

}  // namespace protoxl
