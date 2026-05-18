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
const size_t MAX_BUFFER_SIZE = 64 * 1024 * 1024;
const size_t BLK_SIZE_LOG = 14; // ex) 14 -> (1<<14) = 16KB
const u32 NUM_ITER = 100;

// ------------------------------------------------------------------------------------
// CXL Hardware Parameters & Calculation
// ------------------------------------------------------------------------------------
const size_t PAGE_SIZE_2MB = 2 * 1024 * 1024; // 2 MiB Page Size
const size_t BLOCK_SIZE = 1 << BLK_SIZE_LOG;  // 16 KB (14 -> 16384)

struct CXLParams {
    std::string version;
    double effective_bw_gbps;
    double polling_ns;
    double l_acc_ns;
    double l_ats_ns;
};

// CXL 2.0, 3.0, 4.0 parameter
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
    return total_ns / 1e6; // ns -> ms
}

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
    std::vector<int> job_indices;
    std::vector<JobRecord> records;
    std::vector<void*> wrappers;

    // Buffers (Raw Pointers)
    u8* in_ptr = nullptr;
    u8* out_ptr = nullptr;
    u8* ext_fifo_ptr = nullptr;
    volatile u8* flag_ptr = nullptr; // [NEW] Shared flag buffer for streaming status
    
    size_t valid_size = 0; 
    double fill_ms = 0.0; 
};

size_t get_aligned_size(size_t size) {
    if (size == 0) return ALIGNMENT;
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
    
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <xclbin> [benchmark_name]" << std::endl;
        return EXIT_FAILURE;
    }

    std::string xclbin = argv[1];
    std::string target_benchmark = (argc >= 3) ? argv[2] : "bench0";
    
    std::cout << ">> Target Benchmark Suite: " << target_benchmark << std::endl;

    mkdir("FPGA_input", 0777);
    mkdir("FPGA_output", 0777);
    std::string input_subdir = "FPGA_input/" + target_benchmark;
    std::string output_subdir = "FPGA_output/" + target_benchmark;
    mkdir(input_subdir.c_str(), 0777);
    mkdir(output_subdir.c_str(), 0777);

    // -----------------------------------------------------
    // 1. Workload Registration & Job Partitioning
    // -----------------------------------------------------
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

    std::cout << "\n[Host] Partitioning jobs..." << std::endl;
    static ScenarioLoader loader;
    loader.load_parallel();

    std::vector<PEContext> pe_ctx(NUM_PES);
    for(size_t i = 0; i < active_workloads.size(); ++i) {
        pe_ctx[i % NUM_PES].job_indices.push_back(i);
    }

    size_t ext_fifo_bytes = EXT_FIFO_SIZE * 64;
    
    // -----------------------------------------------------
    // 2. OpenCL Setup & Pre-allocation
    // -----------------------------------------------------
    std::cout << "\n[Host] Initializing XRT and Pre-allocating memory..." << std::endl;
    
    cl_int err;
    auto devices = xcl::get_xil_devices();
    if(devices.empty()) { return EXIT_FAILURE; }
    
    cl::Context context(devices[0], nullptr, nullptr, nullptr, &err);
    cl::CommandQueue q(context, devices[0], CL_QUEUE_PROFILING_ENABLE, &err);
    
    auto fileBuf = xcl::read_binary_file(xclbin);
    cl::Program::Binaries bins{{fileBuf.data(), fileBuf.size()}};
    cl::Program program(context, {devices[0]}, bins, nullptr, &err);
    cl::Kernel krnl(program, "serialize_multipe", &err);

    std::vector<cl::Buffer> cl_in_bufs(NUM_PES);
    std::vector<cl::Buffer> cl_out_bufs(NUM_PES);
    std::vector<cl::Buffer> cl_ext_bufs(NUM_PES);
    std::vector<cl::Buffer> cl_flag_bufs(NUM_PES);

    // Calculate maximum possible blocks and flag buffer size
    size_t total_blocks = MAX_BUFFER_SIZE / BLOCK_SIZE;
    size_t flag_buf_size = get_aligned_size(total_blocks + 1); // Extra padding

    for(int p = 0; p < NUM_PES; p++) {
        auto& ctx = pe_ctx[p];

        // 1. Input Buffer (Host-Only Memory for CXL)
        cl_mem_ext_ptr_t in_ext = {0};
        in_ext.param = krnl.get();
        in_ext.flags = XCL_MEM_EXT_HOST_ONLY;
        cl_in_bufs[p] = cl::Buffer(context, CL_MEM_READ_ONLY | CL_MEM_EXT_PTR_XILINX, MAX_BUFFER_SIZE, &in_ext, &err);
        ctx.in_ptr = (u8*)q.enqueueMapBuffer(cl_in_bufs[p], CL_TRUE, CL_MAP_WRITE, 0, MAX_BUFFER_SIZE, nullptr, nullptr, &err);
        std::memset(ctx.in_ptr, 0, MAX_BUFFER_SIZE);

        // 2. Flag Buffer (Host-Only Memory for Status Polling)
        cl_mem_ext_ptr_t flag_ext = {0};
        flag_ext.param = krnl.get();
        flag_ext.flags = XCL_MEM_EXT_HOST_ONLY;
        cl_flag_bufs[p] = cl::Buffer(context, CL_MEM_READ_WRITE | CL_MEM_EXT_PTR_XILINX, flag_buf_size, &flag_ext, &err);
        ctx.flag_ptr = (volatile u8*)q.enqueueMapBuffer(cl_flag_bufs[p], CL_TRUE, CL_MAP_WRITE, 0, flag_buf_size, nullptr, nullptr, &err);
        std::memset((void*)ctx.flag_ptr, 0, flag_buf_size);

        // 3. Output & Ext FIFO Allocation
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

    // -----------------------------------------------------
    // 3. Set Kernel Arguments & Launch (Non-blocking)
    // -----------------------------------------------------
    // IMPORTANT: To overlap smoothly, we set a fixed maximum 'num_fields' 
    // to keep downstream kernel blocks satisfied. Zero-padding handles the rest.
    u32 fixed_num_fields = MAX_BUFFER_SIZE / ALIGNMENT;
    u32 num_iterations = NUM_ITER;
    u32 blk_logsize = BLK_SIZE_LOG;
   
    for(int p = 0; p < NUM_PES; p++) {
        // Kernel now takes 5 pointers per PE
        krnl.setArg(p*5 + 0, cl_in_bufs[p]);  
        krnl.setArg(p*5 + 1, cl_out_bufs[p]); 
        krnl.setArg(p*5 + 2, cl_ext_bufs[p]); 
        krnl.setArg(p*5 + 3, cl_ext_bufs[p]); 
        krnl.setArg(p*5 + 4, cl_flag_bufs[p]); // [NEW] Added Flag Array

        krnl.setArg(NUM_PES * 5 + p, fixed_num_fields);
    }
    krnl.setArg(NUM_PES * 6, blk_logsize);
    krnl.setArg(NUM_PES * 6 + 1, num_iterations);

    std::cout << "\n[Host] Launching Kernel early for Overlapping..." << std::endl;
    
    cl::Event ev_krnl;
    
    // Fire the kernel immediately. It will poll block_flags indefinitely until ready.
    q.enqueueTask(krnl, nullptr, &ev_krnl); 

    // -----------------------------------------------------
    // 4. Concurrent Data Generation & Flag Signaling
    // -----------------------------------------------------
    std::cout << "[Host] Starting Concurrent Data Generation (PIR) and Signaling..." << std::endl;

    auto t_fill_start = std::chrono::high_resolution_clock::now();
    
    #pragma omp parallel num_threads(NUM_PES)
    {
        int p = omp_get_thread_num();
        auto& ctx = pe_ctx[p]; 
        
        u8* base_ptr = ctx.in_ptr;
        u8* current_ptr = base_ptr; 
        size_t current_block_idx = 0;

        for(size_t i = 0; i < ctx.job_indices.size(); ++i) {
            int idx = ctx.job_indices[i];
            void* raw_ptr = loader.get_data_ptr(active_workloads[idx].name);
            void* w = ctx.wrappers[i];
            
            size_t start_offset = current_ptr - base_ptr;

            // Generate PIR format into memory while FPGA kernel is actively checking
            active_workloads[idx].exec_fill(w, raw_ptr, current_ptr); 

            size_t msg_size = (current_ptr - base_ptr) - start_offset;
            size_t align_pad = get_aligned_size(msg_size) - msg_size;
            current_ptr += align_pad; 
            
            ctx.records.push_back({idx, msg_size, start_offset});

            // 1. SIGNAL READY (status = 1): Check if a block boundary was crossed
            size_t filled_blocks = (current_ptr - base_ptr) / BLOCK_SIZE;
            while(current_block_idx < filled_blocks) {
                ctx.flag_ptr[current_block_idx] = 1; // Unlocks the FPGA's polling loop
                current_block_idx++;
            }
        }
        
        ctx.valid_size = current_ptr - base_ptr; 
        
        // 2. ZERO PADDING: To satisfy the kernel's fixed_num_fields expectation
        size_t remaining_bytes = MAX_BUFFER_SIZE - ctx.valid_size;
        if (remaining_bytes > 0) {
            std::memset(current_ptr, 0, remaining_bytes); // Dummy tokens
        }

        // 3. Mark all padded blocks as ready
        while (current_block_idx < total_blocks - 1) {
            ctx.flag_ptr[current_block_idx] = 1;
            current_block_idx++;
        }

        // 4. SIGNAL END OF STREAM (status = 2) for the last block
        ctx.flag_ptr[current_block_idx] = 2;
    }

    auto t_fill_end = std::chrono::high_resolution_clock::now();
    double total_fill_ms = std::chrono::duration<double, std::milli>(t_fill_end - t_fill_start).count();

    // -----------------------------------------------------
    // 5. Wait for Execution Finish & Calculate Timing
    // -----------------------------------------------------
    q.finish(); 
    double t_krnl_ms = get_event_duration_ms(ev_krnl);
    double avg_krnl_ms = t_krnl_ms / num_iterations;
    
    std::vector<cl::Memory> out_objs(cl_out_bufs.begin(), cl_out_bufs.end());
    q.enqueueMigrateMemObjects(out_objs, CL_MIGRATE_MEM_OBJECT_HOST);
    q.finish();
    // -----------------------------------------------------
    // 6. Verification & Memory Cleanup
    // -----------------------------------------------------
    std::cout << "\n[Host] Verifying results..." << std::endl;
    bool global_pass = true;
    std::string base_path = "Golden_Reference/" + target_benchmark + "/";
    size_t total_serialized_size = 0; 
    
    for(int p = 0; p < NUM_PES; p++) {
        u32 fpga_reported_len = (u32)pe_ctx[p].out_ptr[0] |
                                ((u32)pe_ctx[p].out_ptr[1] << 8) |
                                ((u32)pe_ctx[p].out_ptr[2] << 16) |
                                ((u32)pe_ctx[p].out_ptr[3] << 24);

        std::cout << "[Debug] PE[" << p << "] FPGA Reported Length: " << fpga_reported_len << " bytes" << std::endl;
        size_t current_out_offset = 16;

        for(const auto& record : pe_ctx[p].records) {
            std::string name = active_workloads[record.original_idx].name;
            std::string golden_filename = base_path + target_benchmark + "_" + name + "_0.bin";

            size_t actual_golden_size = get_file_size(golden_filename);

            if(actual_golden_size == 0) {
                actual_golden_size = record.size * 2;
            }
            total_serialized_size += actual_golden_size;

            std::vector<u8, aligned_allocator<u8>> result_slice;
            u8* start_ptr = pe_ctx[p].out_ptr + current_out_offset;
            result_slice.assign(start_ptr, start_ptr + actual_golden_size);

            bool pass = active_workloads[record.original_idx].verifier(result_slice, 0, actual_golden_size);
            if(!pass) {
                global_pass = false;
            }

            std::string out_filename = "FPGA_output/" + target_benchmark + "/output_" + name + ".bin";
            std::ofstream out_file(out_filename, std::ios::binary);
            if(out_file) {
                out_file.write((char*)result_slice.data(), result_slice.size());
                out_file.close();
            }

            current_out_offset += actual_golden_size;
        }

        for(size_t i = 0; i < pe_ctx[p].job_indices.size(); ++i) {
            int idx = pe_ctx[p].job_indices[i];
            void* w = pe_ctx[p].wrappers[i];
            active_workloads[idx].delete_wrapper(w);
        }

        if(pe_ctx[p].out_ptr) free(pe_ctx[p].out_ptr);
        if(pe_ctx[p].ext_fifo_ptr) free(pe_ctx[p].ext_fifo_ptr);
    }

    // -----------------------------------------------------
    // 7. CXL Calculation & Final Timing Report
    // -----------------------------------------------------
    size_t max_valid_size = 0;
    size_t total_valid_size = 0;
    for(int p = 0; p < NUM_PES; p++) {
        max_valid_size = std::max(max_valid_size, pe_ctx[p].valid_size);
        total_valid_size += pe_ctx[p].valid_size;
    }

    double cxl40_trans_ms = calc_cxl_transfer_ms(total_valid_size, max_valid_size, cxl40);
    double set_time_ms = total_fill_ms;
    double serialize_time_ms = avg_krnl_ms;
    double run_time_cxl40 = std::max(set_time_ms + cxl40_trans_ms,  serialize_time_ms);
    double throughput_cxl40_gbps = (double)total_valid_size / (run_time_cxl40 * 1000000.0);

    // Final Timing Report
    std::cout << "\n======================================================\n";
    std::cout << "                 Performance Summary                      \n";
    std::cout << std::left << std::setw(30) << "PIR Population Time (ms)" << ": " << set_time_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "PIR Transfer Time (CXL 4.0) (ms)" << ": " <<  cxl40_trans_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Serialization Kernel Time (ms)" << ": " << serialize_time_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "End-to-End Latency (CXL 4.0) (ms)" << ": " << run_time_cxl40 << " ms\n";
    std::cout << std::left << std::setw(30) << "End-to-End Throughput (CXL 4.0)" << ": " << throughput_cxl40_gbps << " GB/s\n";
    std::cout << "======================================================\n";

    if (global_pass) {
        std::cout << "\n[TEST PASSED]\n";
        return 0;
    } else {
        std::cerr << "\n[TEST FAILED]\n";
        return 1;
    }
}
