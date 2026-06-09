#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <chrono> 
#include <sys/stat.h>
#include <sys/types.h>
#include <numeric>
#include <omp.h> 
#include <cstdlib> 
#include <thread>
#include <x86intrin.h>

// XRT Native API headers
#include "xrt/xrt_device.h"
#include "xrt/xrt_kernel.h"
#include "xrt/xrt_bo.h"
#include "xcl2.hpp"  // for aligned_allocator used by workload.h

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
const size_t MAX_BUFFER_SIZE = 256 * 1024 * 1024; // 256MB per PE (fits in 4GB total)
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
    
    size_t valid_size = 0; 
};

size_t get_aligned_size(size_t size) { 
    return (size == 0) ? ALIGNMENT : (size + ALIGNMENT - 1) / ALIGNMENT * ALIGNMENT; 
}

size_t get_file_size(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    return file ? (size_t)file.tellg() : 0;
}

// Execution Modes
enum ExecMode { MODE_SEQUENTIAL, MODE_PIR_ONLY};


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

    // =================================================================
    // 2. XRT Native API Setup
    // =================================================================
    std::cout << "[Host] Running xrt::kernel Overlap Mode (" << num_iterations << " iterations)...\n";

    // --- xrt::device: Find u55c device ---
    int dev_idx = -1;
    for (int i = 0; i < 8; i++) {
        try {
            xrt::device tmp(i);
            auto info = tmp.get_info<xrt::info::device::name>();
            std::cout << "[Host] Device " << i << ": " << info << "\n";
            if (info.find("u55c") != std::string::npos) {
                dev_idx = i;
                break;
            }
        } catch (...) { continue; }
    }
    if (dev_idx < 0) {
        std::cerr << "[Host] ERROR: u55c device not found!\n";
        return EXIT_FAILURE;
    }
    xrt::device xrt_dev(dev_idx);

    // --- Load xclbin ---
    std::cout << "[Host] Loading xclbin..." << std::endl;
    auto xrt_uuid = xrt_dev.load_xclbin(xclbin);
    std::cout << "[Host] Loaded xclbin successfully." << std::endl;

    // --- xrt::kernel: Exclusive CU access ---
    std::cout << "[Host] Creating xrt::kernel in exclusive mode..." << std::endl;
    xrt::kernel xrt_krnl(xrt_dev, xrt_uuid, "protoxl");
    std::cout << "[Host] Created xrt::kernel successfully." << std::endl;

    // Allocate xrt::bo buffers
    // Memory bank mapping from link_config.ini:
    //   in[p]  → HOST[0] (slave bridge, host_only)  → group_id(p*4+0)
    //   out[p] → HBM[2p]                            → group_id(p*4+1)
    //   ext[p] → HBM[2p+1]                          → group_id(p*4+2)
    std::vector<xrt::bo> xrt_in_bufs, xrt_out_bufs, xrt_ext_bufs, xrt_ctrl_bufs;
    uint32_t* ctrl_maps[NUM_PES];
    for (int p = 0; p < NUM_PES; p++) {
        auto& ctx = pe_ctx[p];

        int in_grp  = xrt_krnl.group_id(p*4 + 0);
        int out_grp = xrt_krnl.group_id(p*4 + 1);
        int ext_grp = xrt_krnl.group_id(p*4 + 2);
        int ctrl_grp = xrt_krnl.group_id(32 + p);

        xrt::bo in_bo(xrt_dev, MAX_BUFFER_SIZE, xrt::bo::flags::host_only, in_grp);
        xrt::bo out_bo(xrt_dev, MAX_BUFFER_SIZE, out_grp);
        xrt::bo ext_bo(xrt_dev, ext_fifo_bytes, ext_grp);
        xrt::bo ctrl_bo(xrt_dev, 1024 * 1024, ctrl_grp); // 1MB for PIR flags

        ctx.in_ptr = in_bo.map<u8*>();
        ctx.out_ptr = out_bo.map<u8*>();
        ctx.ext_fifo_ptr = ext_bo.map<u8*>();
        ctrl_maps[p] = ctrl_bo.map<uint32_t*>();

        // Initialize control variables (PIR flags to 0)
        std::memset(ctrl_maps[p], 0, 1024 * 1024);
        ctrl_bo.sync(XCL_BO_SYNC_BO_TO_DEVICE, 1024 * 1024, 0);

        xrt_in_bufs.push_back(std::move(in_bo));
        xrt_out_bufs.push_back(std::move(out_bo));
        xrt_ext_bufs.push_back(std::move(ext_bo));
        xrt_ctrl_bufs.push_back(std::move(ctrl_bo));

        for(int idx : ctx.job_indices) {
            void* w = active_workloads[idx].create_wrapper();
            active_workloads[idx].exec_reserve(w);
            ctx.wrappers.push_back(w);
        }
    }

    // =================================================================
    // 3. Execution — xrt::kernel Runtime Overlap
    // =================================================================
    // For Iteration 0, fill data BEFORE starting the kernel to avoid starving the hw_emu simulator
    // with AXI read polling loops while the DMA transfer is simulated.
    uint32_t wp_vals[NUM_PES] = {0};
    auto t_fill_start = std::chrono::high_resolution_clock::now();

    std::cout << "[Host] Pre-filling data for Iteration 0..." << std::endl;
    #pragma omp parallel num_threads(NUM_PES)
    {
        int p = omp_get_thread_num();
        auto& ctx = pe_ctx[p];
        size_t current_block_idx = 0;
        u8* current_ptr = ctx.in_ptr;
        u8* base_ptr = ctx.in_ptr;

        for(size_t i = 0; i < ctx.job_indices.size(); i++) {
            int idx = ctx.job_indices[i];
            void* raw_ptr = loader.get_data_ptr(active_workloads[idx].name);
            void* w = ctx.wrappers[i];
            size_t start_offset = current_ptr - base_ptr;

            active_workloads[idx].exec_fill(w, raw_ptr, current_ptr, base_ptr, current_block_idx);

            size_t msg_size = (current_ptr - base_ptr) - start_offset;
            current_ptr += get_aligned_size(msg_size) - msg_size;

            if (ctx.records.size() < ctx.job_indices.size()) {
                ctx.records.push_back({idx, msg_size, start_offset});
            }
        }

        ctx.valid_size = current_ptr - base_ptr;
        if (ctx.valid_size % BLOCK_SIZE > 0) {
            size_t pad = BLOCK_SIZE - (ctx.valid_size % BLOCK_SIZE);
            std::memset(current_ptr, 0, pad);
            current_ptr += pad;
            ctx.valid_size = current_ptr - base_ptr;
        }
        wp_vals[p] = (uint32_t)(ctx.valid_size / BLOCK_SIZE);
    }

    for (int p = 0; p < NUM_PES; p++) {
        xrt_in_bufs[p].sync(XCL_BO_SYNC_BO_TO_DEVICE, pe_ctx[p].valid_size, 0);
        
        u32 end_block = pe_ctx[p].valid_size / BLOCK_SIZE;
        for (u32 b = 0; b < end_block; b++) {
            ctrl_maps[p][b] = 1;
        }
        if (end_block > 0) {
            xrt_ctrl_bufs[p].sync(XCL_BO_SYNC_BO_TO_DEVICE, end_block * sizeof(u32), 0);
        }
    }
    double total_fill_ms = 0.0, total_krnl_ms = 0.0, total_e2e_ms = 0.0;
    total_fill_ms += std::chrono::duration<double, std::milli>(
        std::chrono::high_resolution_clock::now() - t_fill_start).count();

    // Set memory pointers and start execution OVERLAP MODE
    std::cout << "[Host] Starting xrt::kernel..." << std::endl;
    auto xrt_run = xrt_krnl(
        xrt_in_bufs[0], xrt_out_bufs[0], xrt_ext_bufs[0], xrt_ext_bufs[0],
        xrt_in_bufs[1], xrt_out_bufs[1], xrt_ext_bufs[1], xrt_ext_bufs[1],
        xrt_in_bufs[2], xrt_out_bufs[2], xrt_ext_bufs[2], xrt_ext_bufs[2],
        xrt_in_bufs[3], xrt_out_bufs[3], xrt_ext_bufs[3], xrt_ext_bufs[3],
        xrt_in_bufs[4], xrt_out_bufs[4], xrt_ext_bufs[4], xrt_ext_bufs[4],
        xrt_in_bufs[5], xrt_out_bufs[5], xrt_ext_bufs[5], xrt_ext_bufs[5],
        xrt_in_bufs[6], xrt_out_bufs[6], xrt_ext_bufs[6], xrt_ext_bufs[6],
        xrt_in_bufs[7], xrt_out_bufs[7], xrt_ext_bufs[7], xrt_ext_bufs[7],
        xrt_ctrl_bufs[0], xrt_ctrl_bufs[1], xrt_ctrl_bufs[2], xrt_ctrl_bufs[3],
        xrt_ctrl_bufs[4], xrt_ctrl_bufs[5], xrt_ctrl_bufs[6], xrt_ctrl_bufs[7],
        (u32)BLK_SIZE_LOG
    );

    auto t_start = std::chrono::high_resolution_clock::now();

    for(int p = 0; p < NUM_PES; p++) {
        pe_ctx[p].valid_size = 0;
    }

    size_t prev_valid_size[NUM_PES] = {0};

    // ★ Continuous Stream loop (Host-managed data feeding, NO polling) ★
    for (u32 iter = 0; iter < num_iterations; iter++) {
        std::cout << "[Host] Iteration " << iter << " start (PIR generation)" << std::endl;

        t_fill_start = std::chrono::high_resolution_clock::now();
        
        #pragma omp parallel num_threads(NUM_PES)
        {
            int p = omp_get_thread_num();
            auto& ctx = pe_ctx[p];
            size_t current_block_idx = 0;
            u8* base_ptr = ctx.in_ptr;
            u8* current_ptr = ctx.in_ptr + ctx.valid_size; // Append from where we left off

            for(size_t i = 0; i < ctx.job_indices.size(); i++) {
                int idx = ctx.job_indices[i];
                void* raw_ptr = loader.get_data_ptr(active_workloads[idx].name);
                void* w = ctx.wrappers[i];
                size_t start_offset = current_ptr - base_ptr;

                active_workloads[idx].exec_fill(w, raw_ptr, current_ptr, base_ptr, current_block_idx);

                size_t msg_size = (current_ptr - base_ptr) - start_offset;
                current_ptr += get_aligned_size(msg_size) - msg_size;
            }

            ctx.valid_size = current_ptr - base_ptr;
            if (ctx.valid_size % BLOCK_SIZE > 0) {
                size_t pad = BLOCK_SIZE - (ctx.valid_size % BLOCK_SIZE);
                std::memset(current_ptr, 0, pad);
                current_ptr += pad;
                ctx.valid_size = current_ptr - base_ptr;
            }
            wp_vals[p] = (uint32_t)(ctx.valid_size / BLOCK_SIZE);

            // Sync newly generated input buffers IMMEDIATELY per thread!
            size_t new_size = ctx.valid_size - prev_valid_size[p];
            if (new_size > 0) {
                xrt_in_bufs[p].sync(XCL_BO_SYNC_BO_TO_DEVICE, new_size, prev_valid_size[p]);
                
                u32 start_block = prev_valid_size[p] / BLOCK_SIZE;
                u32 end_block = ctx.valid_size / BLOCK_SIZE;
                for (u32 b = start_block; b < end_block; b++) {
                    ctrl_maps[p][b] = 1;
                }
                xrt_ctrl_bufs[p].sync(XCL_BO_SYNC_BO_TO_DEVICE, (end_block - start_block) * sizeof(u32), start_block * sizeof(u32));

                prev_valid_size[p] = ctx.valid_size;
            }
        }

        total_fill_ms += std::chrono::duration<double, std::milli>(std::chrono::high_resolution_clock::now() - t_fill_start).count();

    } // End of num_iterations loop

    // Signal End of Stream for all iterations
    std::cout << "[Host] All data generated. Sending End-of-Stream to kernel..." << std::endl;
    #pragma omp parallel num_threads(NUM_PES)
    {
        int p = omp_get_thread_num();
        u32 end_block = pe_ctx[p].valid_size / BLOCK_SIZE;
        ctrl_maps[p][end_block] = 2; // 2 indicates EOS
        xrt_ctrl_bufs[p].sync(XCL_BO_SYNC_BO_TO_DEVICE, sizeof(u32), end_block * sizeof(u32));
    }

    // Wait for kernel to exit
    xrt_run.wait();
   
    auto t_end = std::chrono::high_resolution_clock::now();
    total_e2e_ms = std::chrono::duration<double, std::milli>(t_end - t_start).count();
    total_krnl_ms = total_e2e_ms;

    // Copy FPGA output buffers to Host memory
    #pragma omp parallel num_threads(NUM_PES)
    {
        int p = omp_get_thread_num();
        xrt_out_bufs[p].sync(XCL_BO_SYNC_BO_FROM_DEVICE);
    }


    // =================================================================
    // 4. Verification & Reporting
    // =================================================================
    if (mode == MODE_SEQUENTIAL) {
        std::cout << "\n[Host] Verifying results...\n";
        bool global_pass = true;
        std::string base_path = "Golden_Reference/" + target_benchmark + "/";
        
        for(int p = 0; p < NUM_PES; p++) {
            size_t current_out_offset = 16;
            for(u32 iter = 0; iter < num_iterations; iter++) {
                for(const auto& record : pe_ctx[p].records) {
                    std::string name = active_workloads[record.original_idx].name;
                    std::string golden_filename = base_path + target_benchmark + "_" + name + "_0.bin";
                    size_t actual_golden_size = get_file_size(golden_filename);
                    if(actual_golden_size == 0) actual_golden_size = record.size * 2;

                    std::vector<u8, aligned_allocator<u8>> result_slice;
                    u8* start_ptr = pe_ctx[p].out_ptr + current_out_offset;
                    result_slice.assign(start_ptr, start_ptr + actual_golden_size);

                    if(!active_workloads[record.original_idx].verifier(result_slice, 0, actual_golden_size)) {
                        global_pass = false;
                    }
                    current_out_offset += actual_golden_size;
                }
            }
        }
        
        size_t max_valid_size = 0, total_valid_size = 0;
        for(int p = 0; p < NUM_PES; p++) {
            max_valid_size = std::max(max_valid_size, pe_ctx[p].valid_size);
            total_valid_size += pe_ctx[p].valid_size;
        }
        
        double avg_krnl_ms = total_krnl_ms / num_iterations;
        double avg_fill_ms = total_fill_ms / num_iterations; 
        double avg_e2e_ms = total_e2e_ms / num_iterations;
        double throughput_gbps = (double)total_valid_size / (total_e2e_ms * 1000000.0);

        std::cout << "\n======================================================\n";
        std::cout << "                 Performance Summary                      \n";
        std::cout << std::left << std::setw(30) << "True End-to-End Latency (Avg): " << avg_e2e_ms << " ms\n";
        std::cout << std::left << std::setw(30) << "PIR Population Time (Avg)" << ": " << avg_fill_ms << " ms\n";
        std::cout << std::left << std::setw(30) << "Serialization Kernel (Avg)" << ": " << avg_krnl_ms << " ms\n";
        std::cout << std::left << std::setw(30) << "Sequential Throughput" << ": " << throughput_gbps << " GB/s\n";
        std::cout << "======================================================\n";

        if (global_pass) std::cout << "\n[TEST PASSED]\n";
        else std::cerr << "\n[TEST FAILED]\n";
    } 

    // Memory Cleanup (wrappers only — xrt::bo handles buffer deallocation)
    for(int p = 0; p < NUM_PES; p++) {
        for(size_t i = 0; i < pe_ctx[p].job_indices.size(); ++i) {
            active_workloads[pe_ctx[p].job_indices[i]].delete_wrapper(pe_ctx[p].wrappers[i]);
        }
    }
    return 0;
}
