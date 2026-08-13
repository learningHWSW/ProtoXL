#!/usr/bin/env python3
"""
ProtoXL Parameterized Hardware Configuration Generator

This script serves as the top-level parameterization engine for the ProtoXL serialization 
accelerator. It generates context-aware hardware headers, optimized host application code, 
and platform-specific build scripts based on the requested number of Processing Elements (PEs) and underlying FPGA constraints.

Usage Examples:
    python3 generate_hw.py --generate-config hw_config.json
    python3 generate_hw.py --config hw_config.json
"""

import argparse
import os
import sys
import textwrap
import json
from pathlib import Path


# ============================================================================
# Default Parameter Values (matching the current 16-PE design)
# ============================================================================
DEFAULTS = {
    # --- Core Architecture ---
    "num_pes":           16,
    "num_iter":          1,
    "alignment":         16,

    # --- Buffer & Memory ---
    "max_pir_size_mb":   64,       # Total PIR buffer in MB
    "dma_alignment":     4096,
    "page_size_2mb":     2 * 1024 * 1024,

    # --- Internal Hardware (serialize.h) ---
    "write_burstlen":    256,
    "ext_fifo_size":     262144,    # Internal Field Queue size
    "blk_size_log":      14,        # Block size = 2^blk_size_log

    # --- Kernel Internal (protoxl.cpp) ---
    "sublen":            32,
    "ext_fifo_burstlen": 256,
    "ext_fifo_burstnum": 1024,
    "ext_fifo_len_depth":1022,
    "max_stack_depth":   15,

    # --- Build & Connectivity ---
    "platform":          "xilinx_u55c_gen3x16_xdma_3_202210_1",
    "kernel_freq_mhz":   300,
    "target_device_name":"u55c",

    # --- HLS Stream Depths ---
    "rec_stream_depth":  2,
    "pass_stream_depth": 8,
    "enc_stream_depth":  8,
    "len_streams_depth": 512,
    "output_stream_depth_mult": 2,  # multiplier for WRITE_BURSTLEN
}


## -----------------------------------------------------------------------------
# Generator: serialize.h
# -----------------------------------------------------------------------------
# Exports hardware-level pipeline parameters to the host application to ensure
# memory allocations align exactly with the FPGA kernel's internal boundaries.
def generate_serialize_h(params):
    """Generate the serialize.h header file."""
    import math
    blk_size_log = params["blk_size_log"]
    block_size = 1 << blk_size_log
    
    lefbl = int(math.log2(params["ext_fifo_burstlen"])) + 1
    lefbn = int(math.log2(params["ext_fifo_burstnum"]))
    write_buffer_size = params["write_burstlen"] * params["output_stream_depth_mult"]
    len_stream_count = params["max_stack_depth"] - 1

    process_cases = ""
    for i in range(1, len_stream_count + 1):
        process_cases += f"        case {i}: len_streams[{i-1}].write(nested_payload_size); break; \\\n"
    
    flush_cases = ""
    for i in range(1, len_stream_count + 1):
        flush_cases += f"        case {i}: real_len = len_streams[{i-1}].read(); break; \\\n"

    return f"""\
#ifndef _SERIALIZE_H
#define _SERIALIZE_H

#include <ap_int.h>

const int NUM_PES = {params["num_pes"]};

/* 
 * AXI4 Write Burst Length for the global memory interface. 
 * Tuned for HBM bandwidth efficiency on the target platform (e.g., U55C).
 */
const int WRITE_BURSTLEN = {params["write_burstlen"]};
const int WRITE_BUFFER_SIZE = {write_buffer_size};

/*
 * Depth of the external field FIFO. Sized to safely absorb the bursty 
 * generation of variable-length fields before they are written to HBM.
 */
const int EXT_FIFO_SIZE = {params["ext_fifo_size"]};
const int EXT_FIFO_BURSTLEN = {params["ext_fifo_burstlen"]};
const int EXT_FIFO_BURSTNUM = {params["ext_fifo_burstnum"]};
const int EXT_FIFO_LEN_DEPTH = {params["ext_fifo_len_depth"]};
const int LEFBL = {lefbl};
const int LEFBN = {lefbn};

/* 
 * Block size configuration. 
 * Defines the sub-buffer granularity (MAX_SUBBUF_SIZE) and the boundary 
 * offset where synchronization flags (FLAG_OFFSET) are injected into the 
 * data stream for host-side polling.
 */
const int BLK_SIZE_LOG = {blk_size_log};
const int BLOCK_SIZE = 1 << BLK_SIZE_LOG;
const int FLAG_OFFSET = BLOCK_SIZE - 16;
const int MAX_SUBBUF_SIZE = BLOCK_SIZE;

/*
 * Global constants and stream depths.
 */
const int SUBLEN = {params["sublen"]};
using sublen_type = ap_uint<SUBLEN>;

const int MAX_STACK_DEPTH = {params["max_stack_depth"]};
const int LEN_STREAM_COUNT = {len_stream_count};

// Stream Depths
const int REC_STREAM_DEPTH = {params["rec_stream_depth"]};
const int PASS_STREAM_DEPTH = {params["pass_stream_depth"]};
const int ENC_STREAM_DEPTH = {params["enc_stream_depth"]};
const int LEN_STREAMS_DEPTH = {params["len_streams_depth"]};

/*
 * Auto-generated switch statements for Stack Process and Flush
 */
#define STACK_PROCESS_SWITCH(stack_ptr, nested_payload_size, len_streams) \\
    switch(stack_ptr) {{ \\
{process_cases}        default: break; \\
    }}

#define STACK_FLUSH_SWITCH(stack_ptr, real_len, len_streams) \\
    switch(stack_ptr) {{ \\
{flush_cases}        default: real_len = 0; break; \\
    }}

#endif
"""


# -----------------------------------------------------------------------------
# Generator: host.cpp
# -----------------------------------------------------------------------------
def generate_host_cpp(params):
    """Generate the host.cpp source file."""
    num_pes = params["num_pes"]
    max_pir_bytes = params["max_pir_size_mb"] * 1024 * 1024

    return f"""\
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

#define NUM_PES {num_pes}
#define ALIGNMENT {params["alignment"]}      

const u32 NUM_ITER = {params["num_iter"]}; 

// DMA Alignment and Buffer Sizes
const size_t DMA_ALIGNMENT = {params["dma_alignment"]};
const size_t MAX_PIR_SIZE = {params["max_pir_size_mb"]} * 1024 * 1024; // {params["max_pir_size_mb"]}MB
const size_t PIR_SIZE_PER_ITER = MAX_PIR_SIZE/NUM_PES;
const size_t PAGE_SIZE_2MB = 2 * 1024 * 1024;

/* 
 * CXL Hardware Parameters & Transfer Time Calculation
 * ---------------------------------------------------
 * Used to model hypothetical CXL transfer latencies based on the 
 * serialized data size. These are standard PCIe/CXL specification baselines.
 */
struct CXLParams {{
    std::string version;
    double effective_bw_gbps;
    double polling_ns;
    double l_acc_ns;
    double l_ats_ns;
}};

//const CXLParams cxl20 = {{"CXL 2.0", 53.4,  500.0, 700.0, 1000.0}};
//const CXLParams cxl30 = {{"CXL 3.0", 101.9, 500.0, 700.0, 1000.0}};
const CXLParams cxl40 = {{"CXL 4.0", 195.5, 500.0, 675.0, 1000.0}};

// CXL Transfer Latency (ms)
double calc_cxl_transfer_ms(size_t total_bytes, size_t max_bytes_among_pes, const CXLParams& cxl) {{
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
}};

/* 
 * Data Structures and Helper Functions
 * ------------------------------------
 * Manages the memory layout and execution state of each Processing Element (PE).
 */
struct JobRecord {{ 
    int original_idx; 
    size_t size; 
    size_t offset; 
}};

struct PEContext {{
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
}};

size_t get_aligned_size(size_t size) {{ 
    return (size == 0) ? ALIGNMENT : (size + ALIGNMENT - 1) / ALIGNMENT * ALIGNMENT; 
}}

double get_event_duration_ms(const cl::Event& event) {{
    cl_ulong start, end;
    event.getProfilingInfo(CL_PROFILING_COMMAND_START, &start);
    event.getProfilingInfo(CL_PROFILING_COMMAND_END, &end);
    return (double)(end - start) * 1e-6;
}}

size_t get_file_size(const std::string& filename) {{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    return file ? (size_t)file.tellg() : 0;
}}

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
                               u32 iter, PirPass pass = PIR_PASS_ALL) {{
    const bool do_header = (pass != PIR_PASS_DATA);   // padding: constant zeros
    const bool do_data   = (pass != PIR_PASS_HEADER); // flags: only once payload is valid

    auto t_start = std::chrono::high_resolution_clock::now();

    #pragma omp parallel num_threads(NUM_PES)
    {{
        int p = omp_get_thread_num();
        auto& ctx = pe_ctx[p];

        u8* base_ptr = ctx.in_ptr + PIR_SIZE_PER_ITER * iter;
        u8* current_ptr = base_ptr;

        for(size_t i = 0; i < ctx.job_indices.size(); ++i) {{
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
            if (do_data && prev_idx_align != new_idx_align) {{
                publish_flag(base_ptr, prev_idx_align * BLOCK_SIZE + FLAG_OFFSET, 1);
            }}

            if (ctx.records.size() < ctx.job_indices.size()) {{
                ctx.records.push_back({{idx, msg_size, start_offset}});
            }}
        }}

		//processes half-filled blocks
        ctx.valid_size = current_ptr - base_ptr;
        if (ctx.valid_size > PIR_SIZE_PER_ITER) {{
            std::cerr << "[ERROR] PE " << p << " buffer overflow! valid_size: " << ctx.valid_size << " > PIR_SIZE_PER_ITER: " << PIR_SIZE_PER_ITER << "\\n";
        }}

        size_t bytes_in_current_block = ctx.valid_size % BLOCK_SIZE;
        if (bytes_in_current_block > 0) {{
            size_t pad_to_block = BLOCK_SIZE - bytes_in_current_block;
            if (do_header) std::memset(current_ptr, 0, pad_to_block);

            size_t prev_idx = (current_ptr - base_ptr) >> BLK_SIZE_LOG;
            current_ptr += pad_to_block;
            size_t new_idx = (current_ptr - base_ptr) >> BLK_SIZE_LOG;

            if (do_data && prev_idx != new_idx) {{
                publish_flag(base_ptr, prev_idx * BLOCK_SIZE + FLAG_OFFSET, 1);
            }}

            ctx.valid_size = current_ptr - base_ptr;
        }}

        if (do_data) {{
            size_t final_idx = (current_ptr - base_ptr) >> BLK_SIZE_LOG;
            publish_flag(base_ptr, final_idx * BLOCK_SIZE + FLAG_OFFSET, 2);
        }}
    }}

    auto t_end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(t_end - t_start).count();
}}


/*
 * Main Execution
 * --------------
 * Entry point for the ProtoXL host application.
 * Manages workload registration, OpenCL device setup, memory allocation,
 * and the orchestration of the producer-consumer execution model.
 */
int main(int argc, char** argv) {{
    omp_set_num_threads(NUM_PES);
    
    if (argc < 2) {{
        std::cout << "Usage: " << argv[0] << " <xclbin> [benchmark_name]" << std::endl;
        return EXIT_FAILURE;
    }}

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
    else {{
        std::cerr << "Error: Unknown benchmark suite '" << target_benchmark << "'" << std::endl;
        return 1;
    }}

    /* Map workloads to PEs evenly to balance the serialization load */
    std::vector<PEContext> pe_ctx(NUM_PES);
    for(size_t i = 0; i < active_workloads.size(); ++i) {{
        pe_ctx[i % NUM_PES].job_indices.push_back(i);
    }}
    size_t ext_fifo_bytes = EXT_FIFO_SIZE * 64;
    
    /* 2. OpenCL Context & Device Initialization */
    cl_int err;
    auto devices = xcl::get_xil_devices();
    if(devices.empty()) {{ return EXIT_FAILURE; }}

    cl::Device target_device;
    for (const auto& d : devices) {{
        if (d.getInfo<CL_DEVICE_NAME>().find("{params["target_device_name"]}") != std::string::npos) {{
            target_device = d; break;
        }}
    }} 
    
    cl::Context context(target_device, nullptr, nullptr, nullptr, &err);
    cl::CommandQueue q(context, target_device, CL_QUEUE_PROFILING_ENABLE | CL_QUEUE_OUT_OF_ORDER_EXEC_MODE_ENABLE, &err);
    auto fileBuf = xcl::read_binary_file(xclbin);
    cl::Program::Binaries bins{{{{fileBuf.data(), fileBuf.size()}}}};
    cl::Program program(context, {{target_device}}, bins, nullptr, &err);
    std::vector<cl::Kernel> krnls(NUM_PES);
    for(int p = 0; p < NUM_PES; p++) {{
        std::string cu_name = "protoxl:{{protoxl_" + std::to_string(p+1) + "}}";
        krnls[p] = cl::Kernel(program, cu_name.c_str(), &err);
    }}

    std::vector<cl::Buffer> cl_in_bufs(NUM_PES), cl_out_bufs(NUM_PES), cl_ext_bufs(NUM_PES);

    for(int p = 0; p < NUM_PES; p++) {{
        auto& ctx = pe_ctx[p];
        
        // Input buffer
        cl_mem_ext_ptr_t in_ext = {{0}}; 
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

        cl_mem_ext_ptr_t out_ext = {{0}}; 
        out_ext.param = krnls[p].get(); 
        out_ext.flags = 1; // kernel arg for out
        out_ext.obj = pe_ctx[p].out_ptr;
        
        cl_mem_ext_ptr_t ext_ext = {{0}}; 
        ext_ext.param = krnls[p].get(); 
        ext_ext.flags = 2; // kernel arg for ext_read
        ext_ext.obj = pe_ctx[p].ext_fifo_ptr;

        cl_out_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY | CL_MEM_EXT_PTR_XILINX, PIR_SIZE_PER_ITER*NUM_ITER, &out_ext, &err);
        cl_ext_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_WRITE | CL_MEM_EXT_PTR_XILINX, ext_fifo_bytes, &ext_ext, &err);
	  
	for(int idx : ctx.job_indices) {{
            void* w = active_workloads[idx].create_wrapper();
            active_workloads[idx].exec_reserve(w);
            ctx.wrappers.push_back(w);
        }}
    }}

    // Set Kernel Arguments
    for(int p = 0; p < NUM_PES; p++) {{
        krnls[p].setArg(0, cl_in_bufs[p]);  
        krnls[p].setArg(1, cl_out_bufs[p]); 
        krnls[p].setArg(2, cl_ext_bufs[p]); 
        krnls[p].setArg(3, cl_ext_bufs[p]); 
        krnls[p].setArg(4, (u32)BLK_SIZE_LOG);
        krnls[p].setArg(5, (u32)(PIR_SIZE_PER_ITER / 16));
        krnls[p].setArg(6, NUM_ITER);
    }}

    std::vector<cl::Memory> initial_objs;
    for(int p = 0; p < NUM_PES; p++) {{
        initial_objs.push_back(cl_out_bufs[p]);
        initial_objs.push_back(cl_ext_bufs[p]);
    }}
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
    std::cout << "[Host] Pre-filling PIR header lanes...\\n";
    auto t_hdr_start = std::chrono::high_resolution_clock::now();
    total_hdr_ms += populate_pir_overlapped(pe_ctx, active_workloads, 0, PIR_PASS_HEADER);

 
    #pragma omp parallel num_threads(NUM_PES)
    {{
        int p = omp_get_thread_num();
        auto& ctx = pe_ctx[p];
        u8* templ = ctx.in_ptr;              // region 0 == the header template
        size_t templ_size = ctx.valid_size;  // block-aligned by the header pass

        /* The header pass deliberately leaves sync flags unwritten. Zero them in
           the template so the replicated regions start from a known state
           instead of inheriting whatever the mapped buffer came up with. */
        for (size_t off = 0; off < templ_size; off += BLOCK_SIZE) {{
            std::memset(templ + off + FLAG_OFFSET, 0, 16);
        }}

        for (u32 iter = 1; iter < NUM_ITER; iter++) {{
            std::memcpy(ctx.in_ptr + PIR_SIZE_PER_ITER * iter, templ, templ_size);
        }}
    }}
    auto t_hdr_end = std::chrono::high_resolution_clock::now();
    total_hdr_ms += std::chrono::duration<double, std::milli>(t_hdr_end - t_hdr_start).count();

    std::cout << "[Host] Running Overlapped Mode...\\n";

       for (u32 iter = 0; iter < NUM_ITER; iter++) {{
         total_fill_ms += populate_pir_overlapped(pe_ctx, active_workloads, iter, PIR_PASS_DATA);
    }}

    std::chrono::high_resolution_clock::time_point t_start = std::chrono::high_resolution_clock::now();

    for(int p = 0; p < NUM_PES; p++) {{
        q.enqueueTask(krnls[p], nullptr, &ev_krnls[p]);
    }}

    q.finish(); 

    std::chrono::high_resolution_clock::time_point t_end = std::chrono::high_resolution_clock::now();
    total_e2e_ms = std::chrono::duration<double, std::milli>(t_end - t_start).count();

    for(int p = 0; p < NUM_PES; p++) {{
        double d = get_event_duration_ms(ev_krnls[p]);
        if(d > total_krnl_ms) total_krnl_ms = d;
    }}


    // 4. Verification & Reporting
    std::cout << "[Host] Migrating results back to Host...\\n";
    std::vector<cl::Memory> out_objs(cl_out_bufs.begin(), cl_out_bufs.end());
    q.enqueueMigrateMemObjects(out_objs, CL_MIGRATE_MEM_OBJECT_HOST);
    q.finish();
        
    std::cout << "\\n[Host] Verifying results...\\n";
        bool global_pass = true;
        std::string base_path = "../testbench/sw/" + target_benchmark + "/results/";
        
        size_t total_input_bytes = 0;
        size_t total_output_bytes = 0;

        for(int p = 0; p < NUM_PES; p++) {{
            //if (pe_ctx[p].records.empty()) continue;
            
            // Read first 4 bytes
            u32 fpga_out_blocks = *((u32*)pe_ctx[p].out_ptr);
            size_t fpga_out_bytes = fpga_out_blocks * 16;
            
            size_t current_out_offset = 16; // Skip the 16-byte header
            
            for(const auto& record : pe_ctx[p].records) {{
                std::string name = active_workloads[record.original_idx].name;
                std::string golden_filename = base_path + target_benchmark + "_" + name + "_0.bin";
                size_t actual_golden_size = get_file_size(golden_filename);
                
                // Use golden file size as the expected output region size for each workload
                // This correctly handles multiple workloads per PE (their outputs are concatenated)
                size_t region_size = actual_golden_size;
                if (region_size == 0) {{
                    // Fallback: if no golden, use equal share of PE output
                    size_t jobs_in_pe = pe_ctx[p].records.size();
                    region_size = (jobs_in_pe > 0) ? (fpga_out_bytes / jobs_in_pe) : fpga_out_bytes;
                }}

                // Byte -> MB
                double input_mb = record.size / (1024.0 * 1024.0);
                double output_mb = region_size / (1024.0 * 1024.0);

                std::cout << "[PE " << p << "] Workload: " << std::left << std::setw(20) << name 
                          << " | Input Size: " << std::fixed << std::setprecision(2) << std::setw(8) << input_mb << " MB"
                          << " | Output Size: " << std::fixed << std::setprecision(2) << std::setw(8) << output_mb << " MB\\n";

                
                total_input_bytes += record.size;
                total_output_bytes += region_size;

                u8* start_ptr = pe_ctx[p].out_ptr + current_out_offset;
                
                std::vector<u8, aligned_allocator<u8>> result_slice;
                result_slice.assign(start_ptr, start_ptr + region_size);

                // Save output to outputs/ for inspection
                active_workloads[record.original_idx].saver(result_slice, 0, region_size);

                if(!active_workloads[record.original_idx].verifier(result_slice, 0, region_size)) {{
                    global_pass = false;
                }}
                current_out_offset += region_size;
            }}
        }}

    
        double total_input_mb = total_input_bytes / (1024.0 * 1024.0);
        double total_output_mb = total_output_bytes / (1024.0 * 1024.0);

        std::cout << "------------------------------------------------------\\n";
        std::cout << "[Total] All PEs Combined " 
                  << "| Input Size: " << std::fixed << std::setprecision(2) << std::setw(8) << total_input_mb << " MB "
                  << "| Output Size: " << std::fixed << std::setprecision(2) << std::setw(8) << total_output_mb << " MB\\n";
        std::cout << "------------------------------------------------------\\n";

        size_t max_valid_size = 0, total_valid_size = 0;
        for(int p = 0; p < NUM_PES; p++) {{
            max_valid_size = std::max(max_valid_size, pe_ctx[p].valid_size);
            total_valid_size += pe_ctx[p].valid_size;
        }}
            
        // Calculate average times per iteration
        double avg_krnl_ms = total_krnl_ms / NUM_ITER;
        double avg_fill_ms = total_fill_ms / NUM_ITER;
        //double avg_valid_size = (double)total_valid_size / NUM_ITER;
        //double avg_e2e_ms = total_e2e_ms / NUM_ITER;
        //double throughput_gbps = total_output_bytes / (avg_e2e_ms * 1000000.0);

        // Transfer Time
        double cxl40_trans_ms = calc_cxl_transfer_ms(total_valid_size, max_valid_size, cxl40);

        // Overlapped Run Time: max(Set Time, CXL Transfer, Serialize Time)
        double run_time_cxl40 = std::max({{avg_fill_ms, cxl40_trans_ms, avg_krnl_ms}});
        double throughput_cxl40_gbps = total_output_bytes / (run_time_cxl40 * 1000000.0);


        std::cout << "\\n======================================================\\n";
        std::cout << "                 Performance Summary                      \\n";
        std::cout << std::left << std::setw(30) << "Total Input Size" << ": " << std::fixed << std::setprecision(4) << total_input_mb << " MB\\n";
        std::cout << std::left << std::setw(30) << "Total Output Size" << ": " << std::fixed << std::setprecision(4) << total_output_mb << " MB\\n";
        std::cout << std::left << std::setw(30) << "Iterations" << ": " << NUM_ITER << "\\n";
        std::cout << std::left << std::setw(30) << "PIR Population Time (Avg)" << ": " << avg_fill_ms << " ms\\n";
        std::cout << std::left << std::setw(30) << "PIR Transfer Time (CXL 4.0)" << ": " << cxl40_trans_ms << " ms\\n";
        std::cout << "======================================================\\n";

        bool has_records = false;
        for (int p = 0; p < NUM_PES; p++) {{
            if (!pe_ctx[p].records.empty()) has_records = true;
        }}

        if (global_pass && has_records) std::cout << "\\n[TEST PASSED]\\n";
        else if (!has_records) std::cout << "\\n[TEST FAILED] (No records to verify! Did you skip populate_pir?)\\n";
        else std::cout << "\\n[TEST FAILED]\\n";

    for(int p = 0; p < NUM_PES; p++) {{
        for(size_t i = 0; i < pe_ctx[p].job_indices.size(); ++i) {{
            active_workloads[pe_ctx[p].job_indices[i]].delete_wrapper(pe_ctx[p].wrappers[i]);
        }}
        if(pe_ctx[p].out_ptr) free(pe_ctx[p].out_ptr);
        if(pe_ctx[p].ext_fifo_ptr) free(pe_ctx[p].ext_fifo_ptr);
    }}
    return 0;
}}
"""



# ============================================================================
# Generator: makefile_us_alveo.mk
# ============================================================================
def generate_makefile(params):
    """Generate makefile_us_alveo.mk with PE-count-dependent HBM mappings."""
    num_pes = params["num_pes"]
    platform = params["platform"]
    kernel_freq = params["kernel_freq_mhz"]

    # Build the PE name list: protoxl_1, protoxl_2, ..., protoxl_N
    pe_names = [f"protoxl_{i+1}" for i in range(num_pes)]
    pe_names_str = ",".join(pe_names)

    # Build HBM SP mapping lines (2 HBM banks per PE)
    sp_lines = []
    for i in range(num_pes):
        pe_name = pe_names[i]
        hbm_host = i * 2
        hbm_ext = i * 2 + 1
        sp_lines.append(f"# --- PE {i} ---")
        sp_lines.append(f"VPP_FLAGS += --connectivity.sp {pe_name}.in:HBM[{hbm_host}]")
        sp_lines.append(f"VPP_FLAGS += --connectivity.sp {pe_name}.out:HBM[{hbm_host}]")
        sp_lines.append(f"VPP_FLAGS += --connectivity.sp {pe_name}.ext_read:HBM[{hbm_ext}]")
        sp_lines.append(f"VPP_FLAGS += --connectivity.sp {pe_name}.ext_write:HBM[{hbm_ext}]")
        sp_lines.append("")

    sp_block = "\n".join(sp_lines)

    return f"""\

# AUTO-GENERATED by generate_hw.py (NUM_PES={num_pes})

############################## Help Section ##############################
ifneq ($(findstring Makefile, $(MAKEFILE_LIST)), Makefile)
help:
\t$(ECHO) "Makefile Usage:"
\t$(ECHO) "  make all TARGET=<sw_emu/hw_emu/hw> PLATFORM=<FPGA platform>"
\t$(ECHO) "      Command to generate the design for specified Target and Shell."
\t$(ECHO) ""
\t$(ECHO) "  make run TARGET=<sw_emu/hw_emu/hw> PLATFORM=<FPGA platform>"
\t$(ECHO) "      Command to run application in emulation."
\t$(ECHO) ""
\t$(ECHO) "  make build TARGET=<sw_emu/hw_emu/hw> PLATFORM=<FPGA platform>"
\t$(ECHO) "      Command to build xclbin application."
\t$(ECHO) ""
\t$(ECHO) "  make clean "
\t$(ECHO) "      Command to remove the generated non-hardware files."
\t$(ECHO) ""
\t$(ECHO) "  make cleanall"
\t$(ECHO) "      Command to remove all the generated files."
\t$(ECHO) ""

endif

# -----------------------------------------------------------------------------
# Project Environment & Hardware Targets
# -----------------------------------------------------------------------------
# Supports sw_emu (Software Emulation), hw_emu (Hardware Emulation), and 
# hw (Hardware Synthesis). Default is 'hw'.
TARGET := hw
VPP_LDFLAGS :=

ifeq ($(TARGET), rs)
override TARGET := hw
RS_FLOW := 1
endif

include ./utils.mk

TEMP_DIR := ./_x.$(TARGET).$(XSA)
BUILD_DIR := ./build_dir.$(TARGET).$(XSA)

LINK_OUTPUT := $(BUILD_DIR)/protoxl.link.xclbin
PACKAGE_OUT = ./package.$(TARGET)

# Support uppercase BENCHMARK for user convenience
ifdef BENCHMARK
Benchmark = $(BENCHMARK)
endif
Benchmark ?= bench0

VPP_PFLAGS := 

RS_XCLBIN := rapidstream/protoxl_{platform}.xclbin

ifeq ($(RS_FLOW), 1)
CMD_ARGS = rapidstream/*.xclbin $(Benchmark)
else
CMD_ARGS = $(BUILD_DIR)/protoxl.xclbin $(Benchmark)
endif

#include ./config.mk

CXXFLAGS += -I$(XILINX_XRT)/include -I$(XILINX_VIVADO)/include -Wall -O3 -std=c++1y
#CXXFLAGS += -g
LDFLAGS += -L$(XILINX_XRT)/lib -pthread -lOpenCL

########################## Checking if PLATFORM in allowlist #######################
PLATFORM_BLOCKLIST += nodma 

# -----------------------------------------------------------------------------
# Host Application Build Settings
# -----------------------------------------------------------------------------
# Compiles the host application with OpenMP enabled to drive multiple FPGA PEs 
# concurrently via multi-threading.
#Custom
CXXFLAGS += -I../testbench/hw/$(Benchmark)
CXXFLAGS += -I./src
CXXFLAGS += -DENABLE_$(Benchmark)
CXXFLAGS += -fopenmp

#Include Required Host Source Files
CXXFLAGS += -I$(XF_PROJ_ROOT)/common/includes/xcl2
HOST_SRCS += $(XF_PROJ_ROOT)/common/includes/xcl2/xcl2.cpp ./src/host.cpp ./src/benchmark_registry.cpp

CXXFLAGS +=-I/opt/Xilinx/Vitis_HLS/2023.2/include/


# Host compiler global settings
CXXFLAGS += -fmessage-length=0
LDFLAGS += -lrt -lstdc++ 

ifeq ($(TARGET), hw)
ifndef RS_FLOW
VPP_LDFLAGS += --kernel_frequency {kernel_freq}
#VPP_LDFLAGS += --vivado.prop run.impl_1.strategy=Performance_Explore
VPP_LDFLAGS += --vivado.prop run.impl_1.strategy=Congestion_SpreadLogic_high
endif
endif

ifeq ($(TARGET),$(filter $(TARGET),hw_emu))
#VPP_LDFLAGS += --kernel_frequency {kernel_freq}
#VPP_LDFLAGS += --clock.defaultFreqHz {kernel_freq * 1000000} 
endif

# -----------------------------------------------------------------------------
# Vitis Kernel (v++) Compiler Variables
# -----------------------------------------------------------------------------
# Configures the kernel operating frequency and maps individual PE memory ports 
# directly to dedicated HBM channels to maximize parallel bandwidth.
# Kernel compiler global settings
VPP_FLAGS += --save-temps 


EXECUTABLE = ./serialize_$(Benchmark)
EMCONFIG_DIR = $(TEMP_DIR)

##DDR mapping
VPP_LDFLAGS += --connectivity.nk protoxl:{num_pes}:{pe_names_str}

{sp_block}
# -----------------------------------------------------------------------------
# Top-Level Build Targets
# -----------------------------------------------------------------------------
.PHONY: all clean cleanall docs emconfig

BUILD ?= 0

ifeq ($(BUILD), 1)
ifeq ($(RS_FLOW), 1)
all: check-platform check-device check-vitis $(EXECUTABLE) $(RS_XCLBIN)
else
all: check-platform check-device check-vitis $(EXECUTABLE) $(BUILD_DIR)/protoxl.xclbin emconfig
endif
else
all: check-platform check-device check-vitis $(EXECUTABLE)
\t@echo "INFO: If you want to generate the xclbin from scratch, make build"
endif

ifeq ($(RS_FLOW), 1)
build: check-vitis check-device $(RS_XCLBIN)
else
build: check-vitis check-device $(BUILD_DIR)/protoxl.xclbin
endif

.PHONY: host
host: $(EXECUTABLE)

.PHONY: xclbin
xclbin: build

$(RS_XCLBIN): $(TEMP_DIR)/protoxl.xo
\trapidstream rs_u55c.py


# -----------------------------------------------------------------------------
# Hardware Synthesis & RapidStream Routing
# -----------------------------------------------------------------------------
# Compiles the C++ HLS kernel into .xo, then links and routes. When RS_FLOW=1, 
# RapidStream is invoked to optimize the physical placement across U55C SLRs.
$(TEMP_DIR)/protoxl.xo: src/protoxl.cpp
\tmkdir -p $(TEMP_DIR)
\tv++ -c $(VPP_FLAGS) -t $(TARGET) --platform $(PLATFORM)   -k protoxl --temp_dir $(TEMP_DIR)  -I'$(<D)' -o'$@' '$<'

$(BUILD_DIR)/protoxl.xclbin: $(TEMP_DIR)/protoxl.xo
\tmkdir -p $(BUILD_DIR)
\tv++ -l $(VPP_FLAGS) $(VPP_LDFLAGS) -t $(TARGET) --platform $(PLATFORM) --temp_dir $(TEMP_DIR) -o'$(LINK_OUTPUT)' $(+)
\tv++ -p $(LINK_OUTPUT) $(VPP_FLAGS) -t $(TARGET) --platform $(PLATFORM) --package.out_dir $(PACKAGE_OUT) -o $(BUILD_DIR)/protoxl.xclbin

# -----------------------------------------------------------------------------
# Host Compilation
# -----------------------------------------------------------------------------

$(EXECUTABLE): $(HOST_SRCS) | check-xrt
\t\tg++ -o $@ $^ $(CXXFLAGS) $(LDFLAGS)

emconfig:$(EMCONFIG_DIR)/emconfig.json
$(EMCONFIG_DIR)/emconfig.json:
\temconfigutil --platform $(PLATFORM) --od $(EMCONFIG_DIR)
 


# -----------------------------------------------------------------------------
# Execution & Emulation Workflows
# -----------------------------------------------------------------------------
# Manages execution and automatically bridges emconfig.json for XRT emulation.
ifeq ($(Benchmark),table3)
# ── Table 3: Combined HW + HW_EMU Report ──────────────────────────────────────
# Runs all benchmarks on real HW (PIR Population, CXL Transfer, Kernel Time)
# then optionally on HW_EMU (RTL kernel time from profile_kernels.csv),
# and merges both into a unified Table 3 via the Python report generator.
TABLE3_BENCHMARKS := bench0 bench1 bench2 bench3 bench4 bench5 gnutella tinystories lobster web legal stackoverflow

run:
\t@echo "╔══════════════════════════════════════════════════════════╗"
\t@echo "║  Table 3 Report: Running all benchmarks on HW + HW_EMU   ║"
\t@echo "╚══════════════════════════════════════════════════════════╝"
\t@echo ""
\t@echo "━━━ Phase 1/2: Running on HW (real FPGA) ━━━"
\t@$(MAKE) run TARGET=hw BENCHMARK=all
\t@echo ""
\t@echo "━━━ Phase 2/2: Running on HW_EMU (RTL simulation) ━━━"
\t@for b in $(TABLE3_BENCHMARKS); do \\
\t\tmkdir -p reports/$$b/hw_emu; \\
\t\techo "======================================================"; \\
\t\techo "Running HW_EMU Benchmark: $$b"; \\
\t\techo "======================================================"; \\
\t\t$(MAKE) run TARGET=hw_emu Benchmark=$$b > reports/$$b/hw_emu/make.log 2>&1; \\
\t\tLATEST_RUN=$$(ls -td .run/*/hw_emu 2>/dev/null | head -1); \\
\t\tif [ -n "$$LATEST_RUN" ]; then \\
\t\t\tPROFILE=$$(find $$LATEST_RUN -name "profile_kernels.csv" 2>/dev/null | head -1); \\
\t\t\tif [ -n "$$PROFILE" ]; then \\
\t\t\t\tcp "$$PROFILE" reports/$$b/hw_emu/profile_kernels.csv; \\
\t\t\t\techo "[INFO] Copied profile_kernels.csv -> reports/$$b/hw_emu/"; \\
\t\t\tfi \\
\t\tfi \\
\tdone
\t@echo ""
\t@echo "━━━ Generating Table 3 Report ━━━"
\t@python3 generate_table3.py --reports-dir reports --output reports/table3/table3_report
\t@echo ""
\t@echo "╔══════════════════════════════════════════════════════════╗"
\t@echo "║  Table 3 complete! See reports/table3/table3_report.*    ║"
\t@echo "╚══════════════════════════════════════════════════════════╝"

else ifeq ($(Benchmark),all)
BENCHMARKS := bench0 bench1 bench2 bench3 bench4 bench5 gnutella tinystories lobster web legal stackoverflow  

run:
\t@for b in $(BENCHMARKS); do \\
\t\tmkdir -p reports/$$b/$(TARGET); \\
\t\techo "======================================================"; \\
\t\techo "Running Benchmark: $$b on $(TARGET)"; \\
\t\techo "======================================================"; \\
\t\t$(MAKE) run TARGET=$(TARGET) Benchmark=$$b > reports/$$b/$(TARGET)/make.log 2>&1; \\
\t\techo "Performance Summary for $$b ($(TARGET)):" > reports/$$b/$(TARGET)/summary.txt; \\
\t\tgrep -B 1 -A 9 "Performance Summary" reports/$$b/$(TARGET)/run.log >> reports/$$b/$(TARGET)/summary.txt || echo "Run failed or no summary" >> reports/$$b/$(TARGET)/summary.txt; \\
\t\tcat reports/$$b/$(TARGET)/summary.txt; \\
\tdone
\t@echo "======================================================"
\t@echo " Aggregating all summaries into reports/total_summary_$(TARGET).txt"
\t@echo "======================================================"
\t@rm -f reports/total_summary_$(TARGET).txt
\t@for b in $(BENCHMARKS); do \\
\t\tif [ -f reports/$$b/$(TARGET)/summary.txt ]; then \\
\t\t\tcat reports/$$b/$(TARGET)/summary.txt >> reports/total_summary_$(TARGET).txt; \\
\t\t\techo "" >> reports/total_summary_$(TARGET).txt; \\
\t\tfi \\
\tdone
\t@echo "All benchmark runs completed! Check reports/total_summary_$(TARGET).txt"

else
ifeq ($(TARGET),$(filter $(TARGET),sw_emu hw_emu))
run: all emconfig
\t$(MAKE) -C ../testbench/sw/$(Benchmark) all
	cp -rf $(EMCONFIG_DIR)/emconfig.json .
	@mkdir -p reports/$(Benchmark)/$(TARGET)
	@if [ -f "$(BUILD_DIR)/protoxl.xclbin" ]; then \
		echo "INFO: Using bitstream from $(BUILD_DIR)/protoxl.xclbin"; \
		XCL_EMULATION_MODE=$(TARGET) $(EXECUTABLE) $(BUILD_DIR)/protoxl.xclbin $(Benchmark) | tee reports/$(Benchmark)/$(TARGET)/run.log; \
	elif [ -f "$(RS_XCLBIN)" ]; then \
		echo "INFO: Using bitstream from $(RS_XCLBIN)"; \
		XCL_EMULATION_MODE=$(TARGET) $(EXECUTABLE) $(RS_XCLBIN) $(Benchmark) | tee reports/$(Benchmark)/$(TARGET)/run.log; \
	elif [ -f "pre-built-bitstream/$(TARGET)/protoxl.xclbin" ]; then \
		echo "INFO: Using bitstream from pre-built-bitstream/$(TARGET)/protoxl.xclbin"; \
		XCL_EMULATION_MODE=$(TARGET) $(EXECUTABLE) pre-built-bitstream/$(TARGET)/protoxl.xclbin $(Benchmark) | tee reports/$(Benchmark)/$(TARGET)/run.log; \
	else \
		echo "WARNING: protoxl.xclbin not found in build or pre-built-bitstream/$(TARGET)."; \
	fi
else
run: all
\t$(MAKE) -C ../testbench/sw/$(Benchmark) all
	@mkdir -p reports/$(Benchmark)/$(TARGET)
	@if [ -f "$(BUILD_DIR)/protoxl.xclbin" ]; then \
		echo "INFO: Using bitstream from $(BUILD_DIR)/protoxl.xclbin"; \
		$(EXECUTABLE) $(BUILD_DIR)/protoxl.xclbin $(Benchmark) | tee reports/$(Benchmark)/$(TARGET)/run.log; \
	elif [ -f "$(RS_XCLBIN)" ]; then \
		echo "INFO: Using bitstream from $(RS_XCLBIN)"; \
		$(EXECUTABLE) $(RS_XCLBIN) $(Benchmark) | tee reports/$(Benchmark)/$(TARGET)/run.log; \
	elif [ -f "pre-built-bitstream/$(TARGET)/protoxl.xclbin" ]; then \
		echo "INFO: Using bitstream from pre-built-bitstream/$(TARGET)/protoxl.xclbin"; \
		$(EXECUTABLE) pre-built-bitstream/$(TARGET)/protoxl.xclbin $(Benchmark) | tee reports/$(Benchmark)/$(TARGET)/run.log; \
	else \
		echo "WARNING: protoxl.xclbin not found in build or pre-built-bitstream/$(TARGET)."; \
	fi
endif
endif

.PHONY: test
test: $(EXECUTABLE)
ifeq ($(TARGET),$(filter $(TARGET),sw_emu hw_emu))
\tXCL_EMULATION_MODE=$(TARGET) $(EXECUTABLE) $(CMD_ARGS)
else
\t$(EXECUTABLE) $(CMD_ARGS)
endif

# -----------------------------------------------------------------------------
# Clean-up Rules
# -----------------------------------------------------------------------------
# Cleaning stuff
clean:
\t-$(RMDIR) $(EXECUTABLE) $(XCLBIN)/{{*sw_emu*,*hw_emu*}} 
\t-$(RMDIR) profile_* TempConfig system_estimate.xtxt *.rpt *.csv 
\t-$(RMDIR) src/*.ll *v++* .Xil emconfig.json dltmp* xmltmp* *.log *.jou *.wcfg *.wdb

cleanall: clean
\t-$(RMDIR) build_dir*
\t-$(RMDIR) package.*
\t-$(RMDIR) .run .ipcache *.protoinst serialize_*
\t-$(RMDIR) _x* *xclbin.run_summary qemu-memory-_* emulation _vimage pl* start_simulation.sh *.xclbin
\t-$(RMDIR) rapidstream/
\t-$(RMDIR) logs/ xrt.run_summary
\t-$(RMDIR) reports/ outputs/ __pycache__/
"""


# -----------------------------------------------------------------------------
# Generator: link_config.ini
# -----------------------------------------------------------------------------
# Configures the XRT linker (v++) to bind HBM banks to individual PE interfaces.
def generate_link_config(params):
    """Generate link_config.ini for RapidStream connectivity."""
    num_pes = params["num_pes"]
    pe_names = [f"protoxl_{i+1}" for i in range(num_pes)]
    pe_names_str = ",".join(pe_names)

    lines = []
    lines.append("[connectivity]")
    lines.append(f"nk=protoxl:{num_pes}:{pe_names_str}")
    lines.append("")

    for i in range(num_pes):
        pe_name = pe_names[i]
        hbm_host = i * 2
        hbm_ext = i * 2 + 1
        lines.append(f"sp={pe_name}.m_axi_gmem_host:HBM[{hbm_host}]")
        lines.append(f"sp={pe_name}.m_axi_gmem_ext:HBM[{hbm_ext}]")
        lines.append("")

    return "\n".join(lines)


# -----------------------------------------------------------------------------
# Generator: rs_u55c.py
# -----------------------------------------------------------------------------
# Generates the RapidStream Design Space Exploration (DSE) script.
# This optimizes physical placement and routing across the U55C's multiple SLRs.
def generate_rs_script(params):
    """Generate RapidStream compilation script (rs_u55c.py)."""
    platform = params["platform"]
    period_ns = round(1000.0 / params["kernel_freq_mhz"], 3)
    
    return f"""\
\"\"\"
RapidStream Physical Optimization Script
----------------------------------------
Invokes the RapidStream Vitis API to explore physical implementation strategies.
Automatically extracts the generated .xo object file, maps it onto the target
device grid, and constraints the target clock frequency.
\"\"\"

__copyright__ = \"\"\"
Copyright (c) 2024 RapidStream Design Automation, Inc. and contributors.  All rights reserved.
The contributor(s) of this file has/have agreed to the RapidStream Contributor License Agreement.
\"\"\"

from rapidstream import get_u55c_vitis_device_factory, RapidStreamVitis
import os
import shutil
import glob

CURR_DIR = os.path.dirname(os.path.abspath(__file__))
RS_DIR = os.path.join(CURR_DIR, "rapidstream")

# Create a RapidStream project in the "run" directory:
rs = RapidStreamVitis(f"{{RS_DIR}}/{{os.path.basename(__file__)}}")

# Use the "{platform}" platform as the device:
u55c_factory = get_u55c_vitis_device_factory("{platform}")
rs.set_virtual_device(u55c_factory.generate_virtual_device())

# Add the design object file (".xo") to the project:
rs.add_xo_file(f"{{CURR_DIR}}/_x.hw.{platform}/protoxl.xo")

# Specify the Vitis platform and connectivity configuration:
rs.set_vitis_platform("{platform}")
rs.set_vitis_connectivity_config(f"{{CURR_DIR}}/link_config.ini")

# Set the clock target for the design:
rs.add_clock("ap_clk", period_ns={period_ns})

# Assign control and base ports
rs.assign_port_to_region("ap_clk", "SLOT_X0Y0:SLOT_X0Y0")
rs.assign_port_to_region("ap_rst_n", "SLOT_X0Y0:SLOT_X0Y0")
rs.assign_port_to_region("interrupt", "SLOT_X0Y0:SLOT_X0Y0")
rs.assign_port_to_region(".*s_axi_control_.*", "SLOT_X0Y0:SLOT_X0Y0")

# Start the RapidStream optimization process:
rs.run_dse(max_workers=2)

# Find and copy the first *.xclbin file to the rapidstream/ directory
print("DSE complete. Searching for generated .xclbin files...")
xclbin_files = glob.glob(os.path.join(RS_DIR, "**", "*.xclbin"), recursive=True)

if xclbin_files:
    print(f"Found {{len(xclbin_files)}} .xclbin file(s):")
    for f in xclbin_files:
        print(f"  - {{f}}")
        
    first_xclbin = xclbin_files[0]
    destination_path = os.path.join(RS_DIR, os.path.basename(first_xclbin))
    
    shutil.copy2(first_xclbin, destination_path)
    print(f"\\n Copied {{first_xclbin}} to {{destination_path}}")
else:
    print("Warning: No .xclbin files were generated during this run.")
"""


# ============================================================================
# Summary Printer
# ============================================================================
def print_config_summary(params):
    """Print a summary of the configuration parameters."""
    block_size = 1 << params["blk_size_log"]
    max_pir_bytes = params["max_pir_size_mb"] * 1024 * 1024
    pir_per_pe = max_pir_bytes // params["num_pes"]
    hbm_banks_needed = params["num_pes"] * 2

    print("=" * 70)
    print("  ProtoXL Hardware Code Generator - Configuration Summary")
    print("=" * 70)
    print()
    print("  [Software Parameters (Host CPU / OpenCL)]")
    print(f"    NUM_PES(threads)     = {params['num_pes']} (Number of pre-serialization Threads)")
    print(f"    NUM_ITER             = {params['num_iter']} (Kernel iterations)")
    print(f"    ALIGNMENT            = {params['alignment']}")
    print(f"    MAX_PIR_SIZE         = {params['max_pir_size_mb']} MB ({max_pir_bytes} bytes)")
    print(f"    PIR_SIZE_PER_ITER    = {pir_per_pe // (1024*1024)} MB ({pir_per_pe} bytes)")
    print(f"    DMA_ALIGNMENT        = {params['dma_alignment']}")
    print(f"    Target Device        = {params['target_device_name']}")
    print()
    print("  [Hardware Parameters (FPGA Kernel / serialize.h)]")
    print(f"    NUM_PES(PEs)         = {params['num_pes']} (Number of serialization PEs)")
    print(f"    WRITE_BURSTLEN       = {params['write_burstlen']} (AXI write burst length)")
    print(f"    EXT_FIFO_SIZE        = {params['ext_fifo_size']} (External Field Queue depth)")
    print(f"    BLK_SIZE_LOG         = {params['blk_size_log']} (BLOCK_SIZE = {block_size})")
    print(f"    FLAG_OFFSET          = {block_size - 16}")
    print(f"    MAX_SUBBUF_SIZE      = {block_size}")
    print(f"    SUBLEN               = {params['sublen']} (Sub-length field bitwidth)")
    print(f"    EXT_FIFO_BURSTLEN    = {params['ext_fifo_burstlen']}")
    print(f"    EXT_FIFO_BURSTNUM    = {params['ext_fifo_burstnum']}")
    print(f"    EXT_FIFO_LEN_DEPTH   = {params['ext_fifo_len_depth']}")
    print(f"    MAX_STACK_DEPTH      = {params['max_stack_depth']} (Max nested message stack depth)")
    print()
    print("  [Build & Connectivity Parameters]")
    print(f"    PLATFORM             = {params['platform']}")
    print(f"    KERNEL_FREQ          = {params['kernel_freq_mhz']} MHz")
    print(f"    HBM Banks Required   = {hbm_banks_needed} (PE * 2)")
    print("=" * 70)


# ============================================================================
# Validation
# ============================================================================
def validate_params(params):
    """Validate parameter constraints."""
    errors = []
    num_pes = params["num_pes"]

    if num_pes < 1 or num_pes > 16:
        errors.append(f"NUM_PES={num_pes} is out of range [1, 16]. "
                      f"U55C has 32 HBM banks, each PE uses 2 banks.")

    hbm_needed = num_pes * 2
    if hbm_needed > 32:
        errors.append(f"NUM_PES={num_pes} requires {hbm_needed} HBM banks, "
                      f"but U55C only has 32.")

    blk = params["blk_size_log"]
    if blk < 10 or blk > 20:
        errors.append(f"BLK_SIZE_LOG={blk} is out of reasonable range [10, 20].")

    if params["ext_fifo_size"] < 1024:
        errors.append(f"EXT_FIFO_SIZE={params['ext_fifo_size']} is too small (min 1024).")

    if params["write_burstlen"] < 1:
        errors.append(f"WRITE_BURSTLEN must be >= 1.")

    if params["max_pir_size_mb"] < 1:
        errors.append(f"MAX_PIR_SIZE_MB must be >= 1.")

    return errors


# -----------------------------------------------------------------------------
# File Writer
# -----------------------------------------------------------------------------
def write_file(filepath, content, dry_run=False):
    """Write content to a file, with optional dry-run mode."""
    try:
        display_path = os.path.relpath(filepath)
    except ValueError:
        display_path = filepath

    if dry_run:
        print(f"  [DRY-RUN] Would write: {display_path} ({len(content)} bytes)")
        return

    os.makedirs(os.path.dirname(filepath), exist_ok=True)
    with open(filepath, "w") as f:
        f.write(content)
    print(f"  [WRITE] {display_path} ({len(content)} bytes)")


# ============================================================================
# Main Entry Point
# ============================================================================
def main():
    parser = argparse.ArgumentParser(
        description="ProtoXL Parameterized Hardware Code Generator",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog=textwrap.dedent("""\
        Examples:
          python3 generate_hw.py --generate-config hw_config.json
          python3 generate_hw.py --config hw_config.json
        """)
    )

    # --- Core Architecture ---
    parser.add_argument("--num_pes", type=int, default=DEFAULTS["num_pes"],
                        help=f"Number of serialization PEs [1-16] (default: {DEFAULTS['num_pes']})")
    parser.add_argument("--num_iter", type=int, default=DEFAULTS["num_iter"],
                        help=f"Number of kernel iterations (default: {DEFAULTS['num_iter']})")
    parser.add_argument("--alignment", type=int, default=DEFAULTS["alignment"],
                        help=f"Memory alignment (default: {DEFAULTS['alignment']})")

    # --- Buffer & Memory ---
    parser.add_argument("--max_pir_size_mb", type=int, default=DEFAULTS["max_pir_size_mb"],
                        help=f"Total PIR buffer size in MB (default: {DEFAULTS['max_pir_size_mb']})")
    parser.add_argument("--dma_alignment", type=int, default=DEFAULTS["dma_alignment"],
                        help=f"DMA alignment (default: {DEFAULTS['dma_alignment']})")

    # --- Internal Hardware (serialize.h) ---
    parser.add_argument("--write_burstlen", type=int, default=DEFAULTS["write_burstlen"],
                        help=f"Output burst length (default: {DEFAULTS['write_burstlen']})")
    parser.add_argument("--ext_fifo_size", type=int, default=DEFAULTS["ext_fifo_size"],
                        help=f"External Field Queue (FIFO) depth (default: {DEFAULTS['ext_fifo_size']})")
    parser.add_argument("--blk_size_log", type=int, default=DEFAULTS["blk_size_log"],
                        help=f"Block size log2 (BLOCK_SIZE = 2^N) (default: {DEFAULTS['blk_size_log']})")

    # --- Build & Connectivity ---
    parser.add_argument("--platform", type=str, default=DEFAULTS["platform"],
                        help=f"Target FPGA platform (default: {DEFAULTS['platform']})")
    parser.add_argument("--kernel_freq_mhz", type=int, default=DEFAULTS["kernel_freq_mhz"],
                        help=f"Kernel clock frequency in MHz (default: {DEFAULTS['kernel_freq_mhz']})")
    parser.add_argument("--target_device_name", type=str, default=DEFAULTS["target_device_name"],
                        help=f"Device name substring for OpenCL lookup (default: {DEFAULTS['target_device_name']})")

    # --- Output ---
    parser.add_argument("--output_dir", type=str, default=None,
                        help="Output directory (default: generate in-place alongside this script)")
    parser.add_argument("--dry-run", action="store_true",
                        help="Preview what files would be generated without writing")
    parser.add_argument("--list-params", action="store_true",
                        help="List all configurable parameters with current/default values and exit")
    parser.add_argument("--config", type=str, default=None,
                        help="Path to a JSON configuration file. Overrides default values.")
    parser.add_argument("--generate-config", type=str, default=None,
                        help="Generate a default JSON configuration file to the specified path and exit.")

    args = parser.parse_args()

    # --- List parameters mode ---
    if args.list_params:
        print("\nAll Configurable Parameters:")
        print("-" * 90)
        print(f"{'Parameter':<22} {'Default':>12} | {'Category':<10} | Description")
        print("-" * 90)
        param_descriptions = {
            "num_pes(threads)":           ("Software", "Number of serialization Threads"),
            "num_iter":          ("Software", "Kernel iteration count"),
            "alignment":         ("Software", "Memory alignment unit"),
            "max_pir_size_mb":   ("Software", "Total PIR buffer size (MB)"),
            "dma_alignment":     ("Software", "DMA alignment"),
            "target_device_name":("Software", "OpenCL device name filter"),
            "num_pes(PEs)":           ("Hardware", "Number of serialization PEs"),
            "write_burstlen":    ("Hardware", "Output write burst length"),
            "ext_fifo_size":     ("Hardware", "External Field Queue depth"),
            "blk_size_log":      ("Hardware", "Block size log2 (BLOCK_SIZE=2^N)"),
            "sublen":            ("Hardware", "Sub-length field bitwidth"),
            "ext_fifo_burstlen": ("Hardware", "External FIFO burst length"),
            "ext_fifo_burstnum": ("Hardware", "External FIFO burst count"),
            "ext_fifo_len_depth":("Hardware", "External FIFO length stream depth"),
            "max_stack_depth":   ("Hardware", "Max nested message stack depth"),
            "platform":          ("Build",    "FPGA platform string"),
            "kernel_freq_mhz":   ("Build",    "Kernel clock (MHz)"),
        }
        for name, (category, desc) in param_descriptions.items():
            default_val = DEFAULTS.get(name)
            if default_val is None and name.startswith("num_pes"):
                default_val = DEFAULTS["num_pes"]
            print(f"  --{name:<20} {str(default_val):>12} | {category:<10} | {desc}")
        print("-" * 75)
        print("\nDerived Parameters (not directly settable):")
        print(f"  BLOCK_SIZE      = 2^BLK_SIZE_LOG = {1 << DEFAULTS['blk_size_log']}")
        print(f"  FLAG_OFFSET     = BLOCK_SIZE - 16 = {(1 << DEFAULTS['blk_size_log']) - 16}")
        print(f"  MAX_SUBBUF_SIZE = BLOCK_SIZE = {1 << DEFAULTS['blk_size_log']}")
        print(f"  PIR_SIZE_PER_ITER = MAX_PIR_SIZE / NUM_PES")
        print(f"  WRITE_BUFFER_SIZE = WRITE_BURSTLEN * 2")
        print(f"  HBM Banks Used  = NUM_PES * 2")
        return 0

    if args.generate_config:
        with open(args.generate_config, "w") as f:
            json.dump(DEFAULTS, f, indent=4)
        print(f"Default configuration written to {args.generate_config}")
        return 0

    # --- Build params dict ---
    params = dict(DEFAULTS)
    
    if args.config:
        with open(args.config, "r") as f:
            config_data = json.load(f)
            params.update(config_data)
            
    # Apply CLI argument overrides (only if explicitly provided / differs from default)
    for k, v in vars(args).items():
        if k in params and v != DEFAULTS.get(k):
            params[k] = v

    # --- Validate ---
    errors = validate_params(params)
    if errors:
        print("\n[ERROR] Parameter validation failed:")
        for e in errors:
            print(f"  - {e}")
        return 1

    # --- Print summary ---
    print_config_summary(params)

    # --- Determine output paths ---
    if args.output_dir:
        base_dir = os.path.abspath(args.output_dir)
    else:
        base_dir = os.path.dirname(os.path.abspath(__file__))

    src_dir = os.path.join(base_dir, "src")
    dry_run = args.dry_run

    try:
        display_base_dir = os.path.relpath(base_dir)
        if display_base_dir == ".":
            display_base_dir = "./"
    except ValueError:
        display_base_dir = base_dir

    if dry_run:
        print("\n[DRY-RUN MODE] No files will be written.\n")
    else:
        print(f"\nOutput directory: {display_base_dir}\n")

    # --- Generate files ---
    print("Generating files:")

    # 1. serialize.h
    serialize_h = generate_serialize_h(params)
    write_file(os.path.join(src_dir, "serialize.h"), serialize_h, dry_run)

    # 2. host.cpp
    host_cpp = generate_host_cpp(params)
    write_file(os.path.join(src_dir, "host.cpp"), host_cpp, dry_run)

    # 3. makefile_us_alveo.mk
    makefile = generate_makefile(params)
    write_file(os.path.join(base_dir, "makefile_us_alveo.mk"), makefile, dry_run)

    # 4. link_config.ini
    link_config = generate_link_config(params)
    write_file(os.path.join(base_dir, "link_config.ini"), link_config, dry_run)

    # 5. rs_u55c.py
    rs_script = generate_rs_script(params)
    write_file(os.path.join(base_dir, "rs_u55c.py"), rs_script, dry_run)


    print("\nGeneration complete!")
    if not dry_run:
        print(f"\nGenerated files are in: {display_base_dir}")
        print("Next steps:")
        print(f"  1. Review generated files")
        print(f"  2. Run 'make run Benchmark=bench0' to verify benchmarks")
        print(f"  2-1. If user wants to execution with new bitstream then, run 'make build TARGET=hw Benchmark=bench0' to synthesize the FPGA bitstream")

    return 0


if __name__ == "__main__":
    sys.exit(main())
