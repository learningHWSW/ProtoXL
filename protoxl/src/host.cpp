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
#include <thread>
#include <atomic>
#include <immintrin.h>

// Include modularized headers
#include "workload.h"
#include "benchmark_registry.h"
#include "serialize.h"
#include "scenario_loader.h"

// ====================================================================================
// Hardware & Software Configuration Settings
// ====================================================================================
#define NUM_PES 8
#define ALIGNMENT 16      

// DMA Alignment and Buffer Sizes
const size_t DMA_ALIGNMENT = 4096;
const size_t MAX_BUFFER_SIZE = 128 * 1024 * 1024;
const size_t BLK_SIZE_LOG = 14; 

// Default number of iterations
u32 num_iterations = 2; 

const size_t PAGE_SIZE_2MB = 2 * 1024 * 1024; 
const size_t BLOCK_SIZE = 1 << BLK_SIZE_LOG;  

// ====================================================================================
// CXL Hardware Parameters & Transfer Time Calculation
// ====================================================================================
struct CXLParams {
    std::string version;
    double effective_bw_gbps;
    double polling_ns;
    double l_acc_ns;
    double l_ats_ns;
};

const CXLParams cxl20 = {"CXL 2.0", 53.4,  500.0, 700.0, 1000.0};
const CXLParams cxl30 = {"CXL 3.0", 101.9, 500.0, 700.0, 1000.0};
const CXLParams cxl40 = {"CXL 4.0", 195.5, 500.0, 675.0, 1000.0};

double calc_cxl_transfer_ms(size_t total_bytes, size_t max_bytes_among_pes, const CXLParams& cxl) {
    if (total_bytes == 0) return 0.0;
    size_t num_blocks = (total_bytes + BLOCK_SIZE - 1) / BLOCK_SIZE;
    double block_overhead_ns = num_blocks * ((cxl.polling_ns / 2.0) + (2.0 * cxl.l_acc_ns));
    size_t num_pages = (max_bytes_among_pes + PAGE_SIZE_2MB - 1) / PAGE_SIZE_2MB;
    double ats_latency_ns = num_pages * cxl.l_ats_ns;
    size_t aligned_bytes = (total_bytes + 63) / 64 * 64;
    double transfer_ns = (double)aligned_bytes / cxl.effective_bw_gbps;
    double total_ns = block_overhead_ns + ats_latency_ns + transfer_ns;
    return total_ns / 1e6; 
}

// ====================================================================================
// Data Structures and Helper Functions
// ====================================================================================
struct JobRecord { 
    int original_idx; 
    size_t size; 
    size_t offset; 
};

struct PEContext {
    std::vector<int> job_indices;
    std::vector<JobRecord> records;
    std::vector<void*> wrappers;

    u8* in_ptr = nullptr;
    u8* out_ptr = nullptr;
    u8* ext_fifo_ptr = nullptr;
    volatile u8* flag_ptr = nullptr; 
    std::vector<u8*> allocated_job_bufs;

    
    size_t valid_size = 0; 
    u8* current_ptr = nullptr;
    size_t current_block_idx = 0;
};

size_t get_aligned_size(size_t size) { 
    return (size == 0) ? ALIGNMENT : (size + ALIGNMENT - 1) / ALIGNMENT * ALIGNMENT; 
}

double get_event_duration_ms(const cl::Event& event) {
    cl_ulong start, end;
    event.getProfilingInfo(CL_PROFILING_COMMAND_START, &start);
    event.getProfilingInfo(CL_PROFILING_COMMAND_END, &end);
    return (double)(end - start) * 1e-6;
}

size_t get_file_size(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    return file ? (size_t)file.tellg() : 0;
}

// Execution Modes (OVERLAP removed, changed to SEQUENTIAL)
enum ExecMode { MODE_SEQUENTIAL, MODE_PIR_ONLY};

double populate_pir_overlapped(std::vector<PEContext>& pe_ctx, const std::vector<Workload>& active_workloads, 
                               ScenarioLoader& loader, ExecMode mode, bool is_last_iter) {
    auto t_start = std::chrono::high_resolution_clock::now();

    #pragma omp parallel num_threads(NUM_PES)
    {
        int p = omp_get_thread_num();
        auto& ctx = pe_ctx[p]; 

        u8* base_ptr = ctx.in_ptr;
        u8* current_ptr = ctx.current_ptr; 
        size_t current_block_idx = ctx.current_block_idx;

        for(size_t i = 0; i < ctx.job_indices.size(); ++i) {
            int idx = ctx.job_indices[i];
            void* raw_ptr = loader.get_data_ptr(active_workloads[idx].name);
            void* w = ctx.wrappers[i];
            
            // Allocate new buffer per iteration as requested
            u8* job_buf = nullptr;
            if (posix_memalign((void**)&job_buf, DMA_ALIGNMENT, MAX_BUFFER_SIZE) != 0) exit(EXIT_FAILURE);
            ctx.allocated_job_bufs.push_back(job_buf);

            size_t start_offset = current_ptr - base_ptr;

            while (ctx.flag_ptr[current_block_idx] != 0) {
                std::this_thread::yield();
            }

            // Generate PIR in isolated job buffer
            u8* job_current_ptr = job_buf;
            size_t dummy_block_idx = 0;
            std::vector<u8> dummy_flags((MAX_BUFFER_SIZE / BLOCK_SIZE) + 1, 0);

            active_workloads[idx].exec_fill(w, raw_ptr, job_current_ptr, job_buf, (volatile u8*)dummy_flags.data(), dummy_block_idx); 

            size_t msg_size = job_current_ptr - job_buf;
            size_t align_pad = get_aligned_size(msg_size) - msg_size;
            
            // Chunk-by-chunk memcpy to overlap with FPGA
            size_t bytes_to_copy = msg_size;
            u8* src = job_buf;
            u8* dst = current_ptr;

            while (bytes_to_copy > 0) {
                size_t offset_in_block = (dst - base_ptr) % BLOCK_SIZE;
                size_t chunk_size = std::min(bytes_to_copy, BLOCK_SIZE - offset_in_block);
                
                std::memcpy(dst, src, chunk_size);
                dst += chunk_size;
                src += chunk_size;
                bytes_to_copy -= chunk_size;

                if (((dst - base_ptr) % BLOCK_SIZE) == 0) {
                    std::atomic_thread_fence(std::memory_order_release);
                    _mm_sfence();
                    ctx.flag_ptr[current_block_idx] = 1;
                    current_block_idx++;
                    while (ctx.flag_ptr[current_block_idx] != 0) {
                        std::this_thread::yield();
                    }
                }
            }
            
            // Add alignment padding
            std::memset(dst, 0, align_pad);
            dst += align_pad;
            current_ptr = dst;
            
            if (ctx.records.size() < ctx.job_indices.size()) {
                ctx.records.push_back({idx, msg_size, start_offset});
            }

			//std::atomic_thread_fence(std::memory_order_release);
			_mm_sfence();
            
            size_t filled_blocks = (current_ptr - base_ptr) / BLOCK_SIZE;
            while(current_block_idx < filled_blocks) {
                ctx.flag_ptr[current_block_idx] = 1;
                current_block_idx++;
            }
        }
        
       
        ctx.valid_size = current_ptr - base_ptr; 
        size_t bytes_in_current_block = ctx.valid_size % BLOCK_SIZE;
        
        if (bytes_in_current_block > 0) {
            size_t pad_to_block = BLOCK_SIZE - bytes_in_current_block;
            
            
            while (ctx.flag_ptr[current_block_idx] != 0) { std::this_thread::yield(); }
            
            std::memset(current_ptr, 0, pad_to_block);
            current_ptr += pad_to_block;
            ctx.valid_size = current_ptr - base_ptr;
            
            ctx.flag_ptr[current_block_idx] = 1; 
            current_block_idx++;
        }
        
        if (is_last_iter) {
            while (ctx.flag_ptr[current_block_idx] != 0) { std::this_thread::yield(); }
            ctx.flag_ptr[current_block_idx] = 2;
        }

        ctx.current_ptr = current_ptr;
        ctx.current_block_idx = current_block_idx;
    }
    
    auto t_end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(t_end - t_start).count();
}


// ====================================================================================
// Main Function
// ====================================================================================
int main(int argc, char** argv) {
    omp_set_num_threads(NUM_PES);
    
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <xclbin> [benchmark_name] [mode(sequential|pir)]" << std::endl;
        return EXIT_FAILURE;
    }

    std::string xclbin = argv[1];
    std::string target_benchmark = (argc >= 3) ? argv[2] : "bench0";
    std::string mode_str = (argc >= 4) ? argv[3] : "sequential";
    
    ExecMode mode = MODE_SEQUENTIAL;
    if (mode_str == "pir") mode = MODE_PIR_ONLY;

    std::cout << ">> Target Benchmark Suite: " << target_benchmark << " | Mode: " << mode_str << " | Iters: " << num_iterations << std::endl;

    mkdir("FPGA_input", 0777);
    mkdir("FPGA_output", 0777);
    std::string output_subdir = "FPGA_output/" + target_benchmark;
    mkdir(output_subdir.c_str(), 0777);

    // 1. Workload Registration
    std::vector<Workload> active_workloads;
    if (target_benchmark == "bench0")        register_bench0(active_workloads);
    else if (target_benchmark == "bench1")       register_bench1(active_workloads);
    else if (target_benchmark == "bench2")       register_bench2(active_workloads);
    else if (target_benchmark == "bench3")       register_bench3(active_workloads);
    else if (target_benchmark == "bench4")       register_bench4(active_workloads);
    else if (target_benchmark == "bench5")       register_bench5(active_workloads);
    else if (target_benchmark == "gnutella")    register_gnutella(active_workloads);
    else if (target_benchmark == "lobster")      register_lobster(active_workloads);
    else if (target_benchmark == "tinystories") register_tinystories(active_workloads);
    else if (target_benchmark == "stackoverflow")    register_stackoverflow(active_workloads);
    else if (target_benchmark == "legal")      register_legal(active_workloads);
    else if (target_benchmark == "web") register_web(active_workloads);
    else {
        std::cerr << "Error: Unknown benchmark suite '" << target_benchmark << "'" << std::endl;
        return 1;
    }

    static ScenarioLoader loader;
    loader.load_parallel();

    // Job Partitioning
    std::vector<PEContext> pe_ctx(NUM_PES);
    for(size_t i = 0; i < active_workloads.size(); ++i) {
        pe_ctx[i % NUM_PES].job_indices.push_back(i);
    }
    size_t ext_fifo_bytes = EXT_FIFO_SIZE * 64;
    
    // 2. OpenCL Setup
    cl_int err;
    auto devices = xcl::get_xil_devices();
    if(devices.empty()) { return EXIT_FAILURE; }

    cl::Device target_device;
    for (const auto& d : devices) {
        if (d.getInfo<CL_DEVICE_NAME>().find("u55c") != std::string::npos) {
            target_device = d; break;
        }
    } 
    
    cl::Context context(target_device, nullptr, nullptr, nullptr, &err);
    cl::CommandQueue q(context, target_device, CL_QUEUE_PROFILING_ENABLE, &err);
    auto fileBuf = xcl::read_binary_file(xclbin);
    cl::Program::Binaries bins{{fileBuf.data(), fileBuf.size()}};
    cl::Program program(context, {target_device}, bins, nullptr, &err);
    cl::Kernel krnl(program, "protoxl", &err);

    std::vector<cl::Buffer> cl_in_bufs(NUM_PES), cl_out_bufs(NUM_PES), cl_ext_bufs(NUM_PES), cl_flag_bufs(NUM_PES);
    size_t flag_buf_size = (((MAX_BUFFER_SIZE / BLOCK_SIZE) + 1 + 63) / 64) * 64;

    for(int p = 0; p < NUM_PES; p++) {
        auto& ctx = pe_ctx[p];
        
        // Input buffer
        cl_mem_ext_ptr_t in_ext = {0}; in_ext.param = krnl.get(); in_ext.flags = XCL_MEM_EXT_HOST_ONLY;
        cl_in_bufs[p] = cl::Buffer(context, CL_MEM_READ_ONLY | CL_MEM_EXT_PTR_XILINX, MAX_BUFFER_SIZE, &in_ext, &err);
        ctx.in_ptr = (u8*)q.enqueueMapBuffer(cl_in_bufs[p], CL_TRUE, CL_MAP_WRITE, 0, MAX_BUFFER_SIZE, nullptr, nullptr, &err);
        
        // Flag buffer
        cl_mem_ext_ptr_t flag_ext = {0}; flag_ext.param = krnl.get(); flag_ext.flags = XCL_MEM_EXT_HOST_ONLY;
        cl_flag_bufs[p] = cl::Buffer(context, CL_MEM_READ_WRITE | CL_MEM_EXT_PTR_XILINX, flag_buf_size, &flag_ext, &err);
        ctx.flag_ptr = (volatile u8*)q.enqueueMapBuffer(cl_flag_bufs[p], CL_TRUE, CL_MAP_READ | CL_MAP_WRITE, 0, flag_buf_size, nullptr, nullptr, &err);
        
        std::memset((void*)ctx.flag_ptr, 0, flag_buf_size);

        ctx.current_ptr = ctx.in_ptr;
        ctx.current_block_idx = 0;

        if (posix_memalign((void**)&ctx.out_ptr, DMA_ALIGNMENT, MAX_BUFFER_SIZE) != 0) exit(EXIT_FAILURE);
        if (posix_memalign((void**)&ctx.ext_fifo_ptr, DMA_ALIGNMENT, ext_fifo_bytes) != 0) exit(EXIT_FAILURE);

        cl_out_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY, MAX_BUFFER_SIZE, pe_ctx[p].out_ptr, &err);
        cl_ext_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_WRITE, ext_fifo_bytes, pe_ctx[p].ext_fifo_ptr, &err);
	  
	for(int idx : ctx.job_indices) {
            void* w = active_workloads[idx].create_wrapper();
            active_workloads[idx].exec_reserve(w);
            ctx.wrappers.push_back(w);
        }
    }

    // Set Kernel Arguments
    for(int p = 0; p < NUM_PES; p++) {
        krnl.setArg(p*5 + 0, cl_in_bufs[p]);  
        krnl.setArg(p*5 + 1, cl_out_bufs[p]); 
        krnl.setArg(p*5 + 2, cl_ext_bufs[p]); 
        krnl.setArg(p*5 + 3, cl_ext_bufs[p]); 
        krnl.setArg(p*5 + 4, cl_flag_bufs[p]); 
    }
    
    krnl.setArg(NUM_PES * 5, (u32)BLK_SIZE_LOG);
    krnl.setArg(NUM_PES * 5 + 1, num_iterations);
    


    std::vector<cl::Memory> initial_objs;
    for(int p = 0; p < NUM_PES; p++) {
        initial_objs.push_back(cl_out_bufs[p]);
        initial_objs.push_back(cl_ext_bufs[p]);
    }
    q.enqueueMigrateMemObjects(initial_objs, CL_MIGRATE_MEM_OBJECT_CONTENT_UNDEFINED);
    q.finish();

    // -----------------------------------------------------
    // 3. Execution (Sequential Iterations)
    // -----------------------------------------------------
    double total_fill_ms = 0.0, total_krnl_ms = 0.0, total_e2e_ms = 0.0;
    cl::Event ev_krnl;

    std::cout << "[Host] Running Overlapped Mode (Producer-Consumer)...\n";

    std::chrono::high_resolution_clock::time_point t_start = std::chrono::high_resolution_clock::now();

    q.enqueueTask(krnl, nullptr, &ev_krnl);

    for (u32 iter = 0; iter < num_iterations; iter++) {
        bool is_last_iter = (iter == num_iterations - 1);
        total_fill_ms += populate_pir_overlapped(pe_ctx, active_workloads, loader, mode, is_last_iter);
    }

    q.finish(); 

    total_krnl_ms = get_event_duration_ms(ev_krnl);
    std::chrono::high_resolution_clock::time_point t_end = std::chrono::high_resolution_clock::now();
    total_e2e_ms = std::chrono::duration<double, std::milli>(t_end - t_start).count();

    // -----------------------------------------------------
    // 4. Verification & Reporting
    // -----------------------------------------------------
    if (mode == MODE_SEQUENTIAL) {
        std::cout << "[Host] Migrating results back to Host...\n";
        std::vector<cl::Memory> out_objs(cl_out_bufs.begin(), cl_out_bufs.end());
        q.enqueueMigrateMemObjects(out_objs, CL_MIGRATE_MEM_OBJECT_HOST);
        q.finish();
        
        std::cout << "\n[Host] Verifying results...\n";
        bool global_pass = true;
        std::string base_path = "Golden_Reference/" + target_benchmark + "/";
        
        size_t total_input_bytes = 0;
        size_t total_output_bytes = 0;

        for(int p = 0; p < NUM_PES; p++) {
            size_t current_out_offset = 16;
            for(const auto& record : pe_ctx[p].records) {
                std::string name = active_workloads[record.original_idx].name;
                std::string golden_filename = base_path + target_benchmark + "_" + name + "_0.bin";
                size_t actual_golden_size = get_file_size(golden_filename);
                if(actual_golden_size == 0) actual_golden_size = record.size * 2;

                // Byte -> MB
                double input_mb = record.size / (1024.0 * 1024.0);
                double output_mb = actual_golden_size / (1024.0 * 1024.0);

                std::cout << "[PE " << p << "] Workload: " << std::left << std::setw(20) << name 
                          << " | Input Size: " << std::fixed << std::setprecision(2) << std::setw(8) << input_mb << " MB"
                          << " | Output Size: " << std::fixed << std::setprecision(2) << std::setw(8) << output_mb << " MB\n";

                // 총합 누적
                total_input_bytes += record.size;
                total_output_bytes += actual_golden_size;

                std::vector<u8, aligned_allocator<u8>> result_slice;
                u8* start_ptr = pe_ctx[p].out_ptr + current_out_offset;
                result_slice.assign(start_ptr, start_ptr + actual_golden_size);

                if(!active_workloads[record.original_idx].verifier(result_slice, 0, actual_golden_size)) {
                    global_pass = false;
                }
                current_out_offset += actual_golden_size;
            }
        }
    
        double total_input_mb = total_input_bytes / (1024.0 * 1024.0);
        double total_output_mb = total_output_bytes / (1024.0 * 1024.0);

        std::cout << "------------------------------------------------------\n";
        std::cout << "[Total] All PEs Combined " 
                  << "| Input Size: " << std::fixed << std::setprecision(2) << std::setw(8) << total_input_mb << " MB "
                  << "| Output Size: " << std::fixed << std::setprecision(2) << std::setw(8) << total_output_mb << " MB\n";
        std::cout << "------------------------------------------------------\n";

        if (mode == MODE_SEQUENTIAL) {
            size_t max_valid_size = 0, total_valid_size = 0;
            for(int p = 0; p < NUM_PES; p++) {
                max_valid_size = std::max(max_valid_size, pe_ctx[p].valid_size);
                total_valid_size += pe_ctx[p].valid_size;
            }
            double cxl40_trans_ms = calc_cxl_transfer_ms(total_valid_size, max_valid_size, cxl40);
            
            // Calculate average times per iteration
            double avg_krnl_ms = total_krnl_ms / num_iterations;
            double avg_fill_ms = total_fill_ms / num_iterations; 
            double avg_e2e_ms = total_e2e_ms / num_iterations;
            double avg_valid_size = (double)total_valid_size / num_iterations;
            double throughput_cxl40_gbps = avg_valid_size / (avg_e2e_ms * 1000000.0);

            std::cout << "\n======================================================\n";
            std::cout << "                 Performance Summary                      \n";
            std::cout << std::left << std::setw(30) << "Total Input Size" << ": " << std::fixed << std::setprecision(2) << total_input_mb << " MB\n";
            std::cout << std::left << std::setw(30) << "Total Output Size" << ": " << std::fixed << std::setprecision(2) << total_output_mb << " MB\n";
            std::cout << std::left << std::setw(30) << "True End-to-End Latency (Avg): " << avg_e2e_ms << " ms\n";
            std::cout << std::left << std::setw(30) << "PIR Population Time (Avg)" << ": " << avg_fill_ms << " ms\n";
            //std::cout << std::left << std::setw(30) << "PIR Transfer Time (CXL 4.0)" << ": " <<  cxl40_trans_ms << " ms\n";
            std::cout << std::left << std::setw(30) << "Serialization Kernel (Avg)" << ": " << avg_krnl_ms << " ms\n";
            std::cout << std::left << std::setw(30) << "Sequential Throughput" << ": " << throughput_cxl40_gbps << " GB/s\n";
            std::cout << "======================================================\n";
        } else {
            std::cout << "\n======================================================\n";
            std::cout << " [Result] Pure Kernel Serialization Time (1 PE): " << total_krnl_ms / num_iterations << " ms (Avg)\n";
            std::cout << "======================================================\n";
        }

        if (global_pass) std::cout << "\n[TEST PASSED]\n";
        else std::cerr << "\n[TEST FAILED]\n";
    }

    // Memory Cleanup
    for(int p = 0; p < NUM_PES; p++) {
        for(size_t i = 0; i < pe_ctx[p].job_indices.size(); ++i) {
            active_workloads[pe_ctx[p].job_indices[i]].delete_wrapper(pe_ctx[p].wrappers[i]);
        }
        for(u8* buf : pe_ctx[p].allocated_job_bufs) {
            free(buf);
        }
        if(pe_ctx[p].out_ptr) free(pe_ctx[p].out_ptr);
        if(pe_ctx[p].ext_fifo_ptr) free(pe_ctx[p].ext_fifo_ptr);
    }
    return 0;
}
