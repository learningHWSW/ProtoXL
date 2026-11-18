#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <cstring>
#include <immintrin.h>
#include <algorithm>
#include "xcl2.hpp" 
#include "serialize.h"

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;

inline void publish_flag(volatile u8* flags, size_t idx, u8 val) {
    flags[idx] = val;
    _mm_sfence();
}

enum FieldType {
    FT_INT32, FT_INT64, FT_UINT32, FT_UINT64,
    FT_SINT32, FT_SINT64, FT_BOOL, FT_DOUBLE, FT_FLOAT,
    FT_FIXED64, FT_SFIXED64, FT_FIXED32, FT_SFIXED32,
    FT_STRING, FT_BYTES,
    FT_REPEATED_STRING, FT_REPEATED_BYTES,
    FT_SUBMSG_START, FT_SUBMSG_END,
    FT_INT32_PACKED, FT_INT64_PACKED, FT_UINT32_PACKED, FT_UINT64_PACKED,
    FT_SINT32_PACKED, FT_SINT64_PACKED, FT_BOOL_PACKED, FT_DOUBLE_PACKED, FT_FLOAT_PACKED,
    FT_FIXED64_PACKED, FT_SFIXED64_PACKED, FT_FIXED32_PACKED, FT_SFIXED32_PACKED,
    FT_ENUM_PACKED,        // repeated enum, packed like int32
    FT_REPEATED_SUBMSG     // vector<StructT> with typed sub-fields
};

struct FieldEntry {
    size_t offset;      // byte offset of this field in the parent struct
    uint32_t header;    // PIR header word
    FieldType type;
    size_t count;
    std::string name;   // fully-qualified field name (e.g. "rows", "sequences")

    // FT_REPEATED_SUBMSG only: appends an element and returns a pointer to it
    std::function<void*(void*)> add_element_fn;

    // FT_REPEATED_SUBMSG only: element field table, offsets relative to 0
    std::vector<FieldEntry> sub_fields;

    FieldEntry() = default;
    FieldEntry(size_t off, uint32_t hdr, FieldType t, size_t cnt, std::string n)
        : offset(off), header(hdr), type(t), count(cnt), name(std::move(n)) {}
};

#define OFFSET_OF(type, field) ((size_t)(&((type*)0)->field))

// Folds runs of FT_SUBMSG_END into the preceding entry's close_levels; -DCOUNTED_DEPTH=0 keeps the original PIR.
#ifndef COUNTED_DEPTH
#define COUNTED_DEPTH 1
#endif

inline size_t& counted_depth_folded() { static size_t n = 0; return n; }
inline size_t& counted_depth_kept()   { static size_t n = 0; return n; }

inline bool fe_is_packed(FieldType t) {
    return (t >= FT_INT32_PACKED && t <= FT_ENUM_PACKED);
}

// Only entries emitting exactly one header slot may carry a close (a packed start's close lands after its payload).
inline bool fe_can_carry_close(FieldType t) {
    switch (t) {
        case FT_SUBMSG_END:
        case FT_REPEATED_STRING: // one length slot per element
        case FT_REPEATED_BYTES:
        case FT_REPEATED_SUBMSG: // emits nothing
            return false;
        default:
            break;
    }
    return true;
}

// Returns how many END entries were folded away.
inline size_t fold_close_levels(std::vector<FieldEntry>& table) {
    std::vector<FieldEntry> out;
    out.reserve(table.size());
    size_t folded = 0;

    for (size_t i = 0; i < table.size(); ) {
        if (table[i].type != FT_SUBMSG_END) { out.push_back(table[i]); ++i; continue; }

        size_t j = i;
        while (j < table.size() && table[j].type == FT_SUBMSG_END) ++j;
        const size_t n = j - i;

        size_t take = 0;
        if (!out.empty() && fe_can_carry_close(out.back().type)) {
            uint32_t already = (out.back().header & CLOSE_LEVELS_MASK) >> CLOSE_LEVELS_SHIFT;
            // a packed carrier spends one level on closing its own run
            const size_t reserved = fe_is_packed(out.back().type) ? 1u : 0u;
            size_t room = (size_t)CLOSE_LEVELS_LIMIT - (size_t)already - reserved;
            take = (n < room) ? n : room;
            if (take > 0) {
                out.back().header = (out.back().header & ~CLOSE_LEVELS_MASK)
                                  | (uint32_t)((already + take) << CLOSE_LEVELS_SHIFT);
                folded += take;
            }
        }
        for (size_t k = take; k < n; ++k) out.push_back(table[i + k]);
        i = j;
    }

    counted_depth_folded() += folded;
    counted_depth_kept()   += (size_t)std::count_if(out.begin(), out.end(),
                                 [](const FieldEntry& e){ return e.type == FT_SUBMSG_END; });
    table.swap(out);
    return folded;
}

// PIR slots have a header lane (bytes 0-7, filled once by PIR_PASS_HEADER) and a payload lane (bytes 8-15, refilled by PIR_PASS_DATA).
enum PirPass : uint8_t {
    PIR_PASS_ALL    = 0,
    PIR_PASS_HEADER = 1,
    PIR_PASS_DATA   = 2
};

struct Cursor {
    uint8_t* ptr;
    uint8_t* base_ptr;              // Base address of the PE's buffer
    size_t size;                    // Total buffer size
    uint32_t current_msg_id;
    volatile uint8_t* flags_ptr;    // Pointer to separate block_flags buffer
    size_t current_block_idx;       // Current index to write flag in block_flags
    PirPass pass;                   // which lanes this traversal writes

    Cursor(uint8_t* p, uint8_t* b, volatile uint8_t* f, size_t blk_idx, PirPass ps = PIR_PASS_ALL)
        : ptr(p), base_ptr(b), flags_ptr(f), current_block_idx(blk_idx), pass(ps) {}
};

inline bool pir_write_header(const Cursor& c) { return c.pass != PIR_PASS_DATA; }
inline bool pir_write_data(const Cursor& c)   { return c.pass != PIR_PASS_HEADER; }

// Advances the cursor and publishes a block's sync flag when crossing a boundary (not on the header pass).
inline void pir_advance(Cursor& c, size_t bytes) {
    c.ptr += bytes;
    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
    if (new_blk > c.current_block_idx) {
        if (pir_write_data(c)) {
            publish_flag(c.flags_ptr, c.current_block_idx, 1);
        }
        c.current_block_idx = new_blk;
    }
}

inline void copy_with_flags(Cursor& c, const void* src, size_t len) {
    bool write = pir_write_data(c);
    size_t remaining = len;
    const uint8_t* src_ptr = static_cast<const uint8_t*>(src);
    while (remaining > 0) {
        size_t current_offset = (c.ptr - c.base_ptr) & (BLOCK_SIZE - 1); // offset within block
        size_t space_in_block = BLOCK_SIZE - current_offset;
        size_t to_copy = std::min(remaining, space_in_block);

        if (to_copy > 0) {
            if (write) std::memcpy(c.ptr, src_ptr, to_copy);
            c.ptr += to_copy;
            src_ptr += to_copy;
            remaining -= to_copy;
        }

        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
        if (new_blk > c.current_block_idx) {
            if (write) publish_flag(c.flags_ptr, c.current_block_idx, 1);
            c.current_block_idx = new_blk;
        }
    }
}

struct Workload {
    std::string name;
    void* raw_data;
    
    std::function<void*()> create_wrapper;
    std::function<void(void* wrapper)> exec_reserve;
    std::function<void(void* wrapper, void* raw_data, u8*& output_ptr, u8* base_ptr, volatile u8* flags, size_t& current_block_idx, PirPass pass)> exec_fill;
    std::function<void(void* wrapper)> delete_wrapper;
    std::function<bool(const std::vector<u8, aligned_allocator<u8>>&, size_t, size_t)> verifier;
    std::function<void(const std::vector<u8, aligned_allocator<u8>>&, size_t, size_t)> saver;

    // Deserialize hooks for host_de.cpp: raw_data is ground truth, so a scattered copy must match it field for field.

    // Sizes the ScatterTable and allocates the destination. Call once.
    std::function<void()> scatter_init;
    // Pre-scatter sizes the destination graph from a representative PDIR so scatter allocates nothing; timed apart as one-time setup.
    std::function<bool(const u8* pdir, size_t n_slots, std::string& err)> scatter_preshape;
    // Scatters n_slots of PDIR into the destination object.
    std::function<bool(const u8* pdir, size_t n_slots, const u8* wire, size_t wire_len,
                       std::string& err)> scatter_exec;
    // Compares the scattered object against raw_data. Returns mismatch count.
    std::function<int(std::string& first_bad)> scatter_verify;
    std::function<void()> scatter_free;
};

#include "runtime_populate.h"
#include <memory>

#include "runtime_inc_parser.h"
#include "runtime_scatter.h"

template <typename RawT, typename WrapT>
Workload create_workload(
    std::string suite_name,
    std::string name,
    u32 msg_count,
    std::string target_func,
    std::function<void(WrapT&)> reserve_func,
    void (*fill_func)(Cursor&, WrapT&, const RawT&),
    std::function<void(std::vector<FieldEntry>&)> build_table_func = nullptr
) {
    Workload wd;
    wd.name = name;

    wd.create_wrapper = []() -> void* {
        return new WrapT();
    };

    wd.exec_reserve = [=](void* wrapper) {
        WrapT* w = static_cast<WrapT*>(wrapper);
        reserve_func(*w);
    };

    auto table_ptr = std::make_shared<std::vector<FieldEntry>>();
    if (build_table_func) {
        build_table_func(*table_ptr);
#if COUNTED_DEPTH
        fold_close_levels(*table_ptr);
#endif
    }

    RawT* r = new RawT();
    // With a field table RawT is filled from the .inc file; otherwise fill_func populates it.
    if (build_table_func) {
        std::string inc_path = "../testbench/hw/" + suite_name + "/benchmark.inc";
        // _Set_F1 -> _Reserve_F1
        std::string reserve_func = target_func;
        size_t set_pos = reserve_func.find("_Set_");
        if (set_pos != std::string::npos)
            reserve_func.replace(set_pos, 5, "_Reserve_");
        // Reserve first so parse_and_set() never reallocates
        RuntimeIncParser::parse_and_reserve(inc_path, reserve_func, r, *table_ptr);
        RuntimeIncParser::parse_and_set(inc_path, target_func, r, *table_ptr);
    }
    wd.raw_data = r;

    wd.exec_fill = [=](void* wrapper, void* raw_data, u8*& output_ptr, u8* base_ptr, volatile u8* flags, size_t& current_block_idx, PirPass pass) {
        WrapT* w = static_cast<WrapT*>(wrapper);
        RawT* r = static_cast<RawT*>(raw_data);

        Cursor c { output_ptr, base_ptr, flags, current_block_idx, pass };

        if (build_table_func) {
            for(u32 i = 0; i < msg_count; i++) {
                runtime_populate_pir(c, *table_ptr, r);
            }
        } else {
            // Hand-written fill is not lane-aware: it writes whole slots on either pass (idempotent).
            for(u32 i = 0; i < msg_count; i++) {
                fill_func(c, *w, *r);
            }
        }
        output_ptr = c.ptr; 
        current_block_idx = c.current_block_idx;
    };

    wd.delete_wrapper = [=](void* wrapper) {
        delete static_cast<WrapT*>(wrapper);
        delete static_cast<RawT*>(wd.raw_data);
    };

    wd.verifier = [=](const std::vector<u8, aligned_allocator<u8>>& global_buf, size_t region_offset, size_t region_size) -> bool {
        std::string g_path = "../testbench/sw/" + suite_name + "/results/" + suite_name + "_" + name + "_0.bin";
        std::ifstream f(g_path, std::ios::binary | std::ios::ate);
        if(!f) {
            std::cerr << "    [FAIL] " << name << ": Cannot open golden file " << g_path << "\n";
            return false;
        }
        
        size_t g_sz = f.tellg(); 
        std::vector<u8> g_data(g_sz);
        f.seekg(0);
        f.read((char*)g_data.data(), g_sz);

        const u8* fpga_data_ptr = global_buf.data() + region_offset;
        size_t valid_bytes = region_size;
        
        if (g_sz > valid_bytes) {
            std::cerr << "    [FAIL] " << name << ": Output size is too small. Golden size: " << g_sz << ", Valid bytes: " << valid_bytes << "\n";
            return false;
        }

        bool is_pass = true; 
        size_t offset = 0;
        int match_count = 0;
        
        while(offset + g_sz <= valid_bytes && match_count < (int)msg_count) {
            if(std::memcmp(fpga_data_ptr + offset, g_data.data(), g_sz) != 0) {
                std::cerr << "    [FAIL] " << name << ": Data mismatch at message offset " << offset << "\n";
                
               
                for (size_t b = 0; b < g_sz; ++b) {
                    if (fpga_data_ptr[offset + b] != g_data[b]) {
                        std::cerr << " First byte mismatch at index [" << b << "]\n"
                                  << " Expected: 0x" << std::hex << std::setw(2) << std::setfill('0') << (int)g_data[b] 
                                  << ", Got: 0x" << std::setw(2) << std::setfill('0') << (int)fpga_data_ptr[offset + b] << std::dec << "\n";
                        break; 
                    }
                }
                
                is_pass = false; 
                break; 
            }
            offset += g_sz;
            match_count++;
        }
        
        if (match_count == 0 && is_pass) {
            std::cerr << "    [FAIL] " << name << ": No messages were verified.\n";
            is_pass = false;
        }
        
        if (is_pass) {
            std::cout << "    [PASS] " << name << ": Verified " << match_count << " msgs (" << g_path << ")\n";
        }

        return is_pass;
    };

    // --- deserialize path ---
    {
        auto tbl = std::make_shared<std::vector<FieldEntry>>();
        if (build_table_func) build_table_func(*tbl);   // unfolded: offsets, not close levels
        auto kinds = std::make_shared<protoxl::ScatterTable>();
        auto dst = std::make_shared<RawT*>(nullptr);

        wd.scatter_init = [=]() {
            kinds->build(*tbl, sizeof(RawT));
            if (!*dst) *dst = new RawT();
        };
        auto plan = std::make_shared<protoxl::ShapePlan>();
        wd.scatter_preshape = [=](const u8* pdir, size_t n_slots, std::string& err) -> bool {
            if (!*dst) { err = "scatter_init not called"; return false; }
            plan->observe(pdir, n_slots, *kinds);
            plan->apply(*dst, *kinds);
            return true;
        };
        wd.scatter_exec = [=](const u8* pdir, size_t n_slots, const u8* wire,
                              size_t wire_len, std::string& err) -> bool {
            if (!*dst) { err = "scatter_init not called"; return false; }
            protoxl::ScatterStats st;
            return protoxl::runtime_scatter_pdir(pdir, n_slots, wire, wire_len,
                                                 *dst, *kinds, st, err);
        };
        wd.scatter_verify = [=](std::string& first_bad) -> int {
            if (!*dst) { first_bad = "no destination"; return 1; }
            const u8* a = reinterpret_cast<const u8*>(wd.raw_data);
            const u8* b = reinterpret_cast<const u8*>(*dst);
            int bad = 0;
            for (const auto& e : *tbl) {
                if (e.type == FT_SUBMSG_START || e.type == FT_SUBMSG_END ||
                    e.type == FT_REPEATED_SUBMSG) continue;
                if (!protoxl::field_equal(e, a, b)) {
                    if (!bad) first_bad = e.name;
                    ++bad;
                }
            }
            return bad;
        };
        wd.scatter_free = [=]() { if (*dst) { delete *dst; *dst = nullptr; } };
    }

    wd.saver = [=](const std::vector<u8, aligned_allocator<u8>>& global_buf, size_t region_offset, size_t region_size) {
        std::string out_path = "outputs/" + suite_name + "/output_" + name + ".bin";
        std::ofstream out(out_path, std::ios::binary);
        if(!out) { std::cerr << "[ERROR] Cannot open output path: " << out_path << "\n"; return; }
        
        const u8* fpga_data_ptr = global_buf.data() + region_offset;
        out.write((const char*)fpga_data_ptr, region_size);
        out.close();
    };

    return wd;
}
