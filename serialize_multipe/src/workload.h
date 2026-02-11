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

struct Workload {
    std::string name;
    
    // [Modified] Removed single 'generator'. Split into discrete steps.
    
    // 1. Create Wrapper Object (Returns void* to abstract the type)
    std::function<void*()> create_wrapper;
    
    // 2. Execute Layout (Takes Wrapper and RawData pointers)
    std::function<void(void* wrapper, void* raw_data)> exec_layout;
    
    // 3. Execute Fill (Takes Wrapper and RawData pointers)
    std::function<void(void* wrapper, void* raw_data)> exec_fill;
    
    // 4. Extract Result Data (Serialization to flat buffer)
    std::function<std::vector<u8, aligned_allocator<u8>>(void* wrapper)> get_output;
    
    // 5. Delete Wrapper (Cleanup)
    std::function<void(void* wrapper)> delete_wrapper;

    // Existing Verifier and Saver
    std::function<bool(const std::vector<u8, aligned_allocator<u8>>&, size_t, size_t)> verifier;
    std::function<void(const std::vector<u8, aligned_allocator<u8>>&, size_t)> saver;
};

template <typename RawT, typename WrapT>
Workload create_workload(
    std::string suite_name,
    std::string name,
    u32 msg_count, 
    void (*loader)(RawT&),
    void (*layout_func)(WrapT&, const RawT&), 
    void (*fill_func)(WrapT&, const RawT&)
) {
    Workload wd;
    wd.name = name;

    // 1. Lambda: Create Wrapper
    wd.create_wrapper = []() -> void* {
        // Estimate initial size (e.g., 10 pages/blocks). Adjust if needed.
        return new WrapT(10); 
    };

    // 2. Lambda: Execute Layout (Type Casting)
    wd.exec_layout = [=](void* wrapper, void* raw_data) {
        WrapT* w = static_cast<WrapT*>(wrapper);
        RawT* r = static_cast<RawT*>(raw_data);
        layout_func(*w, *r);
    };

    // 3. Lambda: Execute Fill (Type Casting + Reset Cursor)
    wd.exec_fill = [=](void* wrapper, void* raw_data) {
        WrapT* w = static_cast<WrapT*>(wrapper);
        RawT* r = static_cast<RawT*>(raw_data);
        
        // [IMPORTANT] Reset the fill cursor before writing data
        // This assumes 'reset_cursor()' exists in the generated wrapper class.
        w->reset_cursor(); 
        fill_func(*w, *r);
    };

    // 4. Lambda: Extract Output
    wd.get_output = [=](void* wrapper) -> std::vector<u8, aligned_allocator<u8>> {
        WrapT* w = static_cast<WrapT*>(wrapper);
        size_t msg_sz = w->size();
        size_t total_sz = msg_sz * msg_count;
        
        std::vector<u8, aligned_allocator<u8>> output(total_sz);
        const u8* src_ptr = w->data();
        
        // Replicate the message 'msg_count' times (preserving original logic)
        for(u32 i=0; i<msg_count; i++) {
            std::memcpy(output.data() + (i * msg_sz), src_ptr, msg_sz);
        }
        return output;
    };

    // 5. Lambda: Delete Wrapper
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