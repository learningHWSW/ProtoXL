#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "xcl2.hpp"
#include <memory>
#include <fstream>
#include <chrono>
#include <string>

#include "serialize.h"
#include "benchmark_data.h"
#include "fpga_wrappers.h"
#include "scenario_loader.h"

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;

int OUT_VEC_W = 16;


// =========================================================
// remove_trailing_zeros for FPGA results
// =========================================================
std::vector<u8> remove_trailing_zeros(const std::vector<u8>& data) {
    std::vector<u8> trimmed = data;
    while (!trimmed.empty() && trimmed.back() == 0x00) {
        trimmed.pop_back();
    }
    return trimmed;
}

// =========================================================
// Template Function: Generic Test Runner for Any Message Type
// =========================================================
template <typename RawDataT, typename WrapperT>
void run_test_case(
    const std::string& msg_name,                        // Name for logging/files (e.g., "M1")
    cl::Context& context,                               // Shared OpenCL Context
    cl::CommandQueue& q,                                // Shared Command Queue
    cl::Kernel& krnl,                                   // Shared Kernel
    void (*loader_func)(RawDataT&),                     // Pointer to Loader function (e.g., Load_M1_Set_F1)
    void (*setter_func)(WrapperT&, const RawDataT&)     // Pointer to Setter function (e.g., run_setters_M1)
) {
    std::cout << "\n=================================================" << std::endl;
    std::cout << " Running Test Case: " << msg_name << std::endl;
    std::cout << "=================================================" << std::endl;

    // 1. Prepare Data
    RawDataT raw_data;
    loader_func(raw_data); // Load specific data
    
    // 2. Host Serialization (Measure Host Time)
    // Initialize Wrapper with Growth Factor 10
    WrapperT product(10); 
    
    auto start_host = std::chrono::high_resolution_clock::now();
    setter_func(product, raw_data); // Execute packing logic
    auto end_host = std::chrono::high_resolution_clock::now();
    
    double host_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_host - start_host).count() * 1e-9;
    std::cout << "[" << msg_name << "] Data setting Time: " << host_time << "s" << std::endl;

    // Save Input Binary (Debugging purpose)
    std::string input_filename = "./FPGA_input/fpga_input_" + msg_name + ".bin";
    std::ofstream outfile(input_filename, std::ios::binary);
    if (outfile.is_open()) {
        outfile.write(reinterpret_cast<const char*>(product.data()), product.size());
        outfile.close();
        std::cout << "[" << msg_name << "] Saved input binary to '" << input_filename << "' (" << product.size() << " bytes)" << std::endl;
    }else {
        std::cerr << "[" << msg_name << "] ERROR: Could not open '" << input_filename << "' for writing. Check if directory exists." << std::endl;
    }

    // 3. Prepare OpenCL Buffers
    u16 num_fields = product.size() / 16; // BLOCK_SIZE is 16
    size_t input_size_bytes = product.size();
    
    // Input Buffer (Host -> Device)
    std::vector<u8, aligned_allocator<u8>> source_input(input_size_bytes);
    memcpy(source_input.data(), product.data(), input_size_bytes);

    // Output Buffer (Device -> Host)
    // Allocate enough space (2x input size or minimum burst length)
    size_t out_capacity = product.size() * 2; 
    if(out_capacity < (size_t)OUT_VEC_W * WRITE_BURSTLEN){
        out_capacity = OUT_VEC_W * WRITE_BURSTLEN;
    }
    std::vector<u8, aligned_allocator<u8>> out_buf(out_capacity, 0);

    cl_int err;
    // Create OpenCL Buffers
    OCL_CHECK(err, cl::Buffer buf_in(context, CL_MEM_USE_HOST_PTR | CL_MEM_READ_ONLY, input_size_bytes, source_input.data(), &err));
    OCL_CHECK(err, cl::Buffer buf_out(context, CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY, out_buf.size(), out_buf.data(), &err));

    // 4. Set Kernel Arguments
    int ai = 0;
    OCL_CHECK(err, err = krnl.setArg(ai++, buf_in));
    OCL_CHECK(err, err = krnl.setArg(ai++, buf_out));
    OCL_CHECK(err, err = krnl.setArg(ai++, num_fields));

    // 5. Run FPGA Kernel
    
    // [A] Input PCIe Transfer (Host -> Device)
    std::cout << "[" << msg_name << "] Transferring Input to FPGA..." << std::endl;
    auto start_input = std::chrono::high_resolution_clock::now();
    
    
    OCL_CHECK(err, err = q.enqueueMigrateMemObjects({buf_in}, 0));
    
    q.finish(); 
    
    auto end_input = std::chrono::high_resolution_clock::now();
    double input_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_input - start_input).count() * 1e-9;
    
    
    double input_mb_s = (input_size_bytes / (1024.0 * 1024.0)) / input_time;
    std::cout << "[" << msg_name << "] Input PCIe Time (H2D): " << input_time << "s (" 
              << input_mb_s << " MB/s)" << std::endl;

    // [B] Kernel Execution
    std::cout << "[" << msg_name << "] Launching Kernel..." << std::endl;
    auto start_kernel = std::chrono::high_resolution_clock::now();
    
    OCL_CHECK(err, err = q.enqueueTask(krnl));
    q.finish(); 
    
    auto end_kernel = std::chrono::high_resolution_clock::now();
    double kernel_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_kernel - start_kernel).count() * 1e-9;
    std::cout << "[" << msg_name << "] Kernel Execution Time:   " << kernel_time << "s" << std::endl;

    // [C] Output PCIe Transfer (Device -> Host)
    std::cout << "[" << msg_name << "] Transferring Output to Host..." << std::endl;
    auto start_output = std::chrono::high_resolution_clock::now();
    
    OCL_CHECK(err, err = q.enqueueMigrateMemObjects({buf_out}, CL_MIGRATE_MEM_OBJECT_HOST));
    q.finish(); 
    
    auto end_output = std::chrono::high_resolution_clock::now();
    double output_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end_output - start_output).count() * 1e-9;
    
   
    std::cout << "[" << msg_name << "] Output PCIe Time (D2H): " << output_time << "s" << std::endl;

    // 6. Save Output Binary
    // Read the length header from the first 16 bytes (assuming your logic puts length at start)
    u32 vec_count = 0;
    vec_count |= out_buf[0];
    vec_count |= (static_cast<u32>(out_buf[1]) << 8);
    vec_count |= (static_cast<u32>(out_buf[2]) << 16);
    vec_count |= (static_cast<u32>(out_buf[3]) << 24);
    
    size_t total_bytes = static_cast<size_t>(vec_count) * OUT_VEC_W;
    

    auto out_buf_ptr = out_buf.data() + OUT_VEC_W;
    

    std::vector<u8> fpga_result(out_buf_ptr, out_buf_ptr + total_bytes);
    

    std::string output_filename = "./FPGA_output/fpga_output_" + msg_name + ".bin";
    std::ofstream ofs(output_filename, std::ios::binary);
    if (ofs) {
        ofs.write(reinterpret_cast<const char*>(fpga_result.data()), fpga_result.size());
        ofs.close();
        std::cout << "[" << msg_name << "] Saved output to '" << output_filename << "' (" << fpga_result.size() << " bytes)\n";
    }

    // ---------------------------------------------------------
    // 7. Verify Results (Compare with Golden)
    // ---------------------------------------------------------
    std::string golden_filename =  "./HyperProtoBench/bench0/bench0_" + msg_name + "_0.bin"; 
    std::ifstream golden_file(golden_filename, std::ios::binary | std::ios::ate);
    
    if (!golden_file) {
        std::cerr << "[" << msg_name << "] WARNING: Golden file '" << golden_filename << "' not found. Skipping verification.\n";
    } else {
        size_t golden_size = golden_file.tellg();
        golden_file.seekg(0, std::ios::beg);
        std::vector<u8> golden_data(golden_size);
        golden_file.read(reinterpret_cast<char*>(golden_data.data()), golden_size);
        golden_file.close();


        bool is_match = false;
        std::string fail_reason = "";

        if (fpga_result.size() < golden_size) {
            fail_reason = "FPGA output is smaller than Golden data";
        } else {
            
            if (std::memcmp(fpga_result.data(), golden_data.data(), golden_size) != 0) {
                fail_reason = "Content mismatch";
            } else {
               
                bool padding_clean = true;
                for (size_t i = golden_size; i < fpga_result.size(); ++i) {
                    if (fpga_result[i] != 0x00) {
                        padding_clean = false;
                        fail_reason = "Non-zero padding detected after valid data";
                        break;
                    }
                }
                if (padding_clean) is_match = true;
            }
        }

        if (is_match) {
            std::cout << "\n*************************************************" << std::endl;
            std::cout << "  [" << msg_name << "] TEST PASSED! (Matches " << golden_filename << ")" << std::endl;
            std::cout << "*************************************************\n" << std::endl;
        } else {
            std::cout << "\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! " << std::endl;
            std::cout << "  [" << msg_name << "] TEST FAILED! (" << fail_reason << ")" << std::endl;
            std::cout << "  FPGA Size:   " << fpga_result.size() << " bytes" << std::endl;
            std::cout << "  Golden Size: " << golden_size << " bytes" << std::endl;
            

            size_t min_len = std::min(fpga_result.size(), golden_size);
            for(size_t i=0; i<min_len; ++i) {
                if(fpga_result[i] != golden_data[i]) {
                    std::cout << "  Mismatch at offset " << i << " (0x" << std::hex << i << std::dec << "): "
                              << "FPGA=0x" << std::hex << (int)fpga_result[i] 
                              << " vs Golden=0x" << (int)golden_data[i] << std::dec << std::endl;
                    break; 
                }
            }
            std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n" << std::endl;
        }
        }

}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <xclbin>\n";
        return EXIT_FAILURE;
    }
    std::string xclbin_path = argv[1];

    // =========================================================
    // 1. OpenCL Environment Setup (Perform ONLY ONCE)
    // =========================================================
    cl_int err;
    std::vector<cl::Device> devices = xcl::get_xil_devices();
    cl::Device device;
    bool valid_device = false;
    
    
    std::string target_device_name = "u250"; 

    std::cout << "[Host] Searching for device containing '" << target_device_name << "'..." << std::endl;

    // Find a valid device
    for (unsigned int i = 0; i < devices.size(); i++) {
        std::string dev_name = devices[i].getInfo<CL_DEVICE_NAME>();
        std::cout << "  - Found device[" << i << "]: " << dev_name << std::endl;
        
        
        if (dev_name.find(target_device_name) != std::string::npos) {
            device = devices[i];
            valid_device = true;
            std::cout << "  => Selected Target Device: " << dev_name << std::endl;
            break;
        }
    }

    if (!valid_device) {
        std::cerr << "\n[ERROR] Failed to find target device (" << target_device_name << ")\n";
        std::cerr << "       Please check if the card is installed using 'xbutil examine'.\n";
        return EXIT_FAILURE;
    }

    // Create Context and CommandQueue
    cl::Context context(device, nullptr, nullptr, nullptr, &err);
    cl::CommandQueue q(context, device, CL_QUEUE_PROFILING_ENABLE, &err);
    
    // Load Binary and Program Device
    auto fileBuf = xcl::read_binary_file(xclbin_path);
    cl::Program::Binaries bins{{fileBuf.data(), fileBuf.size()}};
    cl::Program program(context, {device}, bins, nullptr, &err);
    if (err != CL_SUCCESS) {
        std::cout << "Failed to program device\n";
        return EXIT_FAILURE;
    }
    
    // Create Kernel
    cl::Kernel krnl(program, "serialize", &err);
    std::cout << "[Host] FPGA Programmed successfully. Starting Tests...\n";

    // =========================================================
    // 2. Run Tests for Each Message
    // =========================================================
    
    // Test Case: M1
    run_test_case<RawData_M1, FPGA_Friendly_M1>(
        "M1", context, q, krnl, Load_M1_Set_F1, run_setters_M1
    );

    // Test Case: M10
    run_test_case<RawData_M10, FPGA_Friendly_M10>(
        "M10", context, q, krnl, Load_M10_Set_F1, run_setters_M10
    );

    // Test Case: M15
    run_test_case<RawData_M15, FPGA_Friendly_M15>(
        "M15", context, q, krnl, Load_M15_Set_F1, run_setters_M15
    );

    // Test Case: M21
    run_test_case<RawData_M21, FPGA_Friendly_M21>(
        "M21", context, q, krnl, Load_M21_Set_F1, run_setters_M21
    );
  
    // Test Case: M25
    run_test_case<RawData_M25, FPGA_Friendly_M25>(
        "M25", context, q, krnl, Load_M25_Set_F1, run_setters_M25
    );
 
    // Test Case: M30
    run_test_case<RawData_M30, FPGA_Friendly_M30>(
        "M30", context, q, krnl, Load_M30_Set_F1, run_setters_M30
    );

    // Test Case: M36
    run_test_case<RawData_M36, FPGA_Friendly_M36>(
        "M36", context, q, krnl, Load_M36_Set_F1, run_setters_M36
    );

    // Test Case: M42
    run_test_case<RawData_M42, FPGA_Friendly_M42>(
        "M42", context, q, krnl, Load_M42_Set_F1, run_setters_M42
    );
    
    // Test Case: M48
    run_test_case<RawData_M48, FPGA_Friendly_M48>(
        "M48", context, q, krnl, Load_M48_Set_F1, run_setters_M48
    );
 
    // Test Case: M52
    run_test_case<RawData_M52, FPGA_Friendly_M52>(
        "M52", context, q, krnl, Load_M52_Set_F1, run_setters_M52
    );
    

    std::cout << "\n[Host] All tests finished." << std::endl;
    return 0;
}
