Lab 2: FPGA Execution
=====================

In this lab, you will run the ProtoXL accelerator in software emulation, analyze execution reports, and understand how the multi-PE architecture operates on the FPGA.

Prerequisites
-------------
* Completed :doc:`pir_generation` (Lab 1).
* Sourced Vitis and XRT environment variables.

Step 1: Build for Emulation
---------------------------

Navigate to the ``protoxl/`` directory and build the software emulation target:

.. code-block:: bash

   cd protoxl
   make build TARGET=sw_emu BENCHMARK=bench0

This compiles both the host C++ code (incorporating the generated headers from Lab 1) and the Vitis HLS hardware kernel (``protoxl.cpp``).

Step 2: Run and Capture Trace
-----------------------------

Run the simulation:

.. code-block:: bash

   make run TARGET=sw_emu BENCHMARK=bench0

Step 3: Analyze performance statistics
--------------------------------------

After a successful run, inspect the output in the console. You will see performance summaries like:

.. code-block:: text

   ========================================
   ProtoXL Performance Summary
   ========================================
   Processing Elements (PEs) : 8
   Total Iterations          : 1
   PIR Population Time (Avg) : 0.124 ms
   FPGA Kernel Time (Avg)    : 0.849 ms
   Total Serialized Bytes    : 1048576 bytes
   Estimated Throughput      : 1.23 GB/s
   [TEST PASSED] (All serialized outputs verified successfully!)

Analyzing the Steps
~~~~~~~~~~~~~~~~~~~

1. **PIR Population**: This is the host-side step where OpenMP threads populated the flat PIR buffer. In this example, it took only **0.124 ms**.
2. **FPGA Kernel Execution**: The FPGA read the PIR stream via AXI interfaces, parsed the headers in pipeline, computed length offsets using hardware stacks, and packed the serialized bytes. It processed the entire workload in **0.849 ms**.
3. **Verification**: The host validated the FPGA-generated output byte-by-byte against standard Protobuf libraries to confirm correctness.
