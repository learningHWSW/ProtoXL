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
#include <omp.h> 
#include <cstdlib> 
#include <immintrin.h>

// Include modularized headers
#include "workload.h"
#include "benchmark_registry.h"
#include "serialize.h"

#define NUM_PES 16
#define ALIGNMENT 16      

const u32 NUM_ITER = 1; 

// DMA Alignment and Buffer Sizes
const size_t DMA_ALIGNMENT = 4096;
const size_t MAX_PIR_SIZE = 64 * 1024 * 1024; // 64MB
const size_t PIR_SIZE_PER_ITER = MAX_PIR_SIZE/NUM_PES;
const size_t PAGE_SIZE_2MB = 2 * 1024 * 1024;

/* 
 * CXL Hardware Parameters & Transfer Time Calculation
 * ---------------------------------------------------
 * Used to model hypothetical CXL transfer latencies based on the 
 * serialized data size. These are standard PCIe/CXL specification baselines.
 */
struct CXLParams {
    std::string version;
    double effective_bw_gbps;
    double polling_ns;
    double l_acc_ns;
    double l_ats_ns;
};

//const CXLParams cxl20 = {"CXL 2.0", 53.4,  500.0, 700.0, 1000.0};
//const CXLParams cxl30 = {"CXL 3.0", 101.9, 500.0, 700.0, 1000.0};
const CXLParams cxl40 = {"CXL 4.0", 195.5, 500.0, 675.0, 1000.0};

// CXL Transfer Latency (ms)
double calc_cxl_transfer_ms(size_t total_bytes, size_t max_bytes_among_pes, const CXLParams& cxl) {
    if (total_bytes == 0) return 0.0;

    // 1. Block-level overhead: (P/2 + 2 * L_acc) per BLOCK_SIZE
    size_t num_blocks = (total_bytes + BLOCK_SIZE - 1) / BLOCK_SIZE;
    double block_overhead_ns = num_blocks * ((cxl.polling_ns / 2.0) + (2.0 * cxl.l_acc_ns));

    // 2. ATS Translation latency: CEILING(Bmax / 2MiB) * L_ATS
    size_t num_pages = (max_bytes_among_pes + PAGE_SIZE_2MB - 1) / PAGE_SIZE_2MB;
    double ats_latency_ns = num_pages * cxl.l_ats_ns;

    // 3. Transfer Time: CEILING(Size, 64) / Effective_BW
    size_t aligned_bytes = (total_bytes + 63) / 64 * 64;
    double transfer_ns = (double)aligned_bytes / cxl.effective_bw_gbps;

    double total_ns = block_overhead_ns + ats_latency_ns + transfer_ns;
    return total_ns / 1e6; // ns -> ms 
};

/* 
 * Data Structures and Helper Functions
 * ------------------------------------
 * Manages the memory layout and execution state of each Processing Element (PE).
 */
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

/*
 * PIR Population
 * -------------------------------
 * Iterates over assigned workloads and serializes them into the ProtoXL
 * Intermediate Representation (PIR) buffer in host memory.
 * Synchronization flags are injected at block boundaries for the FPGA
 * to poll during the consumer phase.
 *
 * The traversal is split into two lane-disjoint passes over an identical
 * layout (see PirPass in workload.h):
 *   PIR_PASS_HEADER - schema-derived header lanes and inter-message zero
 *                     padding. Iteration-invariant, so it runs once up front
 *                     and stays outside the measured window. No sync flags are
 *                     published, since the payload is not there yet.
 *   PIR_PASS_DATA   - payload lanes plus the sync flags. This is what the
 *                     reported PIR population time measures.
 * PIR_PASS_ALL performs both in a single traversal (original behaviour).
 */
double populate_pir_overlapped(std::vector<PEContext>& pe_ctx, const std::vector<Workload>& active_workloads,
                               u32 iter, PirPass pass = PIR_PASS_ALL) {
    const bool do_header = (pass != PIR_PASS_DATA);   // padding: constant zeros
    const bool do_data   = (pass != PIR_PASS_HEADER); // flags: only once payload is valid

    auto t_start = std::chrono::high_resolution_clock::now();

    #pragma omp parallel num_threads(NUM_PES)
    {
        int p = omp_get_thread_num();
        auto& ctx = pe_ctx[p];

        u8* base_ptr = ctx.in_ptr + PIR_SIZE_PER_ITER * iter;
        u8* current_ptr = base_ptr;

        for(size_t i = 0; i < ctx.job_indices.size(); ++i) {
            int idx = ctx.job_indices[i];
            void* raw_ptr = active_workloads[idx].raw_data;
            void* w = ctx.wrappers[i];

            size_t start_offset = current_ptr - base_ptr;

			active_workloads[idx].exec_fill(w, raw_ptr, current_ptr, base_ptr, pass);

            //processes half-filled blocks
            size_t msg_size  = (current_ptr - base_ptr) - start_offset;
            size_t align_pad = get_aligned_size(msg_size) - msg_size;
            if (do_header) std::memset(current_ptr, 0, align_pad);

            size_t prev_idx_align = (current_ptr - base_ptr) >> BLK_SIZE_LOG;
            current_ptr += align_pad;
            size_t new_idx_align = (current_ptr - base_ptr) >> BLK_SIZE_LOG;
            if (do_data && prev_idx_align != new_idx_align) {
                publish_flag(base_ptr, prev_idx_align * BLOCK_SIZE + FLAG_OFFSET, 1);
            }

            if (ctx.records.size() < ctx.job_indices.size()) {
                ctx.records.push_back({idx, msg_size, start_offset});
            }
        }

		//processes half-filled blocks
        ctx.valid_size = current_ptr - base_ptr;
        if (ctx.valid_size > PIR_SIZE_PER_ITER) {
            std::cerr << "[ERROR] PE " << p << " buffer overflow! valid_size: " << ctx.valid_size << " > PIR_SIZE_PER_ITER: " << PIR_SIZE_PER_ITER << "\n";
        }

        size_t bytes_in_current_block = ctx.valid_size % BLOCK_SIZE;
        if (bytes_in_current_block > 0) {
            size_t pad_to_block = BLOCK_SIZE - bytes_in_current_block;
            if (do_header) std::memset(current_ptr, 0, pad_to_block);

            size_t prev_idx = (current_ptr - base_ptr) >> BLK_SIZE_LOG;
            current_ptr += pad_to_block;
            size_t new_idx = (current_ptr - base_ptr) >> BLK_SIZE_LOG;

            if (do_data && prev_idx != new_idx) {
                publish_flag(base_ptr, prev_idx * BLOCK_SIZE + FLAG_OFFSET, 1);
            }

            ctx.valid_size = current_ptr - base_ptr;
        }

        if (do_data) {
            size_t final_idx = (current_ptr - base_ptr) >> BLK_SIZE_LOG;
            publish_flag(base_ptr, final_idx * BLOCK_SIZE + FLAG_OFFSET, 2);
        }
    }

    auto t_end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(t_end - t_start).count();
}


/*
 * Main Execution
 * --------------
 * Entry point for the ProtoXL host application.
 * Manages workload registration, OpenCL device setup, memory allocation,
 * and the orchestration of the producer-consumer execution model.
 */
int main(int argc, char** argv) {
    omp_set_num_threads(NUM_PES);
    
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <xclbin> [benchmark_name]" << std::endl;
        return EXIT_FAILURE;
    }

    std::string xclbin = argv[1];
    std::string target_benchmark = (argc >= 3) ? argv[2] : "bench0";

    std::cout << ">> Target Benchmark Suite: " << target_benchmark << " | Iters: " << NUM_ITER << std::endl;

    mkdir("outputs", 0777);
    std::string output_subdir = "outputs/" + target_benchmark;
    mkdir(output_subdir.c_str(), 0777);

    /* 1. Workload Registration & Job Partitioning */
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

    /* Map workloads to PEs evenly to balance the serialization load */
    std::vector<PEContext> pe_ctx(NUM_PES);
    for(size_t i = 0; i < active_workloads.size(); ++i) {
        pe_ctx[i % NUM_PES].job_indices.push_back(i);
    }
    size_t ext_fifo_bytes = EXT_FIFO_SIZE * 64;
    
    /* 2. OpenCL Context & Device Initialization */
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
    cl::CommandQueue q(context, target_device, CL_QUEUE_PROFILING_ENABLE | CL_QUEUE_OUT_OF_ORDER_EXEC_MODE_ENABLE, &err);
    auto fileBuf = xcl::read_binary_file(xclbin);
    cl::Program::Binaries bins{{fileBuf.data(), fileBuf.size()}};
    cl::Program program(context, {target_device}, bins, nullptr, &err);
    std::vector<cl::Kernel> krnls(NUM_PES);
    for(int p = 0; p < NUM_PES; p++) {
        std::string cu_name = "protoxl:{protoxl_" + std::to_string(p+1) + "}";
        krnls[p] = cl::Kernel(program, cu_name.c_str(), &err);
    }

    std::vector<cl::Buffer> cl_in_bufs(NUM_PES), cl_out_bufs(NUM_PES), cl_ext_bufs(NUM_PES);

    for(int p = 0; p < NUM_PES; p++) {
        auto& ctx = pe_ctx[p];
        
        // Input buffer
        cl_mem_ext_ptr_t in_ext = {0}; 
        in_ext.param = krnls[p].get(); 
        in_ext.flags = 0; // kernel argument index for in
        cl_in_bufs[p] = cl::Buffer(context, CL_MEM_READ_ONLY | CL_MEM_ALLOC_HOST_PTR | CL_MEM_EXT_PTR_XILINX, PIR_SIZE_PER_ITER*NUM_ITER, &in_ext, &err);
        ctx.in_ptr = (u8*)q.enqueueMapBuffer(cl_in_bufs[p], CL_TRUE, CL_MAP_WRITE, 0, PIR_SIZE_PER_ITER*NUM_ITER, nullptr, nullptr, &err);
        
        //std::memset((void*)ctx.in_ptr, 0, PIR_SIZE_PER_ITER*NUM_ITER);
        //_mm_sfence();

        ctx.current_ptr = ctx.in_ptr;
        ctx.current_block_idx = 0;

        if (posix_memalign((void**)&ctx.out_ptr, DMA_ALIGNMENT, PIR_SIZE_PER_ITER*NUM_ITER) != 0) exit(EXIT_FAILURE);
        if (posix_memalign((void**)&ctx.ext_fifo_ptr, DMA_ALIGNMENT, ext_fifo_bytes) != 0) exit(EXIT_FAILURE);

        cl_mem_ext_ptr_t out_ext = {0}; 
        out_ext.param = krnls[p].get(); 
        out_ext.flags = 1; // kernel arg for out
        out_ext.obj = pe_ctx[p].out_ptr;
        
        cl_mem_ext_ptr_t ext_ext = {0}; 
        ext_ext.param = krnls[p].get(); 
        ext_ext.flags = 2; // kernel arg for ext_read
        ext_ext.obj = pe_ctx[p].ext_fifo_ptr;

        cl_out_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY | CL_MEM_EXT_PTR_XILINX, PIR_SIZE_PER_ITER*NUM_ITER, &out_ext, &err);
        cl_ext_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_WRITE | CL_MEM_EXT_PTR_XILINX, ext_fifo_bytes, &ext_ext, &err);
	  
	for(int idx : ctx.job_indices) {
            void* w = active_workloads[idx].create_wrapper();
            active_workloads[idx].exec_reserve(w);
            ctx.wrappers.push_back(w);
        }
    }

    // Set Kernel Arguments
    for(int p = 0; p < NUM_PES; p++) {
        krnls[p].setArg(0, cl_in_bufs[p]);  
        krnls[p].setArg(1, cl_out_bufs[p]); 
        krnls[p].setArg(2, cl_ext_bufs[p]); 
        krnls[p].setArg(3, cl_ext_bufs[p]); 
        krnls[p].setArg(4, (u32)BLK_SIZE_LOG);
        krnls[p].setArg(5, (u32)(PIR_SIZE_PER_ITER / 16));
        krnls[p].setArg(6, NUM_ITER);
    }

    std::vector<cl::Memory> initial_objs;
    for(int p = 0; p < NUM_PES; p++) {
        initial_objs.push_back(cl_out_bufs[p]);
        initial_objs.push_back(cl_ext_bufs[p]);
    }
    q.enqueueMigrateMemObjects(initial_objs, CL_MIGRATE_MEM_OBJECT_CONTENT_UNDEFINED);
    q.finish();

    /* 
     * 3. Execution
     * --------------------------------
     * The host populates the PIR buffers concurrently while the 
     * FPGA polls for valid block flags.
     */
    double total_fill_ms = 0.0, total_hdr_ms = 0.0, total_krnl_ms = 0.0, total_e2e_ms = 0.0;
    std::vector<cl::Event> ev_krnls(NUM_PES);

    /*
     * Header lanes are iteration-invariant, and every offset in the traversal is
     * relative to base_ptr, so all NUM_ITER regions receive a bit-identical
     * image. Serialize the headers once into region 0 and replicate that image
     * to the remaining regions with a flat copy, rather than re-walking the
     * field tables NUM_ITER times.
     */
    std::cout << "[Host] Pre-filling PIR header lanes...\n";
    auto t_hdr_start = std::chrono::high_resolution_clock::now();
    total_hdr_ms += populate_pir_overlapped(pe_ctx, active_workloads, 0, PIR_PASS_HEADER);

 
    #pragma omp parallel num_threads(NUM_PES)
    {
        int p = omp_get_thread_num();
        auto& ctx = pe_ctx[p];
        u8* templ = ctx.in_ptr;              // region 0 == the header template
        size_t templ_size = ctx.valid_size;  // block-aligned by the header pass

        /* The header pass deliberately leaves sync flags unwritten. Zero them in
           the template so the replicated regions start from a known state
           instead of inheriting whatever the mapped buffer came up with. */
        for (size_t off = 0; off < templ_size; off += BLOCK_SIZE) {
            std::memset(templ + off + FLAG_OFFSET, 0, 16);
        }

        for (u32 iter = 1; iter < NUM_ITER; iter++) {
            std::memcpy(ctx.in_ptr + PIR_SIZE_PER_ITER * iter, templ, templ_size);
        }
    }
    auto t_hdr_end = std::chrono::high_resolution_clock::now();
    total_hdr_ms += std::chrono::duration<double, std::milli>(t_hdr_end - t_hdr_start).count();

    std::cout << "[Host] Running Overlapped Mode...\n";

       for (u32 iter = 0; iter < NUM_ITER; iter++) {
         total_fill_ms += populate_pir_overlapped(pe_ctx, active_workloads, iter, PIR_PASS_DATA);
    }

    std::chrono::high_resolution_clock::time_point t_start = std::chrono::high_resolution_clock::now();

    for(int p = 0; p < NUM_PES; p++) {
        q.enqueueTask(krnls[p], nullptr, &ev_krnls[p]);
    }

    q.finish(); 

    std::chrono::high_resolution_clock::time_point t_end = std::chrono::high_resolution_clock::now();
    total_e2e_ms = std::chrono::duration<double, std::milli>(t_end - t_start).count();

    for(int p = 0; p < NUM_PES; p++) {
        double d = get_event_duration_ms(ev_krnls[p]);
        if(d > total_krnl_ms) total_krnl_ms = d;
    }


    // 4. Verification & Reporting
    std::cout << "[Host] Migrating results back to Host...\n";
    std::vector<cl::Memory> out_objs(cl_out_bufs.begin(), cl_out_bufs.end());
    q.enqueueMigrateMemObjects(out_objs, CL_MIGRATE_MEM_OBJECT_HOST);
    q.finish();
        
    std::cout << "\n[Host] Verifying results...\n";
        bool global_pass = true;
        std::string base_path = "../testbench/sw/" + target_benchmark + "/results/";
        
        size_t total_input_bytes = 0;
        size_t total_output_bytes = 0;

        for(int p = 0; p < NUM_PES; p++) {
            //if (pe_ctx[p].records.empty()) continue;
            
            // Read first 4 bytes
            u32 fpga_out_blocks = *((u32*)pe_ctx[p].out_ptr);
            size_t fpga_out_bytes = fpga_out_blocks * 16;
            
            size_t current_out_offset = 16; // Skip the 16-byte header
            
            for(const auto& record : pe_ctx[p].records) {
                std::string name = active_workloads[record.original_idx].name;
                std::string golden_filename = base_path + target_benchmark + "_" + name + "_0.bin";
                size_t actual_golden_size = get_file_size(golden_filename);
                
                // Use golden file size as the expected output region size for each workload
                // This correctly handles multiple workloads per PE (their outputs are concatenated)
                size_t region_size = actual_golden_size;
                if (region_size == 0) {
                    // Fallback: if no golden, use equal share of PE output
                    size_t jobs_in_pe = pe_ctx[p].records.size();
                    region_size = (jobs_in_pe > 0) ? (fpga_out_bytes / jobs_in_pe) : fpga_out_bytes;
                }

                // Byte -> MB
                double input_mb = record.size / (1024.0 * 1024.0);
                double output_mb = region_size / (1024.0 * 1024.0);

                std::cout << "[PE " << p << "] Workload: " << std::left << std::setw(20) << name 
                          << " | Input Size: " << std::fixed << std::setprecision(2) << std::setw(8) << input_mb << " MB"
                          << " | Output Size: " << std::fixed << std::setprecision(2) << std::setw(8) << output_mb << " MB\n";

                
                total_input_bytes += record.size;
                total_output_bytes += region_size;

                u8* start_ptr = pe_ctx[p].out_ptr + current_out_offset;
                
                std::vector<u8, aligned_allocator<u8>> result_slice;
                result_slice.assign(start_ptr, start_ptr + region_size);

                // Save output to outputs/ for inspection
                active_workloads[record.original_idx].saver(result_slice, 0, region_size);

                if(!active_workloads[record.original_idx].verifier(result_slice, 0, region_size)) {
                    global_pass = false;
                }
                current_out_offset += region_size;
            }
        }

    
        double total_input_mb = total_input_bytes / (1024.0 * 1024.0);
        double total_output_mb = total_output_bytes / (1024.0 * 1024.0);

        std::cout << "------------------------------------------------------\n";
        std::cout << "[Total] All PEs Combined " 
                  << "| Input Size: " << std::fixed << std::setprecision(2) << std::setw(8) << total_input_mb << " MB "
                  << "| Output Size: " << std::fixed << std::setprecision(2) << std::setw(8) << total_output_mb << " MB\n";
        std::cout << "------------------------------------------------------\n";

        size_t max_valid_size = 0, total_valid_size = 0;
        for(int p = 0; p < NUM_PES; p++) {
            max_valid_size = std::max(max_valid_size, pe_ctx[p].valid_size);
            total_valid_size += pe_ctx[p].valid_size;
        }
            
        // Calculate average times per iteration
        double avg_krnl_ms = total_krnl_ms / NUM_ITER;
        double avg_fill_ms = total_fill_ms / NUM_ITER;
        //double avg_valid_size = (double)total_valid_size / NUM_ITER;
        //double avg_e2e_ms = total_e2e_ms / NUM_ITER;
        //double throughput_gbps = total_output_bytes / (avg_e2e_ms * 1000000.0);

        // Transfer Time
        double cxl40_trans_ms = calc_cxl_transfer_ms(total_valid_size, max_valid_size, cxl40);

        // Overlapped Run Time: max(Set Time, CXL Transfer, Serialize Time)
        double run_time_cxl40 = std::max({avg_fill_ms, cxl40_trans_ms, avg_krnl_ms});
        double throughput_cxl40_gbps = total_output_bytes / (run_time_cxl40 * 1000000.0);

        const char* emu_mode = std::getenv("XCL_EMULATION_MODE");
        bool is_hw_emu = (emu_mode != nullptr && std::string(emu_mode) == "hw_emu");

        std::cout << "\n======================================================\n";
        std::cout << "                 Performance Summary                      \n";
        std::cout << std::left << std::setw(30) << "Total Input Size" << ": " << std::fixed << std::setprecision(4) << total_input_mb << " MB\n";
        std::cout << std::left << std::setw(30) << "Total Output Size" << ": " << std::fixed << std::setprecision(4) << total_output_mb << " MB\n";
        std::cout << std::left << std::setw(30) << "Iterations" << ": " << NUM_ITER << "\n";
        std::cout << std::left << std::setw(30) << "PIR Header Prefill (One-time)" << ": " << total_hdr_ms << " ms  [not in run time]\n";
        std::cout << std::left << std::setw(30) << "PIR Population Time (Avg)" << ": " << avg_fill_ms << " ms\n";
        std::cout << std::left << std::setw(30) << "PIR Transfer Time (CXL 4.0)" << ": " << cxl40_trans_ms << " ms\n";
        
        if (is_hw_emu) {
            std::cout << std::left << std::setw(30) << "Serialization Kernel Time" << ": [See XRT Emulation time]\n";
            std::cout << std::left << std::setw(30) << "End-to-End Latency (CXL 4.0)" << ": [See XRT Emulation time]\n";
            std::cout << std::left << std::setw(30) << "End-to-End Throughput (CXL 4.0)" << ": [See XRT Emulation time]\n";
        } else {
            std::cout << std::left << std::setw(30) << "Serialization Kernel Time" << ": " << avg_krnl_ms << " ms\n";
            std::cout << std::left << std::setw(30) << "End-to-End Latency (CXL 4.0)" << ": " << run_time_cxl40 << " ms\n";
            std::cout << std::left << std::setw(30) << "End-to-End Throughput (CXL 4.0)" << ": " << throughput_cxl40_gbps << " GB/s\n";
        }

        //std::cout << std::left << std::setw(30) << "End-to-End Latency (Avg): " << avg_e2e_ms << " ms\n";
        //std::cout << std::left << std::setw(30) << "End-to-End Throughput (Avg)" << ": " << throughput_gbps << " GB/s\n";
 
        std::cout << "======================================================\n";

        bool has_records = false;
        for (int p = 0; p < NUM_PES; p++) {
            if (!pe_ctx[p].records.empty()) has_records = true;
        }

        if (global_pass && has_records) std::cout << "\n[TEST PASSED]\n";
        else if (!has_records) std::cerr << "\n[TEST FAILED] (No records to verify! Did you skip populate_pir?)\n";
        else std::cerr << "\n[TEST FAILED]\n";

    for(int p = 0; p < NUM_PES; p++) {
        for(size_t i = 0; i < pe_ctx[p].job_indices.size(); ++i) {
            active_workloads[pe_ctx[p].job_indices[i]].delete_wrapper(pe_ctx[p].wrappers[i]);
        }
        if(pe_ctx[p].out_ptr) free(pe_ctx[p].out_ptr);
        if(pe_ctx[p].ext_fifo_ptr) free(pe_ctx[p].ext_fifo_ptr);
    }
    return 0;
}
