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
    FT_ENUM_PACKED,  // repeated enum (vector<EnumType>) → packed varint like int32
    // Repeated submessage: vector<StructT> where each element has typed sub-fields.
    // Used for lobster (add_all_rows + RawRowData[]) and tinystories (add_sequences).
    FT_REPEATED_SUBMSG
};

struct FieldEntry {
    size_t offset;      // byte offset of this field in the parent struct
    uint32_t header;    // PIR header word
    FieldType type;
    size_t count;
    std::string name;   // fully-qualified field name (e.g. "rows", "sequences")

    // ---- FT_REPEATED_SUBMSG extension ----
    // Pushes one default-constructed element to the vector at (base+offset),
    // then returns a raw pointer to that new element.
    // Set by build_table_* in runtime_parser.h for repeated-submessage fields.
    std::function<void*(void*)> add_element_fn;

    // Field table describing the element type at *relative* offsets (base = 0).
    // Populated by build_table_<SubType> when building the parent table.
    std::vector<FieldEntry> sub_fields;

    FieldEntry() = default;
    FieldEntry(size_t off, uint32_t hdr, FieldType t, size_t cnt, std::string n)
        : offset(off), header(hdr), type(t), count(cnt), name(std::move(n)) {}
};

#define OFFSET_OF(type, field) ((size_t)(&((type*)0)->field))

/*
 * PIR population passes.
 * ----------------------
 * Every 16-byte PIR slot splits into a header lane (bytes 0..7, schema-derived:
 * field id, submessage markers, string/packed lengths) and a payload lane
 * (bytes 8..15, or the byte stream of a string / packed array).
 * The header lane is identical on every iteration, so it is written once up
 * front (PIR_PASS_HEADER) and the timed population only touches the payload
 * lane (PIR_PASS_DATA). PIR_PASS_ALL keeps the original single-pass behaviour.
 */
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
    PirPass pass;                   // which lanes this traversal writes

    Cursor(uint8_t* p, uint8_t* b, PirPass ps = PIR_PASS_ALL)
        : ptr(p), base_ptr(b), pass(ps) {}
};

inline bool pir_write_header(const Cursor& c) { return c.pass != PIR_PASS_DATA; }
inline bool pir_write_data(const Cursor& c)   { return c.pass != PIR_PASS_HEADER; }

/*
 * Advances the cursor and, on crossing a block boundary, publishes the sync
 * flag and skips to the next block. The pointer walk is data-independent, so
 * both passes traverse the identical layout; only the header pass suppresses
 * the flag write, since the FPGA must not see a block marked valid before its
 * payload has been filled.
 */
inline void pir_advance(Cursor& c, size_t bytes) {
    c.ptr += bytes;
    if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
        size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
        if (pir_write_data(c)) {
            publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
        }
        c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE; // skip to next block
    }
}

inline void copy_with_flags(Cursor& c, const void* src, size_t len) {
    bool write = pir_write_data(c);
    size_t remaining = len;
    const uint8_t* src_ptr = static_cast<const uint8_t*>(src);
    while (remaining > 0) {
        size_t current_offset = (c.ptr - c.base_ptr) & (BLOCK_SIZE - 1); // offset within block
        size_t space_in_block = FLAG_OFFSET - current_offset;
        size_t to_copy = std::min(remaining, space_in_block);

        if (to_copy > 0) {
            if (write) std::memcpy(c.ptr, src_ptr, to_copy);
            c.ptr += to_copy;
            src_ptr += to_copy;
            remaining -= to_copy;
        }

        if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
            size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
            if (write) publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1); // write flag
            c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE; // skip to next block
        }
    }
}

struct Workload {
    std::string name;
    void* raw_data;
    
    std::function<void*()> create_wrapper;
    std::function<void(void* wrapper)> exec_reserve;
    std::function<void(void* wrapper, void* raw_data, u8*& output_ptr, u8* base_ptr, PirPass pass)> exec_fill;
    std::function<void(void* wrapper)> delete_wrapper;
    std::function<bool(const std::vector<u8, aligned_allocator<u8>>&, size_t, size_t)> verifier;
    std::function<void(const std::vector<u8, aligned_allocator<u8>>&, size_t, size_t)> saver;
};

#include "runtime_populate.h"
#include <memory>

#include "runtime_inc_parser.h"

template <typename RawT, typename WrapT>
Workload create_workload(
    std::string suite_name,
    std::string name,
    u32 msg_count,
    std::string target_func,
    std::function<void(WrapT&)> reserve_func,
    void (*fill_func)(Cursor&, WrapT&, const RawT&),
    std::function<void(std::vector<FieldEntry>&)> build_table_func = nullptr,
    std::function<void(RawT&)> raw_loader_func = nullptr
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
    }

    RawT* r = new RawT();
    // Data population priority:
    //   1. raw_loader_func  — direct loader (e.g. scenario_loader.h Load_MXX_Set_F1)
    //      Used when benchmark data is a struct array that cannot be parsed from .inc generically.
    //   2. build_table_func — RuntimeIncParser reads the .inc file (e.g. gnutella packed arrays)
    //   3. neither          — fill_func populates RawT internally (bench0 etc.)
    if (raw_loader_func) {
        raw_loader_func(*r);
    } else if (build_table_func) {
        std::string inc_path = "../testbench/hw/" + suite_name + "/benchmark.inc";
        RuntimeIncParser::parse_and_set(inc_path, target_func, r, *table_ptr);
    }
    wd.raw_data = r;

    wd.exec_fill = [=](void* wrapper, void* raw_data, u8*& output_ptr, u8* base_ptr, PirPass pass) {
        WrapT* w = static_cast<WrapT*>(wrapper);
        RawT* r = static_cast<RawT*>(raw_data);

        Cursor c { output_ptr, base_ptr, pass };

        if (build_table_func) {
            for(u32 i = 0; i < msg_count; i++) {
                runtime_populate_pir(c, *table_ptr, r);
            }
        } else {
            // Hand-written fill path: not lane-aware, so it writes the full slot
            // on whichever pass it runs. Writes are idempotent, so correctness
            // holds; only the header/data split (and its speedup) is lost.
            for(u32 i = 0; i < msg_count; i++) {
                fill_func(c, *w, *r);
            }
        }
        output_ptr = c.ptr; 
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
