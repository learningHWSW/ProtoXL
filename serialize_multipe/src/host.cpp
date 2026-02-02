#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <functional>
#include <cstdlib> 
#include <iomanip> // std::setw
#include "xcl2.hpp"
#include <memory>
#include <fstream>
#include <chrono>
#include <string>

// [Added] Headers for directory creation
#include <sys/stat.h>
#include <sys/types.h>

// Include headers for all message types
#include "serialize.h"
#include "benchmark_data.h"
#include "fpga_wrappers.h"
#include "scenario_loader.h"

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;

// =========================================================
// Configuration
// =========================================================
#define NUM_PES 8         
#define OUT_VEC_W 16           
const std::string target_platform = "u55c";
//const std::string target_platform = "u250";

// =========================================================
// Helper Functions
// =========================================================

double get_event_duration_ms(const cl::Event& event) {
    cl_ulong start, end;
    event.getProfilingInfo(CL_PROFILING_COMMAND_START, &start);
    event.getProfilingInfo(CL_PROFILING_COMMAND_END, &end);
    return (double)(end - start) * 1e-6; // ns -> ms
}

// =========================================================
// Workload Descriptor
// =========================================================
struct Workload {
    std::string name;
    std::function<void(std::vector<u8, aligned_allocator<u8>>&)> generator;
    std::function<bool(const std::vector<u8, aligned_allocator<u8>>&, size_t, size_t)> verifier;
    std::function<void(const std::vector<u8, aligned_allocator<u8>>&, size_t)> saver;
};

template <typename RawT, typename WrapT>
Workload create_workload(
    std::string name,
    u32 msg_count, 
    void (*loader)(RawT&),
    void (*setter)(WrapT&, const RawT&)
) {
    Workload wd;
    wd.name = name;

    wd.generator = [=](std::vector<u8, aligned_allocator<u8>>& buf) {
        RawT raw;
        loader(raw);
        WrapT wrap(10);
        setter(wrap, raw);

        size_t msg_sz = wrap.size();
        size_t total_sz = msg_sz * msg_count;
        
        size_t current_size = buf.size();
        buf.resize(current_size + total_sz);
        
        u8* dest_ptr = buf.data() + current_size;
        const u8* src_ptr = wrap.data();
        
        for(u32 i=0; i<msg_count; i++) {
            std::memcpy(dest_ptr + (i * msg_sz), src_ptr, msg_sz);
        }

        std::string filename = "FPGA_input/input_" + name + ".bin";
        std::ofstream ofs(filename, std::ios::binary);
        if(ofs) {
            ofs.write(reinterpret_cast<const char*>(dest_ptr), total_sz);
            ofs.close();
        }
    };

    wd.verifier = [=](const std::vector<u8, aligned_allocator<u8>>& global_buf, size_t region_offset, size_t region_size) -> bool {
        std::string g_path = "HyperProtoBench/bench0/bench0_" + name + "_0.bin";
        std::ifstream f(g_path, std::ios::binary | std::ios::ate);
        if(!f) { std::cerr << "    [WARN] Golden missing: " << name << "\n"; return false; }
        
        size_t g_sz = f.tellg(); 
        std::vector<u8> g_data(g_sz);
        f.seekg(0);
        f.read((char*)g_data.data(), g_sz);

        const u8* fpga_data_ptr = global_buf.data() + region_offset + 16; // Skip Header
        size_t valid_bytes = region_size - 16; 

        size_t offset = 0;
        int match_count = 0;
        
        while(offset + g_sz <= valid_bytes) {
            if(std::memcmp(fpga_data_ptr + offset, g_data.data(), g_sz) != 0) {
                // Fail
                return false;
            }
            offset += g_sz;
            match_count++;
            if(match_count >= (int)msg_count) break;
        }
        std::cout << "    [PASS] " << name << ": Verified " << match_count << " msgs.\n";
        return true;
    };

    wd.saver = [=](const std::vector<u8, aligned_allocator<u8>>& global_buf, size_t region_offset) {
        std::string g_path = "HyperProtoBench/bench0/bench0_" + name + "_0.bin";
        std::ifstream f(g_path, std::ios::binary | std::ios::ate);
        
        size_t save_size = 0;
        if(f) {
            size_t single_msg_size = f.tellg();
            save_size = single_msg_size * msg_count;
            f.close();
        } else {
            save_size = 16384; 
        }

        const u8* region_base = global_buf.data() + region_offset + 16; // Skip Header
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

int main(int argc, char** argv) {
    if (argc != 2) return EXIT_FAILURE;
    std::string xclbin = argv[1];

    mkdir("FPGA_input", 0777);
    mkdir("FPGA_output", 0777);

    std::vector<Workload> all_workloads;
    all_workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>("M1", 1, Load_M1_Set_F1, run_setters_M1));
    all_workloads.push_back(create_workload<RawData_M10, FPGA_Friendly_M10>("M10", 1, Load_M10_Set_F1, run_setters_M10));
    all_workloads.push_back(create_workload<RawData_M15, FPGA_Friendly_M15>("M15", 1, Load_M15_Set_F1, run_setters_M15));
    all_workloads.push_back(create_workload<RawData_M21, FPGA_Friendly_M21>("M21", 1, Load_M21_Set_F1, run_setters_M21));
    all_workloads.push_back(create_workload<RawData_M25, FPGA_Friendly_M25>("M25", 1, Load_M25_Set_F1, run_setters_M25));
    all_workloads.push_back(create_workload<RawData_M30, FPGA_Friendly_M30>("M30", 1, Load_M30_Set_F1, run_setters_M30));
    all_workloads.push_back(create_workload<RawData_M36, FPGA_Friendly_M36>("M36", 1, Load_M36_Set_F1, run_setters_M36));
    all_workloads.push_back(create_workload<RawData_M42, FPGA_Friendly_M42>("M42", 1, Load_M42_Set_F1, run_setters_M42));
    all_workloads.push_back(create_workload<RawData_M48, FPGA_Friendly_M48>("M48", 1, Load_M48_Set_F1, run_setters_M48));
    all_workloads.push_back(create_workload<RawData_M52, FPGA_Friendly_M52>("M52", 1, Load_M52_Set_F1, run_setters_M52));

    //cl_int err;
    //auto devices = xcl::get_xil_devices();
    //auto device = devices[1];
    cl_int err;
    auto devices = xcl::get_xil_devices();
    cl::Device device;
    bool found_device = false;

    std::cout << "Searching for Xilinx " << target_platform << " device..." << std::endl;

    for (size_t i = 0; i < devices.size(); i++) {
        std::string dev_name = devices[i].getInfo<CL_DEVICE_NAME>();
        std::cout << "  - Found Device[" << i << "]: " << dev_name << std::endl;

        if (dev_name.find(target_platform) != std::string::npos) {
            device = devices[i];
            found_device = true;
            std::cout << "    => Selected Device[" << i << "] (Target Match)" << std::endl;
            break;
        }
    }

    if (!found_device) {
        if (!devices.empty()) {
            device = devices[0];
            found_device = true;
            std::cout << "    => Warning: Target platform not found. Trying to use Device[0]." << std::endl;
        } else {
            std::cerr << "Error: No Xilinx devices found on the system!" << std::endl;
            return EXIT_FAILURE;
        }
    }
    cl::Context context(device, nullptr, nullptr, nullptr, &err);
    cl::CommandQueue q(context, device, CL_QUEUE_PROFILING_ENABLE, &err);
    auto fileBuf = xcl::read_binary_file(xclbin);
    cl::Program::Binaries bins{{fileBuf.data(), fileBuf.size()}};
    cl::Program program(context, {device}, bins, nullptr, &err);
    cl::Kernel krnl(program, "serialize_multipe", &err);
    if(err) { std::cerr << "Kernel Init Failed.\n"; return 1; }

    size_t processed_cnt = 0;
    int batch_id = 1;
    bool global_pass = true;

    // Buffer Containers
    std::vector<cl::Buffer> buf_ins(NUM_PES);
    std::vector<cl::Buffer> buf_outs(NUM_PES);
    struct Region { size_t start; size_t size; };

    while(processed_cnt < all_workloads.size()) {
        size_t current_batch_size = std::min((size_t)NUM_PES, all_workloads.size() - processed_cnt);
        
        std::cout << "\n==========================================================\n";
        std::cout << " Batch #" << batch_id << " (Workloads: " << current_batch_size << "/" << NUM_PES << " active)\n";
        std::cout << "==========================================================\n";

        // [A] Data Generation
        std::vector<u8, aligned_allocator<u8>> global_input_buffer;
        std::vector<Region> in_regions(NUM_PES);
        std::vector<u32> pe_num_fields(NUM_PES, 0);

        for(size_t p=0; p<NUM_PES; p++) {
            size_t curr_sz = global_input_buffer.size();
            size_t pad = (4096 - (curr_sz % 4096)) % 4096;
            if(pad > 0) global_input_buffer.resize(curr_sz + pad, 0);
            in_regions[p].start = global_input_buffer.size();

            if(p < current_batch_size) {
                int wl_idx = processed_cnt + p;
                all_workloads[wl_idx].generator(global_input_buffer);
                
                size_t raw_size = global_input_buffer.size() - in_regions[p].start;
                in_regions[p].size = raw_size;
                pe_num_fields[p] = (u32)((raw_size + 15) / 16); 
                
                std::cout << "  - PE" << p << ": " << all_workloads[wl_idx].name 
                          << " (" << raw_size << " bytes -> " << pe_num_fields[p] << " fields)\n";
            } else {
                global_input_buffer.resize(global_input_buffer.size() + 4096, 0);
                in_regions[p].size = 4096;
                pe_num_fields[p] = 0; 
            }
        }

        // [B] Output Alloc
        std::vector<Region> out_regions(NUM_PES);
        size_t total_out_alloc = 0;
        for(size_t p=0; p<NUM_PES; p++) {
            size_t pad = (4096 - (total_out_alloc % 4096)) % 4096;
            total_out_alloc += pad;
            out_regions[p].start = total_out_alloc;
            out_regions[p].size = std::max((size_t)4096, in_regions[p].size * 2);
            total_out_alloc += out_regions[p].size;
        }
        std::vector<u8, aligned_allocator<u8>> global_output_buffer(total_out_alloc, 0);

        // [C] Buffer Creation (Individual Buffers) & Vector Collection
        std::vector<cl::Memory> in_buf_vec;  
        std::vector<cl::Memory> out_buf_vec; 

        for(size_t p=0; p<NUM_PES; p++) {
            // Individual Buffers for Banking
            buf_ins[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_ONLY,
                                    in_regions[p].size, 
                                    global_input_buffer.data() + in_regions[p].start, &err);
            in_buf_vec.push_back(buf_ins[p]); // Add to Vector for Batch Transfer

            buf_outs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY,
                                     out_regions[p].size, 
                                     global_output_buffer.data() + out_regions[p].start, &err);
            out_buf_vec.push_back(buf_outs[p]); // Add to Vector for Batch Transfer

            krnl.setArg(p*2, buf_ins[p]);
            krnl.setArg(p*2+1, buf_outs[p]);
        }
        for(size_t p=0; p<NUM_PES; p++) krnl.setArg(NUM_PES*2 + p, pe_num_fields[p]);

        // [D] Execution (Fully Batched)
        std::cout << "  >> Launching Batch #" << batch_id << " (Full Batch Migration)...\n";
        
        // Single events for the entire batch transfer
        cl::Event batch_in_event;
        cl::Event kernel_event;
        cl::Event batch_out_event;

        // 1. Pre-allocate Output Buffers (Batch)
        //    Calls 1 PCIe transaction for 8 buffers overhead
        q.enqueueMigrateMemObjects(out_buf_vec, CL_MIGRATE_MEM_OBJECT_CONTENT_UNDEFINED);

        // 2. Input Transfer (Batch H2D)
        //    Calls 1 PCIe transaction logic for 8 buffers
        q.enqueueMigrateMemObjects(in_buf_vec, 0, nullptr, &batch_in_event);

        // 3. Kernel Execution
        std::vector<cl::Event> kernel_wait = {batch_in_event};
        q.enqueueTask(krnl, &kernel_wait, &kernel_event);

        // 4. Output Transfer (Batch D2H)
        //    Calls 1 PCIe transaction logic for 8 buffers
        std::vector<cl::Event> out_wait = {kernel_event};
        q.enqueueMigrateMemObjects(out_buf_vec, CL_MIGRATE_MEM_OBJECT_HOST, &out_wait, &batch_out_event);

        q.finish();

        // Profiling
        std::cout << "\n  [Profiling Result (Unit: ms) - Batch Mode]\n";
        std::cout << "  PE | Workload | Input(Batch) | Kernel(Exec) | Output(Batch) | Total\n";
        std::cout << "  ---|----------|--------------|--------------|---------------|------\n";

        double batch_in_time = get_event_duration_ms(batch_in_event);
        double kernel_time   = get_event_duration_ms(kernel_event);
        double batch_out_time = get_event_duration_ms(batch_out_event);
        double total_time    = batch_in_time + kernel_time + batch_out_time;

        for(size_t p=0; p<NUM_PES; p++) {
            if(p >= current_batch_size) break;
            int wl_idx = processed_cnt + p;
            std::cout << std::fixed << std::setprecision(3);
            // Input/Output times are identical for all PEs because it was a single batch command
            std::cout << "  " << p << "  | " << std::setw(8) << all_workloads[wl_idx].name << " | "
                      << std::setw(12) << batch_in_time << " | " 
                      << std::setw(12) << kernel_time << " | "
                      << std::setw(13) << batch_out_time << " | " 
                      << total_time << "\n";
        }
        std::cout << "\n";

        // [E] Verify & Save
        for(size_t p=0; p<current_batch_size; p++) {
            int wl_idx = processed_cnt + p;
            if(!all_workloads[wl_idx].verifier(global_output_buffer, out_regions[p].start, out_regions[p].size)) {
                global_pass = false;
            }
            all_workloads[wl_idx].saver(global_output_buffer, out_regions[p].start);
        }
        
        processed_cnt += current_batch_size;
        batch_id++;
    }

    std::cout << "\n==========================================================\n";
    if (global_pass) {
        std::cout << "  [TEST PASSED] All workloads matched golden files.\n";
        std::cout << "==========================================================\n";
        return 0;
    } else {
        std::cout << "  [TEST FAILED] Some workloads mismatch.\n";
        std::cout << "==========================================================\n";
        return 1;
    }
}
