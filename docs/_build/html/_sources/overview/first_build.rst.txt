First Build and Run
===================

This page guides you through building and running your first benchmark in software-only and software-emulated hardware modes.

Software-Only Benchmark Build & Run
-----------------------------------

To verify that the schema compiler and the serialization baseline compile correctly, we start with the CPU-based software-only benchmark.

1. Navigate to the software bench0 folder:

.. code-block:: bash

   cd testbench/sw/bench0

2. Generate code and execute using Makefile:

.. code-block:: bash

   # Clean, generate OMP templates, compile with Bazel, and run
   make

3. Customize run options:

.. code-block:: bash

   # Run with 8 threads and working set size of 2000 messages
   make run THREADS=8 SIZE=2000

The binary will generate dummy Protobuf objects, serialize/deserialize them using OpenMP threads, and save serialized outputs to the ``results/`` directory.

FPGA Software Emulation Build & Run
-----------------------------------

Software Emulation (``sw_emu``) compiles the C++ host application and the FPGA C++ OpenCL kernels to run entirely on the CPU. It is extremely useful for verifying behavioral correctness before generating FPGA bitstreams.

1. Navigate to the ``protoxl`` accelerator directory:

.. code-block:: bash

   cd protoxl

2. Build for Software Emulation target:

.. code-block:: bash

   make build TARGET=sw_emu BENCHMARK=bench0

3. Run the compiled application:

.. code-block:: bash

   make run TARGET=sw_emu BENCHMARK=bench0

4. Expected Output:

The execution log should print out benchmark details, the hardware setup (e.g. 8 PEs), verification results, and performance statistics:

.. code-block:: text

   Platform: Xilinx
   Device: xilinx_u55c_gen3x16_xdma_3_202210_1
   [INFO] Found 8 Processing Elements
   [INFO] Processing bench0...
   ...
   [TEST PASSED] (All serialized outputs verified successfully!)
   PIR Population Time (Avg): xx ms
   FPGA Kernel Time (Avg)   : xx ms
