#include <iostream>
#include <vector>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "xcl2.hpp"
#include "fpga_wrappers.h"
#include "init_product.h"

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;



constexpr size_t OUT_VEC_W = 32;

int main(int argc, char** argv) {
    // Check if the correct number of arguments are provided
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <xclbin>\n";
        return EXIT_FAILURE;
    }
    
    // Get the path to the XCLBIN file from command line arguments
    std::string xclbin_path = argv[1];

  
    
    // 1) Prepare message
    FPGA_Friendly_Product product(10);
    
    std::cout << "Set ..." << std::endl;
    auto start0 = std::chrono::high_resolution_clock::now();
    init_product(product);
    auto end0 = std::chrono::high_resolution_clock::now();
    std::cout << "Set finished." << std::endl;
    
    
    double exec_time_ns0 = std::chrono::duration_cast<std::chrono::nanoseconds>(end0 - start0).count();
    double exec_time0 = exec_time_ns0 * 1e-9;
    
    std::cout << "Set Time: " << exec_time0 << "s" << std::endl;
  
    // summary
    product.print_stats();
    // u16 num_fields = FPGA_Friendly_Product::kNumFields;
   
    u16 num_fields = static_cast<u16>(product.total_blocks());

    // Debug: Flat Buffer hexdump
    printf("Flat Buffer size = %zu bytes\n", product.flat_buf.size);

    printf("Flat Buffer (first 320 bytes):\n");
    for (size_t i = 0; i < std::min<size_t>(320, product.flat_buf.size); ++i) {
        printf("%02x ",  product.flat_buf.data[i]);
        if ((i + 1) % 16 == 0) printf("\n");
    }
    printf("\n");

    // 3) Output buffer
    size_t out_capacity = product.flat_buf.size * 2;  
    //out_capacity = ((out_capacity + 63) & ~63ull);

    std::vector<u8, aligned_allocator<u8>> out_buf(out_capacity, 0);
    std::vector<int, aligned_allocator<int>> out_size(1, 0);

  
    // 4) OpenCL setup
    cl_int err;
    std::vector<cl::Device> devices = xcl::get_xil_devices();
    cl::Context context;
    cl::CommandQueue q;
    cl::Kernel krnl;
    cl::Program program;

    // read_binary_file() loads the XCLBIN file into a buffer.
    auto fileBuf = xcl::read_binary_file(xclbin_path);
    cl::Program::Binaries bins{{fileBuf.data(), fileBuf.size()}};

    bool valid_device = false;
    // Iterate through devices to find a suitable one and program it.
    for (unsigned int i = 0; i < devices.size(); i++) {
    // Create OpenCL context and command queue for the selected device.
        auto device = devices[i];
        OCL_CHECK(err, context = cl::Context(device, nullptr, nullptr, nullptr, &err));
        OCL_CHECK(err, q = cl::CommandQueue(context, device, CL_QUEUE_PROFILING_ENABLE, &err));
        std::cout << "Trying to program device[" << i << "]: "
                  << device.getInfo<CL_DEVICE_NAME>() << std::endl;
        // Create the program from the binary and build it.
        program = cl::Program(context, {device}, bins, nullptr, &err);
        if (err != CL_SUCCESS) {
            std::cout << "Failed to program device[" << i << "]\n";
        } else {
        // Program successful, create the kernel object.
            std::cout << "Device[" << i << "]: program successful!\n";
            OCL_CHECK(err, krnl = cl::Kernel(program, "serialize", &err));
            valid_device = true;
            break; // Found a valid device, no need to check further.
        }
    }
    // If no valid device was found and programmed, exit.
    if (!valid_device) {
        std::cout << "ERROR: Failed to program any device\n";
        return EXIT_FAILURE;
    }

    // 5) Create buffers
    OCL_CHECK(err, cl::Buffer buf_in(context,
        CL_MEM_USE_HOST_PTR | CL_MEM_READ_ONLY,
        product.flat_buf.size,
        product.flat_buf.data,
        &err));

    OCL_CHECK(err, cl::Buffer buf_out(context,
        CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY,
        out_buf.size(),
        out_buf.data(),
        &err));

    OCL_CHECK(err, cl::Buffer buf_outsize(context,
        CL_MEM_USE_HOST_PTR | CL_MEM_WRITE_ONLY,
        sizeof(int),
        out_size.data(),
        &err));

    // 6) Set args
    int ai = 0;
    OCL_CHECK(err, err = krnl.setArg(ai++, buf_in));
    OCL_CHECK(err, err = krnl.setArg(ai++, buf_out));
    OCL_CHECK(err, err = krnl.setArg(ai++, buf_outsize));
    OCL_CHECK(err, err = krnl.setArg(ai++, num_fields));

    // 7) Transfer / run
    // Copy input data from host to device global memory.
    std::cout << "PCIE transfer (input)..." << std::endl;
    auto start1 = std::chrono::high_resolution_clock::now();
    OCL_CHECK(err, err = q.enqueueMigrateMemObjects({buf_in}, 0));
    q.finish();
    auto end1 = std::chrono::high_resolution_clock::now();
    std::cout << "PCIE transfer (input) finished." << std::endl;
    
    std::cout << "Launching kernel..." << std::endl;
    auto start2 = std::chrono::high_resolution_clock::now();
    OCL_CHECK(err, err = q.enqueueTask(krnl));
    q.finish();
    auto end2 = std::chrono::high_resolution_clock::now();
    std::cout << "Kernel finished." << std::endl;
    
    // Copy Result from Device Global Memory to Host Local Memory.
    std::cout << "PCIE transfer (output) ..." << std::endl;
    auto start3 = std::chrono::high_resolution_clock::now();
    OCL_CHECK(err, err = q.enqueueMigrateMemObjects({buf_out, buf_outsize}, CL_MIGRATE_MEM_OBJECT_HOST));
    q.finish();
    auto end3 = std::chrono::high_resolution_clock::now();
    std::cout << "PCIE transfer (output) finished." << std::endl;
    
    //8) exec time
    double exec_time_ns1 = std::chrono::duration_cast<std::chrono::nanoseconds>(end1 - start1).count();
    double exec_time1 = exec_time_ns1 * 1e-9;
    
    std::cout << "PCIE transfer (input) execution Time: " << exec_time1 << "s" << std::endl;
    
    double exec_time_ns2 = std::chrono::duration_cast<std::chrono::nanoseconds>(end2 - start2).count();
    double exec_time2 = exec_time_ns2 * 1e-9;
    
    std::cout << "Kernel execution Time: " << exec_time2 << "s" << std::endl;
    
    double exec_time_ns3 = std::chrono::duration_cast<std::chrono::nanoseconds>(end3 - start3).count();
    double exec_time3 = exec_time_ns3 * 1e-9;
    
    std::cout << "PCIE transfer (output) execution Time: " << exec_time3 << "s" << std::endl;
    
    
    
    //9) Debug: FPGA raw output hexdump
    printf("Device out_size (vectors of 32 bytes): %d\n", out_size[0]);
    int vec_count = out_size[0];
    size_t total_bytes = static_cast<size_t>(vec_count) * OUT_VEC_W;
    if (total_bytes > out_buf.size()) {
        total_bytes = out_buf.size();
        std::cerr << "WARNING: Truncated output due to small buffer size\n";
    }
  
    /*
    printf("Serialized FPGA output (%zu bytes):\n", total_bytes);
    for (size_t i = 0; i < total_bytes; ++i) {
        printf("%02x ", out_buf[i]);
        if ((i + 1) % OUT_VEC_W == 0) printf("\n");
    }
    if (total_bytes % OUT_VEC_W) printf("\n");
    */
    
    // Write to binary file
    std::ofstream ofs("fpga_output.bin", std::ios::binary);
    if (!ofs) {
        std::cerr << "ERROR: Could not open output file\n";
    } else {
        ofs.write(reinterpret_cast<const char*>(out_buf.data()), total_bytes);
        ofs.close();
        std::cout << "FPGA output written to fpga_output.data (" << total_bytes << " bytes)\n";
    }


/*
    // 10) Compare FPGA output with software reference output
    
    std::ifstream sw_if("software_output.bin", std::ios::binary | std::ios::ate);
    if (!sw_if) {
        std::cerr << "ERROR: Could not open software_output.bin\n";
        return EXIT_FAILURE;
    }

    size_t sw_size = sw_if.tellg();
    sw_if.seekg(0, std::ios::beg);
    std::vector<u8> sw_buf(sw_size);
    sw_if.read(reinterpret_cast<char*>(sw_buf.data()), sw_size);
    sw_if.close();

    bool match = true;

    if (sw_size != total_bytes) {
        std::cerr << "Size mismatch: FPGA = " << total_bytes << " bytes, SW = " << sw_size << " bytes\n";
        match = false;
    } else {
        for (size_t i = 0; i < total_bytes; i++) {
            if (out_buf[i] != sw_buf[i]) {
                std::cerr << "Mismatch at byte " << i
                          << " FPGA=" << std::hex << (int)out_buf[i]
                          << " SW=" << std::hex << (int)sw_buf[i]
                          << std::dec << "\n";
                match = false;
                break; // exit at first mismatch
            }
        }
    }

    if (match) {
        std::cout << "TEST PASSED: FPGA output matches software_output.bin\n";
        return EXIT_SUCCESS;
    } else {
        std::cout << "TEST FAILED: FPGA output differs from software_output.bin\n";
        return EXIT_FAILURE;
    }


*/
    
    
    
    return 0;
}
