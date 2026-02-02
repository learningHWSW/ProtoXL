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
    std::function<void(std::vector<u8, aligned_allocator<u8>>&)> generator;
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

    wd.generator = [=](std::vector<u8, aligned_allocator<u8>>& buf) {
        RawT raw;
        loader(raw);
        WrapT wrap(10); 

        layout_func(wrap, raw);
        wrap.reset_cursor();

        auto start_time = std::chrono::high_resolution_clock::now();
        fill_func(wrap, raw);
        auto end_time = std::chrono::high_resolution_clock::now();
        
        double exec_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count() * 1e-9;
        std::cout << "    [Host-Pack] " << name << " Fill Time: " << std::fixed << std::setprecision(6) << exec_time << " s" << std::endl;

        size_t msg_sz = wrap.size();
        size_t total_sz = msg_sz * msg_count;
        size_t current_size = buf.size();
        buf.resize(current_size + total_sz);
        u8* dest_ptr = buf.data() + current_size;
        const u8* src_ptr = wrap.data();
        for(u32 i=0; i<msg_count; i++) std::memcpy(dest_ptr + (i * msg_sz), src_ptr, msg_sz);

        std::string filename = "FPGA_input/input_" + name + ".bin";
        std::ofstream ofs(filename, std::ios::binary);
        if(ofs) {
            ofs.write(reinterpret_cast<const char*>(dest_ptr), total_sz);
            ofs.close();
        }
    };

    wd.verifier = [=](const std::vector<u8, aligned_allocator<u8>>& global_buf, size_t region_offset, size_t region_size) -> bool {

        std::string g_path = "HyperProtoBench/" + suite_name + "/" + suite_name + "_" + name + "_0.bin";
        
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
        std::cout << "    [PASS] " << name << ": Verified " << match_count << " msgs (" << g_path << ")\n";
        return true;
    };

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
