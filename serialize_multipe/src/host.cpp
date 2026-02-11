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

// Include modularized headers
#include "workload.h"
#include "benchmark_registry.h"
#include "serialize.h"
#include "scenario_loader.h"

// ------------------------------------------------------------------------------------
// [Configuration] Scheduler Selection
// ------------------------------------------------------------------------------------
// true:  LPT (Longest Processing Time) - Sorts jobs by size (descending) and assigns to the least loaded PE.
//        (Better for load balancing when job sizes vary significantly)
// false: Guided - Assigns chunks of jobs to PEs in a round-robin fashion, reducing chunk size over time.
//        (Standard approach used in previous versions)
const bool USE_LPT_SCHEDULER = true; 

// [Configuration] Hardware Settings
#define NUM_PES 8           // Number of PEs to use in this run
#define ALIGNMENT 16 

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
    
    // [Settings] Configure OpenMP threads based on benchmark type
    int num_threads = 32;
    // Check arguments to determine threads (simple parsing)
    if (argc >= 3) {
        std::string target_benchmark = argv[2];
        if (target_benchmark == "bench0" || target_benchmark == "bench1" ||
            target_benchmark == "bench2" || target_benchmark == "bench3" ||
            target_benchmark == "bench4" || target_benchmark == "bench5") {
            num_threads = 10;
        }
    }

    omp_set_num_threads(num_threads);
    std::cout << "[Host] OpenMP Threads set to: " << num_threads 
              << " (Max Hardware Threads: " << omp_get_max_threads() << ")" << std::endl;
    
    // [TIMER] Start Total Application Timer
    auto t_app_start = std::chrono::high_resolution_clock::now();

    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <xclbin> [benchmark_name]" << std::endl;
        return EXIT_FAILURE;
    }

    std::string xclbin = argv[1];
    std::string target_benchmark = (argc >= 3) ? argv[2] : "bench0";
    
    std::cout << ">> Target Benchmark Suite: " << target_benchmark << std::endl;

    // Create directories for input/output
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
    // 2. Data Set Preparation (Timed & Parallelized)
    // -----------------------------------------------------
    std::cout << "\n[Host] Pre-generating data & Scheduling..." << std::endl;

    std::vector<std::vector<u8, aligned_allocator<u8>>> raw_data_cache(active_workloads.size());
    std::vector<WorkloadInfo> sortable_jobs;
    int num_jobs = active_workloads.size();

    // ---------------------------------------------------------
    // Step A: Load Raw Data (OpenMP)
    // ---------------------------------------------------------
    std::cout << "[Host] Step 1: OpenMP Parallel Loading (Scenario)..." << std::endl;
    static ScenarioLoader loader; // Use static for large data structures
    
    auto t_load_start = std::chrono::high_resolution_clock::now();
    loader.load_parallel(); // Executes the parallel load logic
    auto t_load_end = std::chrono::high_resolution_clock::now();
    
    // ---------------------------------------------------------
    // Step B: Create Wrappers & Pre-fetch Pointers
    // ---------------------------------------------------------
    std::cout << "[Host] Step 2: Creating Wrappers & Caching Pointers..." << std::endl;
    std::vector<void*> wrappers(num_jobs);
    
    // Cache raw data pointers to avoid string lookup overhead in parallel loops
    std::vector<void*> raw_ptrs(num_jobs); 

    #pragma omp parallel for
    for (int i = 0; i < num_jobs; i++) {
        wrappers[i] = active_workloads[i].create_wrapper();
        
        // Resolve pointer by name once here (sequential or parallel safe)
        raw_ptrs[i] = loader.get_data_ptr(active_workloads[i].name);
        
        if (!raw_ptrs[i]) {
            // Use a critical section for safe error printing
            #pragma omp critical
            {
                std::cerr << "[Error] Data not found for " << active_workloads[i].name << std::endl;
            }
        }
    }

    // ---------------------------------------------------------
    // Step C: Run Layout (OpenMP Parallel) - Time Measure
    // ---------------------------------------------------------
    std::cout << "[Host] Step 3: Running Parallel Layout..." << std::endl;
    auto t_layout_start = std::chrono::high_resolution_clock::now();

    #pragma omp parallel for schedule(guided)
    for (int i = 0; i < num_jobs; i++) {
        if (raw_ptrs[i]) {
            // [Optimized] Use cached pointer directly (O(1) access)
            active_workloads[i].exec_layout(wrappers[i], raw_ptrs[i]);
        }
    }

    auto t_layout_end = std::chrono::high_resolution_clock::now();
    double layout_ms = std::chrono::duration<double, std::milli>(t_layout_end - t_layout_start).count();

    // ---------------------------------------------------------
    // Step D: Run Fill (OpenMP Parallel) - Time Measure
    // ---------------------------------------------------------
    std::cout << "[Host] Step 4: Running Parallel Fill..." << std::endl;
    auto t_fill_start = std::chrono::high_resolution_clock::now();

    #pragma omp parallel for schedule(guided)
    for (int i = 0; i < num_jobs; i++) {
        if (raw_ptrs[i]) {
            // exec_fill will call reset_cursor() internally
            active_workloads[i].exec_fill(wrappers[i], raw_ptrs[i]);
        }
    }

    auto t_fill_end = std::chrono::high_resolution_clock::now();
    double fill_ms = std::chrono::duration<double, std::milli>(t_fill_end - t_fill_start).count();

    // ---------------------------------------------------------
    // Step E: Extract Data & Cleanup
    // ---------------------------------------------------------
    std::cout << "[Host] Step 5: Extracting Buffers..." << std::endl;
    
    #pragma omp parallel for
    for (int i = 0; i < num_jobs; i++) {
        raw_data_cache[i] = active_workloads[i].get_output(wrappers[i]);
        active_workloads[i].delete_wrapper(wrappers[i]);
    }

    // Create job list for scheduling
    for (int i = 0; i < num_jobs; i++) {
        sortable_jobs.push_back({i, raw_data_cache[i].size()});
    }

    std::cout << ">> Data Generation Timing Report:\n";
    std::cout << "   - Load Time:   " << std::chrono::duration<double, std::milli>(t_load_end - t_load_start).count() << " ms\n";
    std::cout << "   - Layout Time: " << layout_ms << " ms\n";
    std::cout << "   - Fill Time:   " << fill_ms << " ms\n";

    // [TIMER START] Scheduling Algorithm
    auto t_sched_start = std::chrono::high_resolution_clock::now();
    
    std::vector<size_t> pe_input_load(NUM_PES, 0);
    std::vector<std::vector<JobMetadata>> pe_assignments(NUM_PES);

    

    // =================================================================================
    // Scheduling Logic (LPT vs Guided)
    // =================================================================================
    
    if (USE_LPT_SCHEDULER) {
        // [1] LPT (Longest Processing Time) Scheduling
        std::cout << "[Scheduler] Mode: LPT (Sort Descending -> Assign to Min Load PE)" << std::endl;

        // 1. Sort jobs by size (Descending)
        std::sort(sortable_jobs.begin(), sortable_jobs.end(), [](const WorkloadInfo& a, const WorkloadInfo& b) {
            return a.size > b.size; 
        });

        // 2. Assign to the PE with the current minimum load (Greedy)
        for (const auto& job : sortable_jobs) {
            // Find the PE index with the minimum accumulated load
            auto min_element_iter = std::min_element(pe_input_load.begin(), pe_input_load.end());
            int target_pe = std::distance(pe_input_load.begin(), min_element_iter);

            // Create Job Metadata
            size_t aligned_sz = get_aligned_size(job.size);
            JobMetadata meta;
            meta.original_idx = job.id;
            meta.name = active_workloads[job.id].name;
            meta.assigned_pe = target_pe;
            meta.pe_input_offset = pe_input_load[target_pe];
            meta.raw_input_size = job.size;
            meta.aligned_input_size = aligned_sz;

            // Update PE status
            pe_assignments[target_pe].push_back(meta);
            pe_input_load[target_pe] += aligned_sz;
        }

    } else {
        // [2] Guided Scheduling (Original Logic)
        std::cout << "[Scheduler] Mode: Guided (Variable Chunk Round-Robin)" << std::endl;

        int total_jobs = sortable_jobs.size();
        int jobs_processed = 0;
        int current_pe_idx = 0;

        while (jobs_processed < total_jobs) {
            // Calculate remaining unassigned jobs
            int remaining = total_jobs - jobs_processed;

            // Guided Formula: chunk = max(1, remaining / number_of_PEs)
            // This starts with large chunks and decreases to 1, balancing load dynamically.
            int chunk_size = std::max(1, remaining / NUM_PES);

            // Assign this chunk to the current PE
            for (int i = 0; i < chunk_size; i++) {
                if (jobs_processed >= total_jobs) break;

                const auto& job = sortable_jobs[jobs_processed];
                size_t aligned_sz = get_aligned_size(job.size);

                JobMetadata meta;
                meta.original_idx = job.id;
                meta.name = active_workloads[job.id].name;
                meta.assigned_pe = current_pe_idx;
                meta.pe_input_offset = pe_input_load[current_pe_idx];
                meta.raw_input_size = job.size;
                meta.aligned_input_size = aligned_sz;

                pe_assignments[current_pe_idx].push_back(meta);
                pe_input_load[current_pe_idx] += aligned_sz;

                jobs_processed++;
            }

            // Move to next PE (Round-Robin for chunks)
            current_pe_idx = (current_pe_idx + 1) % NUM_PES;
        }
    }
    
    // [TIMER END] Scheduling Algorithm
    auto t_sched_end = std::chrono::high_resolution_clock::now();
    double t_sched_ms = std::chrono::duration<double, std::milli>(t_sched_end - t_sched_start).count();
    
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
            std::cout << "    " << count++ << ". " 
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

    

    for(int p=0; p<NUM_PES; p++) {
        pe_in_bufs[p].resize(std::max((size_t)ALIGNMENT, pe_input_load[p]), 0);
        
        size_t safe_output_size = std::max((size_t)(2 * 1024 * 1024), pe_input_load[p] * 10);
        safe_output_size = get_aligned_size(safe_output_size);
        pe_out_bufs[p].resize(safe_output_size, 0);

        // Parallelize memcpy for faster data packing
        #pragma omp parallel for
        for(size_t j = 0; j < pe_assignments[p].size(); j++) {
            const auto& job = pe_assignments[p][j];
            
            // Copy data to aligned buffer
            memcpy(pe_in_bufs[p].data() + job.pe_input_offset,
                   raw_data_cache[job.original_idx].data(),
                   job.raw_input_size);
            
        }
    }

    
    // Calculate Timings for Data Prep
    double total_gen_ms = layout_ms + fill_ms;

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
    std::vector<cl::Buffer> cl_ext_bufs(NUM_PES); // External FIFO Buffer
  
    size_t ext_fifo_bytes = EXT_FIFO_SIZE * 64;

    

    // Safe Scalar Index Calculation
    int scalar_arg_offset = NUM_PES * 4; 

    for(int p=0; p<NUM_PES; p++) {
        // Input/Output Buffers
        cl_in_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_ONLY,
                                   pe_in_bufs[p].size(), pe_in_bufs[p].data(), &err);
        cl_out_bufs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY,
                                    pe_out_bufs[p].size(), pe_out_bufs[p].data(), &err);
        
        cl_ext_bufs[p] = cl::Buffer(context, CL_MEM_READ_WRITE, ext_fifo_bytes, nullptr, &err);

        krnl.setArg(p*4 + 0, cl_in_bufs[p]);  // in
        krnl.setArg(p*4 + 1, cl_out_bufs[p]); // out
        krnl.setArg(p*4 + 2, cl_ext_bufs[p]); // ext_read
        krnl.setArg(p*4 + 3, cl_ext_bufs[p]); // ext_write (Same buffer for loopback)

        // Scalar Args
        u32 num_fields = (u32)(pe_in_bufs[p].size() / ALIGNMENT);
        krnl.setArg(scalar_arg_offset + p, num_fields);
    }

    std::cout << "\n[Host] Launching Kernel..." << std::endl;

    cl::Event ev_in, ev_krnl, ev_out;
    std::vector<cl::Memory> in_objs(cl_in_bufs.begin(), cl_in_bufs.end());
    std::vector<cl::Memory> out_objs(cl_out_bufs.begin(), cl_out_bufs.end());

    // 1. PCIe In (H2D)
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
    std::string base_path = "Golden_Reference/" + target_benchmark + "/";
    size_t total_serialized_size = 0; 

    for(int p=0; p<NUM_PES; p++) {
        size_t current_read_offset = 0;
        for(const auto& job : pe_assignments[p]) {
            std::string golden_filename = base_path + target_benchmark + "_" + job.name + "_0.bin";
            size_t actual_golden_size = get_file_size(golden_filename);

            if(actual_golden_size == 0) actual_golden_size = job.raw_input_size * 2; 

            // Accumulate Total Serialized Size
            total_serialized_size += actual_golden_size;

            size_t offset_increment = get_aligned_size(actual_golden_size);

            if(current_read_offset + actual_golden_size > pe_out_bufs[p].size()) {
                global_pass = false; break;
            }

            std::vector<u8, aligned_allocator<u8>> result_slice;
            u8* start_ptr = pe_out_bufs[p].data() + current_read_offset;
            result_slice.assign(start_ptr, start_ptr + actual_golden_size);

            bool pass = active_workloads[job.original_idx].verifier(result_slice, 0, actual_golden_size);
            if(!pass) global_pass = false;

            std::string out_filename = "FPGA_output/" + target_benchmark + "/output_" + job.name + ".bin";
            std::ofstream out_file(out_filename, std::ios::binary);
            if(out_file) {
                out_file.write((char*)result_slice.data(), result_slice.size());
                out_file.close();
            }
            current_read_offset += offset_increment;
        }
    }

    // [TIMER STOP] Total Application Time
    auto t_app_end = std::chrono::high_resolution_clock::now();
    double t_app_ms = std::chrono::duration<double, std::milli>(t_app_end - t_app_start).count();

    // Calculate Total Total Load (Sum of all PE loads)
    size_t total_input_load = std::accumulate(pe_input_load.begin(), pe_input_load.end(), (size_t)0);

    // -----------------------------------------------------
    // Final Timing Report
    // -----------------------------------------------------
    std::cout << "\n======================================================\n";
    std::cout << "                 Performance Summary                      \n";
    std::cout << "======================================================\n";
    
    std::cout << std::left << std::setw(30) << "Layout Time" << ": " << layout_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Fill Time" << ": " << fill_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Total Data Gen Time" << ": " << total_gen_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Scheduling Mode" << ": " << (USE_LPT_SCHEDULER ? "LPT" : "Guided") << "\n";
    std::cout << std::left << std::setw(30) << "Scheduling Time" << ": " << t_sched_ms << " ms\n";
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