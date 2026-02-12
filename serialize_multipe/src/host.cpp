#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <chrono> 
#include "xcl2.hpp"
#include <sys/stat.h>
#include <sys/types.h>
#include <numeric>
#include <omp.h> 
#include <cstdlib> 

// Include modularized headers
#include "workload.h"
#include "benchmark_registry.h"
#include "serialize.h"
#include "scenario_loader.h"

// Hardware Settings
#define NUM_PES 8             

// User required alignment
#define ALIGNMENT 16      

// DMA Alignment
const size_t DMA_ALIGNMENT = 4096;

// ------------------------------------------------------------------------------------
// Helper Functions & Structs
// ------------------------------------------------------------------------------------

struct JobRecord {
    int original_idx;
    size_t size;
    size_t offset;
};

// PE Context Struct to group related variables
struct PEContext {
    // Job Scheduling
    std::vector<int> job_indices;
    std::vector<JobRecord> records;

    // Buffers (Raw Pointers)
    u8* in_ptr = nullptr;
    u8* out_ptr = nullptr;
    
    // Buffer Stats
    size_t in_size = 0;
    size_t out_size = 0;
    size_t total_load = 0;

    // Timers
    double layout_ms = 0.0;
    double fill_ms = 0.0;
    double pack_ms = 0.0;
};

size_t get_aligned_size(size_t size) {
    if (size == 0) return ALIGNMENT;
    // Align to 16 bytes (User Constraint)
    return (size + ALIGNMENT - 1) / ALIGNMENT * ALIGNMENT;
}

double get_event_duration_ms(const cl::Event& event) {
    cl_ulong start, end;
    event.getProfilingInfo(CL_PROFILING_COMMAND_START, &start);
    event.getProfilingInfo(CL_PROFILING_COMMAND_END, &end);
    return (double)(end - start) * 1e-6;
}

size_t get_file_size(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file) return 0;
    return (size_t)file.tellg();
}

// ------------------------------------------------------------------------------------
// Main Function
// ------------------------------------------------------------------------------------

int main(int argc, char** argv) {
    
    omp_set_num_threads(NUM_PES);
    std::cout << "[Host] OpenMP Threads set to: " << NUM_PES << " (1 Thread per PE)" << std::endl;
    
    auto t_app_start = std::chrono::high_resolution_clock::now();

    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <xclbin> [benchmark_name]" << std::endl;
        return EXIT_FAILURE;
    }

    std::string xclbin = argv[1];
    std::string target_benchmark = (argc >= 3) ? argv[2] : "bench0";
    
    std::cout << ">> Target Benchmark Suite: " << target_benchmark << std::endl;

    // Create directories
    mkdir("FPGA_input", 0777);
    mkdir("FPGA_output", 0777);
    std::string input_subdir = "FPGA_input/" + target_benchmark;
    std::string output_subdir = "FPGA_output/" + target_benchmark;
    mkdir(input_subdir.c_str(), 0777);
    mkdir(output_subdir.c_str(), 0777);

    // -----------------------------------------------------
    // 1. Workload Registration
    // -----------------------------------------------------
    std::vector<Workload> active_workloads;
    if (target_benchmark == "bench0")       register_bench0(active_workloads);
    else if (target_benchmark == "bench1")       register_bench1(active_workloads);
    else if (target_benchmark == "bench2")       register_bench2(active_workloads);
    else if (target_benchmark == "bench3")       register_bench3(active_workloads);
    else if (target_benchmark == "bench4")       register_bench4(active_workloads);
    else if (target_benchmark == "bench5")       register_bench5(active_workloads);
    else if (target_benchmark == "gnutella")    register_gnutella(active_workloads);
    else if (target_benchmark == "lobster")      register_lobster(active_workloads);
    else if (target_benchmark == "tinystories") register_tinystories(active_workloads);
    else {
        std::cerr << "Error: Unknown benchmark suite '" << target_benchmark << "'" << std::endl;
        return 1;
    }

    if (active_workloads.empty()) {
        std::cerr << "Error: No workloads registered." << std::endl;
        return 1;
    }

    // -----------------------------------------------------
    // 2. Data Gen (Static Partitioning & Single-Pass)
    // -----------------------------------------------------
    std::cout << "\n[Host] Partitioning jobs and generating data..." << std::endl;

    static ScenarioLoader loader;
    loader.load_parallel();

    // Use Vector of Structs instead of separate vectors
    std::vector<PEContext> pe_ctx(NUM_PES);

    // [Step 1] Scheduling (Static Round Robin)
    auto t_sched_start = std::chrono::high_resolution_clock::now();
    
    for(size_t i = 0; i < active_workloads.size(); ++i) {
        pe_ctx[i % NUM_PES].job_indices.push_back(i);
    }
    
    auto t_sched_end = std::chrono::high_resolution_clock::now();
    double sched_ms = std::chrono::duration<double, std::milli>(t_sched_end - t_sched_start).count();


    // [Step 2] Parallel Generation & Packing
    #pragma omp parallel num_threads(NUM_PES)
    {
        int p = omp_get_thread_num();
        auto& ctx = pe_ctx[p]; // Access current PE context
        const auto& my_jobs = ctx.job_indices;
        
        // Pre-fetch raw pointers
        std::vector<void*> my_raw_ptrs;
        my_raw_ptrs.reserve(my_jobs.size());
        
        for(int idx : my_jobs) {
            my_raw_ptrs.push_back(loader.get_data_ptr(active_workloads[idx].name));
        }

        // Store Wrappers to reuse
        std::vector<void*> my_wrappers;
        my_wrappers.reserve(my_jobs.size());

        // --- Pass 1: Layout (Calculate Total Size) ---
        auto t_l_start = std::chrono::high_resolution_clock::now();
        
        size_t total_required_size = 0;
        std::vector<size_t> job_sizes;
        job_sizes.reserve(my_jobs.size());

        for(size_t i = 0; i < my_jobs.size(); ++i) {
            int idx = my_jobs[i];
            void* raw_ptr = my_raw_ptrs[i];
            
            void* w = active_workloads[idx].create_wrapper();
            active_workloads[idx].exec_layout(w, raw_ptr);
            
            auto temp_vec = active_workloads[idx].get_output(w); 
            size_t sz = temp_vec.size();
            active_workloads[idx].delete_wrapper(w);

            job_sizes.push_back(sz);
            total_required_size += get_aligned_size(sz);
        }
        
        auto t_l_end = std::chrono::high_resolution_clock::now();
        ctx.layout_ms = std::chrono::duration<double, std::milli>(t_l_end - t_l_start).count();

        // --- Allocation (Align to 4096 for XRT Zero-Copy) ---
        size_t final_alloc_size = total_required_size;
        size_t dma_alloc_size = (final_alloc_size + DMA_ALIGNMENT - 1) / DMA_ALIGNMENT * DMA_ALIGNMENT;
        if (dma_alloc_size == 0) dma_alloc_size = DMA_ALIGNMENT;

        if (posix_memalign((void**)&ctx.in_ptr, DMA_ALIGNMENT, dma_alloc_size) != 0) {
            std::cerr << "Aligned alloc failed for PE " << p << std::endl;
            exit(1);
        }
        ctx.in_size = final_alloc_size;
        ctx.total_load = total_required_size;

        // --- Output Buffer Allocation ---
        size_t out_req_size = std::max((size_t)(2 * 1024 * 1024), total_required_size * 10);
        out_req_size = get_aligned_size(out_req_size);
        
        size_t dma_out_alloc_size = (out_req_size + DMA_ALIGNMENT - 1) / DMA_ALIGNMENT * DMA_ALIGNMENT;
        if (posix_memalign((void**)&ctx.out_ptr, DMA_ALIGNMENT, dma_out_alloc_size) != 0) {
             std::cerr << "Aligned alloc failed for Output PE " << p << std::endl;
             exit(1);
        }
        ctx.out_size = out_req_size;

        // --- Pass 2: Fill & Pack ---
        size_t current_offset = 0;
        
        for(size_t i = 0; i < my_jobs.size(); ++i) {
            int idx = my_jobs[i];
            void* raw_ptr = my_raw_ptrs[i];
            size_t size = job_sizes[i];
            size_t aligned_sz = get_aligned_size(size);

            void* w = active_workloads[idx].create_wrapper();
            active_workloads[idx].exec_layout(w, raw_ptr); 

            auto t_f1 = std::chrono::high_resolution_clock::now();
            active_workloads[idx].exec_fill(w, raw_ptr);
            auto serialized_data = active_workloads[idx].get_output(w);
            auto t_f2 = std::chrono::high_resolution_clock::now();
            ctx.fill_ms += std::chrono::duration<double, std::milli>(t_f2 - t_f1).count();
            
            auto t_p1 = std::chrono::high_resolution_clock::now();
            memcpy(ctx.in_ptr + current_offset, serialized_data.data(), size);
            auto t_p2 = std::chrono::high_resolution_clock::now();
            ctx.pack_ms += std::chrono::duration<double, std::milli>(t_p2 - t_p1).count();
            
            active_workloads[idx].delete_wrapper(w);
            ctx.records.push_back({idx, size, current_offset});
            current_offset += aligned_sz;
        }
    }


 

    // Calculate Max stats using the struct
    double max_layout_ms = 0.0, max_fill_ms = 0.0, max_pack_ms = 0.0;
    for(const auto& p : pe_ctx) {
        max_layout_ms = std::max(max_layout_ms, p.layout_ms);
        max_fill_ms = std::max(max_fill_ms, p.fill_ms);
        max_pack_ms = std::max(max_pack_ms, p.pack_ms);
    }




    // -----------------------------------------------------
    // 3. OpenCL Setup & Execution
    // -----------------------------------------------------
    cl_int err;
    auto devices = xcl::get_xil_devices();
    if(devices.empty()) return 1;
    
    cl::Context context(devices[0], nullptr, nullptr, nullptr, &err);
    cl::CommandQueue q(context, devices[0], CL_QUEUE_PROFILING_ENABLE, &err);
    auto fileBuf = xcl::read_binary_file(xclbin);
    cl::Program::Binaries bins{{fileBuf.data(), fileBuf.size()}};
    cl::Program program(context, {devices[0]}, bins, nullptr, &err);
    cl::Kernel krnl(program, "serialize_multipe", &err);

    std::vector<cl::Buffer> cl_in_bufs(NUM_PES);
    std::vector<cl::Buffer> cl_out_bufs(NUM_PES);
    std::vector<cl::Buffer> cl_ext_bufs(NUM_PES);
  
    size_t ext_fifo_bytes = EXT_FIFO_SIZE * 64;
    int scalar_arg_offset = NUM_PES * 4; 

    for(int p=0; p<NUM_PES; p++) {
        
        cl_in_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_ONLY, pe_ctx[p].in_size, pe_ctx[p].in_ptr, &err);
                                   
        cl_out_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY, pe_ctx[p].out_size, pe_ctx[p].out_ptr, &err);
                                    
        cl_ext_bufs[p] = cl::Buffer(context, CL_MEM_READ_WRITE, ext_fifo_bytes, nullptr, &err);

        krnl.setArg(p*4 + 0, cl_in_bufs[p]);  
        krnl.setArg(p*4 + 1, cl_out_bufs[p]); 
        krnl.setArg(p*4 + 2, cl_ext_bufs[p]); 
        krnl.setArg(p*4 + 3, cl_ext_bufs[p]); 

        u32 num_fields = (u32)(pe_ctx[p].in_size / ALIGNMENT); // Logic uses 16
        krnl.setArg(scalar_arg_offset + p, num_fields);
    }

    std::cout << "\n[Host] Launching Kernel..." << std::endl;

    cl::Event ev_in, ev_krnl, ev_out;
    std::vector<cl::Memory> in_objs(cl_in_bufs.begin(), cl_in_bufs.end());
    std::vector<cl::Memory> out_objs(cl_out_bufs.begin(), cl_out_bufs.end());

    q.enqueueMigrateMemObjects(in_objs, 0, nullptr, &ev_in);
    std::vector<cl::Event> wait_krnl = {ev_in};
    q.enqueueTask(krnl, &wait_krnl, &ev_krnl);
    std::vector<cl::Event> wait_out = {ev_krnl};
    q.enqueueMigrateMemObjects(out_objs, CL_MIGRATE_MEM_OBJECT_HOST, &wait_out, &ev_out);
    q.finish();

    double t_h2d_ms = get_event_duration_ms(ev_in);
    double t_krnl_ms = get_event_duration_ms(ev_krnl);
    double t_d2h_ms = get_event_duration_ms(ev_out);

    // -----------------------------------------------------
    // 4. Verification
    // -----------------------------------------------------
    std::cout << "\n[Host] Verifying results..." << std::endl;
    bool global_pass = true;
    std::string base_path = "Golden_Reference/" + target_benchmark + "/";
    size_t total_serialized_size = 0; 
    
    // Accumulate total load from struct
    size_t total_input_load = 0;
    for(const auto& p : pe_ctx) total_input_load += p.total_load;

    for(int p=0; p<NUM_PES; p++) {
        for(const auto& record : pe_ctx[p].records) {
            std::string name = active_workloads[record.original_idx].name;
            std::string golden_filename = base_path + target_benchmark + "_" + name + "_0.bin";
            
            size_t actual_golden_size = get_file_size(golden_filename);
            if(actual_golden_size == 0) actual_golden_size = record.size * 2; 
            total_serialized_size += actual_golden_size;

            std::vector<u8, aligned_allocator<u8>> result_slice;
            u8* start_ptr = pe_ctx[p].out_ptr + record.offset; // Access Raw Pointer from context
            result_slice.assign(start_ptr, start_ptr + actual_golden_size);

            bool pass = active_workloads[record.original_idx].verifier(result_slice, 0, actual_golden_size);
            if(!pass) global_pass = false;

            std::string out_filename = "FPGA_output/" + target_benchmark + "/output_" + name + ".bin";
            std::ofstream out_file(out_filename, std::ios::binary);
            if(out_file) {
                out_file.write((char*)result_slice.data(), result_slice.size());
                out_file.close();
            }
        }
        // Cleanup Raw Pointers
        free(pe_ctx[p].in_ptr);
        free(pe_ctx[p].out_ptr);
    }

    auto t_app_end = std::chrono::high_resolution_clock::now();
    double t_app_ms = std::chrono::duration<double, std::milli>(t_app_end - t_app_start).count();

    // -----------------------------------------------------
    // Final Timing Report
    // -----------------------------------------------------
    std::cout << "\n======================================================\n";
    std::cout << "                 Performance Summary                      \n";
    std::cout << "======================================================\n";
    std::cout << std::left << std::setw(30) << "Scheduling Time" << ": " << sched_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Layout Time (Max)" << ": " << max_layout_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Fill Time (Max)" << ": " << max_fill_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Packing (Memcpy) Time (Max)" << ": " << max_pack_ms << " ms\n";
    std::cout << "------------------------------------------------------\n";
    std::cout << std::left << std::setw(30) << "Sum (Sched+Fill+Pack)" << ": " << sched_ms + max_fill_ms + max_pack_ms << " ms\n";
    std::cout << "------------------------------------------------------\n";
    std::cout << std::left << std::setw(30) << "Scheduling Mode" << ": " << "Static (Round Robin)" << "\n";
    std::cout << std::left << std::setw(30) << "PCIe In (H2D)" << ": " << t_h2d_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Kernel Execution" << ": " << t_krnl_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "PCIe Out (D2H)" << ": " << t_d2h_ms << " ms\n";
    std::cout << "------------------------------------------------------\n";
    std::cout << std::left << std::setw(30) << "Total Input Load" << ": " << total_input_load << " bytes\n";
    std::cout << std::left << std::setw(30) << "Total Serialized Size" << ": " << total_serialized_size << " bytes\n";
    std::cout << "------------------------------------------------------\n";
    std::cout << std::left << std::setw(30) << "Total Execution Time" << ": " << t_app_ms << " ms\n";
    std::cout << "======================================================\n";

    if (global_pass) {
        std::cout << "\n[TEST PASSED]\n";
        return 0;
    } else {
        std::cerr << "\n[TEST FAILED]\n";
        return 1;
    }
}