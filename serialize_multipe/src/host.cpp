#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cstring>
#include <fstream>
#include <chrono> // [ADDED] For Host Timer
#include "xcl2.hpp"
#include <sys/stat.h>
#include <sys/types.h>

// Include modularized headers
#include "workload.h"
#include "benchmark_registry.h"
#include "serialize.h"

#define NUM_PES 8
#define ALIGNMENT 16 
const std::string target_platform = "u55c";
//const std::string target_platform = "u250";

// ------------------------------------------------------------------------------------
// Helper Functions & Structs
// ------------------------------------------------------------------------------------

struct JobMetadata {
    int original_idx;
    std::string name;
    int assigned_pe;
    size_t pe_input_offset;
    size_t raw_input_size;
    size_t aligned_input_size;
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

struct WorkloadInfo {
    int id;
    size_t size;
};

// ------------------------------------------------------------------------------------
// Main Function
// ------------------------------------------------------------------------------------

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <xclbin> [benchmark_name]" << std::endl;
        return EXIT_FAILURE;
    }

    std::string xclbin = argv[1];
    std::string target_benchmark = (argc >= 3) ? argv[2] : "bench0";
    
    std::cout << ">> Target Benchmark Suite: " << target_benchmark << std::endl;

    mkdir("FPGA_input", 0777);
    mkdir("FPGA_output", 0777);

    // 1. Workload Registration
    std::vector<Workload> active_workloads;
    if (target_benchmark == "bench0")      register_bench0(active_workloads);
    else if (target_benchmark == "bench1")      register_bench1(active_workloads);
    else if (target_benchmark == "bench2")      register_bench2(active_workloads);
    else if (target_benchmark == "bench3")      register_bench3(active_workloads);
    else if (target_benchmark == "bench4")      register_bench4(active_workloads);
    else if (target_benchmark == "bench5")      register_bench5(active_workloads);
    

    if (active_workloads.empty()) {
        std::cerr << "Error: No workloads registered." << std::endl;
        return 1;
    }

    // -----------------------------------------------------
    // 2. Data Set Preparation (Timed)
    // -----------------------------------------------------
    std::cout << "\n[Host] Pre-generating data & Scheduling..." << std::endl;

    // [TIMER START] Measure Data Set Preparation Time (CPU)
    auto t_dataset_start = std::chrono::high_resolution_clock::now();

    std::vector<std::vector<u8, aligned_allocator<u8>>> raw_data_cache(active_workloads.size());
    std::vector<WorkloadInfo> sortable_jobs;

    // Generate data
    for(size_t i=0; i<active_workloads.size(); i++) {
        active_workloads[i].generator(raw_data_cache[i]);
        sortable_jobs.push_back({(int)i, raw_data_cache[i].size()});
    }

    // Sort LPT
    std::sort(sortable_jobs.begin(), sortable_jobs.end(), 
             [](const WorkloadInfo& a, const WorkloadInfo& b){ return a.size > b.size; });

    std::vector<size_t> pe_input_load(NUM_PES, 0);
    std::vector<std::vector<JobMetadata>> pe_assignments(NUM_PES);

    // Schedule
    for(const auto& job : sortable_jobs) {
        int target_pe = 0;
        size_t min_load = pe_input_load[0];
        for(int p=1; p<NUM_PES; p++) {
            if (pe_input_load[p] < min_load) {
                min_load = pe_input_load[p];
                target_pe = p;
            }
        }
        size_t aligned_sz = get_aligned_size(job.size);
        JobMetadata meta;
        meta.original_idx = job.id;
        meta.name = active_workloads[job.id].name;
        meta.assigned_pe = target_pe;
        meta.pe_input_offset = pe_input_load[target_pe];
        meta.raw_input_size = job.size;
        meta.aligned_input_size = aligned_sz;

        pe_assignments[target_pe].push_back(meta);
        pe_input_load[target_pe] += aligned_sz;
    }
    
    // -----------------------------------------------------
    // Print Workload Distribution Report
    // -----------------------------------------------------
    std::cout << "\n===========================================================\n";
    std::cout << " [Scheduler Result] Workload Distribution Table\n";
    std::cout << "===========================================================\n";
    
    for(int p=0; p<NUM_PES; p++) {
        std::cout << " PE ID [" << p << "] | Total Load: " << pe_input_load[p] << " bytes\n";
        std::cout << " ----------------------------------------------------------\n";
        
        
        int count = 1;
        for(const auto& job : pe_assignments[p]) {
            std::cout << "   " << count++ << ". " 
                      << std::left << std::setw(15) << job.name 
                      << " (Original Size: " << job.raw_input_size << " bytes)\n";
        }
        std::cout << "\n";
    }
    std::cout << "===========================================================\n";

    // -----------------------------------------------------
    // 3. Data Packing (Input) & Buffer Allocation
    // -----------------------------------------------------
    std::cout << "[Host] Packing Input Buffers..." << std::endl;
    std::vector<std::vector<u8, aligned_allocator<u8>>> pe_in_bufs(NUM_PES);
    std::vector<std::vector<u8, aligned_allocator<u8>>> pe_out_bufs(NUM_PES);
    std::vector<std::vector<u8, aligned_allocator<u8>>> pe_ext_fifo(NUM_PES);

    for(int p=0; p<NUM_PES; p++) {
        pe_in_bufs[p].resize(std::max((size_t)ALIGNMENT, pe_input_load[p]), 0);
        
        size_t safe_output_size = std::max((size_t)(2 * 1024 * 1024), pe_input_load[p] * 10);
        safe_output_size = get_aligned_size(safe_output_size);
        pe_out_bufs[p].resize(safe_output_size, 0);

        for(const auto& job : pe_assignments[p]) {
            memcpy(pe_in_bufs[p].data() + job.pe_input_offset,
                   raw_data_cache[job.original_idx].data(),
                   job.raw_input_size);
        }

		pe_ext_fifo[p].resize((size_t)EXT_FIFO_SIZE*64, 0);
    }

    // [TIMER END]
    auto t_dataset_end = std::chrono::high_resolution_clock::now();
    double t_dataset_ms = std::chrono::duration<double, std::milli>(t_dataset_end - t_dataset_start).count();


    // -----------------------------------------------------
    // 4. OpenCL Setup & Execution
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
    std::vector<cl::Buffer> cl_ext_fifo(NUM_PES);

    for(int p=0; p<NUM_PES; p++) {
        cl_in_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_ONLY,
                                   pe_in_bufs[p].size(), pe_in_bufs[p].data(), &err);
        cl_out_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY,
                                    pe_out_bufs[p].size(), pe_out_bufs[p].data(), &err);
		cl_ext_fifo[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_ONLY, 
                                    pe_ext_fifo[p].size(), (void*)pe_ext_fifo[p].data(), &err);

        krnl.setArg(p*4, cl_in_bufs[p]);
        krnl.setArg(p*4+1, cl_out_bufs[p]);
        krnl.setArg(p*4+2, cl_ext_fifo[p]);
        krnl.setArg(p*4+3, cl_ext_fifo[p]);

        u32 num_fields = (u32)(pe_in_bufs[p].size() / ALIGNMENT);
        krnl.setArg(NUM_PES*4 + p, num_fields);
    }

    std::cout << "\n[Host] Launching Kernel..." << std::endl;

    cl::Event ev_in, ev_krnl, ev_out;
    std::vector<cl::Memory> in_objs(cl_in_bufs.begin(), cl_in_bufs.end());
    std::vector<cl::Memory> out_objs(cl_out_bufs.begin(), cl_out_bufs.end());
    std::vector<cl::Memory> ext_fifo_objs(cl_ext_fifo.begin(), cl_ext_fifo.end());

    // 1. PCIe In (H2D)
	q.enqueueMigrateMemObjects(ext_fifo_objs, 0, nullptr, nullptr);
	q.finish(); // Warning: do not measure this - only inserted for bug prvention

    q.enqueueMigrateMemObjects(in_objs, 0, nullptr, &ev_in);
    
    // 2. Kernel Execution
    std::vector<cl::Event> wait_krnl = {ev_in};
    q.enqueueTask(krnl, &wait_krnl, &ev_krnl);
    
    // 3. PCIe Out (D2H)
    std::vector<cl::Event> wait_out = {ev_krnl};
    q.enqueueMigrateMemObjects(out_objs, CL_MIGRATE_MEM_OBJECT_HOST, &wait_out, &ev_out);
    
    q.finish();

    // -----------------------------------------------------
    // Calculate Timings
    // -----------------------------------------------------
    double t_h2d_ms = get_event_duration_ms(ev_in);
    double t_krnl_ms = get_event_duration_ms(ev_krnl);
    double t_d2h_ms = get_event_duration_ms(ev_out);


    // -----------------------------------------------------
    // 5. Verification
    // -----------------------------------------------------
    std::cout << "\n[Host] Verifying results..." << std::endl;
    bool global_pass = true;
    std::string base_path = "HyperProtoBench/" + target_benchmark + "/";

    for(int p=0; p<NUM_PES; p++) {
        size_t current_read_offset = 0;
        for(const auto& job : pe_assignments[p]) {
            std::string golden_filename = base_path + target_benchmark + "_" + job.name + "_0.bin";
            size_t actual_golden_size = get_file_size(golden_filename);

            if(actual_golden_size == 0) actual_golden_size = job.raw_input_size * 2; 

            size_t offset_increment = get_aligned_size(actual_golden_size);

            if(current_read_offset + actual_golden_size > pe_out_bufs[p].size()) {
                global_pass = false; break;
            }

            std::vector<u8, aligned_allocator<u8>> result_slice;
            u8* start_ptr = pe_out_bufs[p].data() + current_read_offset;
            result_slice.assign(start_ptr, start_ptr + actual_golden_size);

            bool pass = active_workloads[job.original_idx].verifier(result_slice, 0, actual_golden_size);
            if(!pass) global_pass = false;

            std::string out_filename = "FPGA_output/output_" + job.name + ".bin";
            std::ofstream out_file(out_filename, std::ios::binary);
            if(out_file) {
                out_file.write((char*)result_slice.data(), result_slice.size());
                out_file.close();
            }
            current_read_offset += offset_increment;
        }
    }

    // -----------------------------------------------------
    // Final Timing Report
    // -----------------------------------------------------
    std::cout << "\n======================================================\n";
    std::cout << "               Performance Summary                    \n";
    std::cout << "======================================================\n";
    std::cout << std::left << std::setw(25) << "Data Set (Host CPU)" << ": " << t_dataset_ms << " ms\n";
    std::cout << std::left << std::setw(25) << "PCIe In (H2D)" << ": " << t_h2d_ms << " ms\n";
    std::cout << std::left << std::setw(25) << "Kernel Execution" << ": " << t_krnl_ms << " ms\n";
    std::cout << std::left << std::setw(25) << "PCIe Out (D2H)" << ": " << t_d2h_ms << " ms\n";
    std::cout << "======================================================\n";

    if (global_pass) {
        std::cout << "\n[TEST PASSED]\n";
        return 0;
    } else {
        std::cerr << "\n[TEST FAILED]\n";
        return 1;
    }
}
