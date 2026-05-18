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

struct Cursor {
	uint8_t* ptr;
	inline void write_16b(const void* src) {
		std::memcpy(ptr, src, 16);
		ptr += 16;
	}
};

struct Workload {
    std::string name;
    
    // [Modified] Removed single 'generator'. Split into discrete steps.
    
    // 1. Create Wrapper Object (Returns void* to abstract the type)
    std::function<void*()> create_wrapper;

	// 2. Untimed reserve
    std::function<void(void* wrapper)> exec_reserve;

    // 3. Execute Fill 
    std::function<void(void* wrapper, void* raw_data, u8*& output_ptr)> exec_fill;

    // 4. Delete Wrapper (Cleanup)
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
	std::function<void(WrapT&)> reserve_func,
    void (*fill_func)(Cursor&, WrapT&, const RawT&)
) {
    Workload wd;
    wd.name = name;

    // 1. Lambda: Create Wrapper
    wd.create_wrapper = []() -> void* {
		return new WrapT();
    };

	// 2. Call the manually defined hints (execute the lambda provided in the registry)
	wd.exec_reserve = [=](void* wrapper) {
        WrapT* w = static_cast<WrapT*>(wrapper);
        reserve_func(*w); 
    };

    // 3. Lambda: Execute Fill (Type Casting + Reset Cursor)
	wd.exec_fill = [=](void* wrapper, void* raw_data, u8*& output_ptr) {
        WrapT* w = static_cast<WrapT*>(wrapper);
        RawT* r = static_cast<RawT*>(raw_data);
		Cursor c { output_ptr };
        
		for(u32 i=0; i<msg_count; i++) {
            fill_func(c, *w, *r);
        }
		output_ptr = c.ptr; // Accumulate size by advancing pointer
    };

    // 4. Lambda: Delete Wrapper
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

    const u8* fpga_data_ptr = global_buf.data() + region_offset;
    size_t valid_bytes = region_size;

    if (valid_bytes < g_sz) {
        std::cerr << "    [FAIL] " << name << ": Output size too small.\n";
        return false;
    }

    if(std::memcmp(fpga_data_ptr, g_data.data(), g_sz) != 0) {
        for (size_t i = 0; i < g_sz; ++i) {
            if (fpga_data_ptr[i] != g_data[i]) {
                std::cerr << "    [FAIL] " << name << ": Mismatch starting at byte offset " << i << " !!!\n";
                std::cerr << "           Expected: 0x" << std::hex << (int)g_data[i]
                          << ", Got: 0x" << (int)fpga_data_ptr[i] << std::dec << "\n";
                break;
            }
        }
            return false;
    }

    std::cout << "    [PASS] " << name << ": Verified successfully (" << g_path << ")\n";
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
