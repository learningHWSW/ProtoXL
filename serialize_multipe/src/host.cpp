#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip> 
#include "xcl2.hpp"
#include <sys/stat.h>
#include <sys/types.h>

// Include modularized headers
#include "workload.h"
#include "benchmark_registry.h"
#include "serialize.h"

#define NUM_PES 8
const std::string target_platform = "u55c";
//const std::string target_platform = "u250";


//Calculates the duration of an OpenCL event in milliseconds.
double get_event_duration_ms(const cl::Event& event) {
    cl_ulong start, end;
    event.getProfilingInfo(CL_PROFILING_COMMAND_START, &start);
    event.getProfilingInfo(CL_PROFILING_COMMAND_END, &end);
    return (double)(end - start) * 1e-6; // convert ns to ms
}


//Structure to hold workload information for scheduling.
struct JobInfo {
    int original_idx;  // Original index in active_workloads
    size_t data_size;  // Size of the input data in bytes
    std::vector<u8, aligned_allocator<u8>> input_data; // Pre-generated input data
    std::string name;  // Benchmark name
};


//Comparator to sort jobs by data size in descending order (LPT Scheduling).
bool compareJobs(const JobInfo& a, const JobInfo& b) {
    return a.data_size > b.data_size;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <xclbin> [benchmark_name]" << std::endl;
        return EXIT_FAILURE;
    }

    std::string xclbin = argv[1];
    std::string target_benchmark = "bench0"; // Default suite
    
    if (argc >= 3) target_benchmark = argv[2];
    
    std::cout << ">> Target Benchmark Suite: " << target_benchmark << std::endl;

    // Create directories for input/output files
    mkdir("FPGA_input", 0777);
    mkdir("FPGA_output", 0777);

    // -----------------------------------------------------
    // Workload Registration
    // -----------------------------------------------------
    std::vector<Workload> active_workloads;
    
    if (target_benchmark == "bench0")      register_bench0(active_workloads);
    else if (target_benchmark == "bench1") register_bench1(active_workloads);
    else if (target_benchmark == "bench2") register_bench2(active_workloads); 
    else if (target_benchmark == "bench3") register_bench3(active_workloads); 
    else if (target_benchmark == "bench4") register_bench4(active_workloads); 
    else if (target_benchmark == "bench5") register_bench5(active_workloads); 
    else {
        std::cerr << "Error: Unknown benchmark suite '" << target_benchmark << "'" << std::endl;
        return EXIT_FAILURE;
    }

    if (active_workloads.empty()) {
        std::cerr << "Warning: No workloads registered for " << target_benchmark << std::endl;
        return 1;
    }

    // -----------------------------------------------------
    // Load Balancing Pre-processing
    // Generate all data first to determine sizes for optimal scheduling.
    // -----------------------------------------------------
    std::cout << "\n[Host] Pre-generating data for Load Balancing..." << std::endl;
    std::vector<JobInfo> scheduled_jobs;
    scheduled_jobs.reserve(active_workloads.size());

    for(size_t i = 0; i < active_workloads.size(); i++) {
        JobInfo job;
        job.original_idx = i;
        job.name = active_workloads[i].name;
        
        // Generate workload data
        active_workloads[i].generator(job.input_data);
        
        // Ensure 4096-byte alignment AND minimum size
        size_t curr_sz = job.input_data.size();
        
        // FIX: If size is 0, resize to 4096 immediately to prevent XRT errors
        if (curr_sz == 0) {
            job.input_data.resize(4096, 0);
        } else {
            // Normal alignment logic for non-empty data
            size_t pad = (4096 - (curr_sz % 4096)) % 4096;
            if(pad > 0) job.input_data.resize(curr_sz + pad, 0);
        }
        
        job.data_size = job.input_data.size();
        scheduled_jobs.push_back(std::move(job));
    }

    // Sort jobs by size (Descending) to group heavy tasks together.
    // This minimizes the idle time caused by the slowest PE in a batch.
    std::sort(scheduled_jobs.begin(), scheduled_jobs.end(), compareJobs);
    std::cout << "[Host] Load Balancing optimized: Workloads sorted by size (Descending).\n" << std::endl;

    // -----------------------------------------------------
    // OpenCL Setup
    // -----------------------------------------------------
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

    // -----------------------------------------------------
    // Batch Execution Loop (Load Balanced)
    // -----------------------------------------------------
    size_t processed_cnt = 0;
    int batch_id = 1;
    bool global_pass = true;

    // Buffer Containers
    std::vector<cl::Buffer> buf_ins(NUM_PES);
    std::vector<cl::Buffer> buf_outs(NUM_PES);
    std::vector<cl::Buffer> buf_ext_fifo(NUM_PES);
    
    std::vector<u8, aligned_allocator<u8>> dummy_input_buffer(4096, 0);

    while(processed_cnt < scheduled_jobs.size()) {
        
        
        size_t jobs_remaining = scheduled_jobs.size() - processed_cnt;
        
        size_t batches_remaining = (jobs_remaining + NUM_PES - 1) / NUM_PES;
        
        size_t current_batch_size = (jobs_remaining + batches_remaining - 1) / batches_remaining;
        
        if (current_batch_size > NUM_PES) current_batch_size = NUM_PES;

        std::cout << "==========================================================\n";
        std::cout << " Batch #" << batch_id << " (" << current_batch_size << "/" << NUM_PES << " PEs active)\n";
        std::cout << "==========================================================\n";

        // [A] Prepare Batch Data
        std::vector<JobInfo*> batch_jobs(NUM_PES);
        std::vector<u32> pe_num_fields(NUM_PES, 0);
        std::vector<std::vector<u8, aligned_allocator<u8>>> host_out_vec(NUM_PES);
        std::vector<std::vector<u8, aligned_allocator<u8>>> host_ext_fifo(NUM_PES);
        
        std::vector<cl::Memory> in_buf_vec;  
        std::vector<cl::Memory> out_buf_vec; 
        std::vector<cl::Memory> ext_fifo_buf_vec; 

        for(size_t p=0; p<NUM_PES; p++) {
            size_t in_size;
            u8* in_ptr;

            if(p < current_batch_size) {
                batch_jobs[p] = &scheduled_jobs[processed_cnt + p];
                in_size = batch_jobs[p]->data_size;
                in_ptr = batch_jobs[p]->input_data.data();
                pe_num_fields[p] = (u32)((in_size + 15) / 16); // Assuming 16-byte fields
                
                if (batch_jobs[p]->name == "M17") {
                    std::cout << " [Check] M17 Size: " << in_size 
                              << ", Num Fields sent to kernel: " << pe_num_fields[p] << std::endl;
                }

                std::cout << "  - PE" << p << ": " << batch_jobs[p]->name 
                          << " (Size: " << in_size << " bytes)\n";
            } else {
                // Dummy data for inactive PEs to keep the kernel happy
                in_size = 4096;
                in_ptr = dummy_input_buffer.data();
                pe_num_fields[p] = 0;
            }

            // Create Input Buffer (Host to Device)
            buf_ins[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_ONLY,
                                    in_size, (in_ptr ? in_ptr : nullptr), &err);
            in_buf_vec.push_back(buf_ins[p]);

            // Create Output Buffer (Device to Host)
            // Output size is estimated as 2x input size (minimum 4KB)
            size_t out_size = std::max((size_t)4096, in_size * 2);
            host_out_vec[p].resize(out_size, 0);
            
            buf_outs[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY,
                                     out_size, host_out_vec[p].data(), &err);
            out_buf_vec.push_back(buf_outs[p]);

			//Buffers for ext_fifo
            host_ext_fifo[p].resize(EXT_FIFO_SIZE*64, 0);
            
            buf_ext_fifo[p] = cl::Buffer(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_WRITE, (size_t)EXT_FIFO_SIZE*64, (void*)host_ext_fifo[p].data(), &err);
            ext_fifo_buf_vec.push_back(buf_ext_fifo[p]);

            // Set Kernel Arguments
            krnl.setArg(p*4, buf_ins[p]);
            krnl.setArg(p*4+1, buf_outs[p]);
            krnl.setArg(p*4+2, buf_ext_fifo[p]);
            krnl.setArg(p*4+3, buf_ext_fifo[p]);
        }
        
        // Set the work size for each PE
        for(size_t p=0; p<NUM_PES; p++) krnl.setArg(NUM_PES*4 + p, pe_num_fields[p]);

        // [B] Execution and Profiling
        cl::Event batch_in, kernel, batch_out;
        
        // 1. Initialize output memory (Content is undefined)
        q.enqueueMigrateMemObjects(out_buf_vec, CL_MIGRATE_MEM_OBJECT_CONTENT_UNDEFINED);
        // 2. Transfer input data (H2D)
        q.enqueueMigrateMemObjects(in_buf_vec, 0, nullptr, &batch_in); 
        
        // 3. Launch Kernel
        std::vector<cl::Event> kernel_wait = {batch_in};
        q.enqueueTask(krnl, &kernel_wait, &kernel); 
        
        // 4. Transfer results back (D2H)
        std::vector<cl::Event> out_wait = {kernel};
        q.enqueueMigrateMemObjects(out_buf_vec, CL_MIGRATE_MEM_OBJECT_HOST, &out_wait, &batch_out);
        q.finish();

        // Profiling Summary
        double t_in  = get_event_duration_ms(batch_in);
        double t_ker = get_event_duration_ms(kernel);
        double t_out = get_event_duration_ms(batch_out);
        double t_tot = t_in + t_ker + t_out;

        std::cout << "\n  [Profiling Result (ms)]\n";
        std::cout << "  PE | Workload | Size(B) | Input | Kernel | Output | Total\n";
        std::cout << "  ---|----------|---------|-------|--------|--------|------\n";

        for(size_t p=0; p<NUM_PES; p++) {
            if(p >= current_batch_size) break;
            std::cout << std::fixed << std::setprecision(3);
            std::cout << "  " << p << "  | " << std::setw(8) << batch_jobs[p]->name << " | "
                      << std::setw(7) << batch_jobs[p]->data_size << " | "
                      << std::setw(5) << t_in << " | " 
                      << std::setw(6) << t_ker << " | "
                      << std::setw(6) << t_out << " | " 
                      << t_tot << "\n";
        }
        std::cout << "\n";

        // [C] Validation and Saving
        for(size_t p=0; p<current_batch_size; p++) {
            int original_idx = batch_jobs[p]->original_idx;
            if(!active_workloads[original_idx].verifier(host_out_vec[p], 0, host_out_vec[p].size())) {
                std::cerr << "  [FAIL] Validation Mismatch: " << batch_jobs[p]->name << "\n";
                global_pass = false;
            }
            active_workloads[original_idx].saver(host_out_vec[p], 0);
        }
        
        processed_cnt += current_batch_size;
        batch_id++;
    }

    // Final result output
    if (global_pass) {
        std::cout << "  [TEST PASSED] All workloads processed and verified.\n";
        return 0;
    } else {
        std::cout << "  [TEST FAILED] Some workloads produced incorrect results.\n";
        return 1;
    }
}
