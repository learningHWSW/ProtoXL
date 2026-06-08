#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <cstring>
#include "xcl2.hpp" 

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;

// [MODIFIED] Extend Cursor to support real-time flag signaling
struct Cursor {
    uint8_t* ptr;
    uint8_t* base_ptr;              // Base address of the PE's buffer
    volatile uint8_t* flag_ptr;     // Shared flag array mapped to FPGA
    size_t* current_block_idx_ptr;  // Pointer to track the current block index

    // Writes 16 bytes to memory and checks the 16KB boundary instantly
    inline void write_16b(const void* src) {
        std::memcpy(ptr, src, 16);
        ptr += 16;

        // [CORE LOGIC] Check if we crossed the 16KB boundary during population
        size_t filled_blocks = (ptr - base_ptr) / 16384; // BLOCK_SIZE = 16384
        while (*current_block_idx_ptr < filled_blocks) {
            // Instantly notify the FPGA that a 16KB block is ready!
            flag_ptr[*current_block_idx_ptr] = 1; 
            (*current_block_idx_ptr)++;
        }
    }
};

struct Workload {
    std::string name;
    
    std::function<void*()> create_wrapper;
    std::function<void(void* wrapper)> exec_reserve;
    std::function<void(void* wrapper, void* raw_data, u8*& output_ptr, u8* base_ptr, volatile u8* flag_ptr, size_t& current_block_idx)> exec_fill;
    std::function<void(void* wrapper)> delete_wrapper;
    std::function<bool(const std::vector<u8, aligned_allocator<u8>>&, size_t, size_t)> verifier;
    std::function<void(const std::vector<u8, aligned_allocator<u8>>&, size_t)> saver;
};

template <typename RawT, typename WrapT>
Workload create_workload(
    std::string suite_name,
    std::string name,
    u32 msg_count, 
    void (*loader)(RawT&),
    std::function<void(WrapT&)> reserve_func,
    void (*fill_func)(Cursor&, WrapT&, const RawT&)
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

    wd.exec_fill = [=](void* wrapper, void* raw_data, u8*& output_ptr, u8* base_ptr, volatile u8* flag_ptr, size_t& current_block_idx) {
        WrapT* w = static_cast<WrapT*>(wrapper);
        RawT* r = static_cast<RawT*>(raw_data);
        
        // Pass boundary tracking information to the Cursor
        Cursor c { output_ptr, base_ptr, flag_ptr, &current_block_idx };
        
        for(u32 i = 0; i < msg_count; i++) {
            fill_func(c, *w, *r);
        }
        output_ptr = c.ptr; 
    };

    wd.delete_wrapper = [](void* wrapper) {
        delete static_cast<WrapT*>(wrapper);
    };

    // --- Verifier Logic (Unchanged) ---
    wd.verifier = [=](const std::vector<u8, aligned_allocator<u8>>& global_buf, size_t region_offset, size_t region_size) -> bool {
        std::string g_path = "Golden_Reference/" + suite_name + "/" + suite_name + "_" + name + "_0.bin";
        std::ifstream f(g_path, std::ios::binary | std::ios::ate);
        if(!f) { 
             std::cerr << "    [WARN] Golden missing: " << g_path << "\n"; 
            return true; 
        }
        size_t g_sz = f.tellg(); 
        std::vector<u8> g_data(g_sz);
        f.seekg(0);
        f.read((char*)g_data.data(), g_sz);

        const u8* fpga_data_ptr = global_buf.data() + region_offset + 16; 
        size_t valid_bytes = region_size - 16; 

        size_t offset = 0;
        int match_count = 0;
        while(offset + g_sz <= valid_bytes) {
            if(std::memcmp(fpga_data_ptr + offset, g_data.data(), g_sz) != 0) return false;
            offset += g_sz;
            match_count++;
            if(match_count >= (int)msg_count) break;
        }
        std::cout << "    [PASS] " << name << ": Verified " <<  " msgs (" << g_path << ")\n";
        return true;
    };

    // --- Saver Logic (Unchanged) ---
    wd.saver = [=](const std::vector<u8, aligned_allocator<u8>>& global_buf, size_t region_offset) {
        size_t save_size = 16384; 
        const u8* region_base = global_buf.data() + region_offset + 16; 
        std::string filename = "FPGA_output/output_" + name + ".bin";
        std::ofstream ofs(filename, std::ios::binary);
        if(ofs) {
            const char* data_ptr = reinterpret_cast<const char*>(region_base);
            ofs.write(data_ptr, save_size);
            ofs.close();
        }
    };

    return wd;
}
