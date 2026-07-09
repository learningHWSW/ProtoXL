Lab 2: FPGA Execution
=====================

In this lab, you will run the ProtoXL accelerator in software emulation, analyze execution reports, and understand how the multi-PE architecture operates on the FPGA.

.. note::
   **Goal**: By the end of this lab, you will understand how to build and run a ProtoXL benchmark in software emulation and how to interpret the performance summary output.

Prerequisites
-------------

* Completed :doc:`pir_generation` (Lab 1).
* Sourced Vitis and XRT environment variables.

----

Step 1: Build for Emulation
---------------------------

Navigate to the ``protoxl/`` directory and build the software emulation target:

.. code-block:: bash

   cd protoxl
   make build TARGET=sw_emu BENCHMARK=[custom_benchmark]

This compiles both the host C++ code (incorporating the generated headers from Lab 1) and the Vitis HLS hardware kernel (``protoxl.cpp``).

.. important::
   **Before running, you must register your custom workload in the benchmark registry.**

   The ProtoXL runtime discovers benchmarks through a registry system. Before ``make run`` will recognize your ``[custom_benchmark]``, you must add its registration entry in two files:

   **1. Declare the registration function in** ``protoxl/src/benchmark_registry.h``:

   .. code-block:: cpp

      // Add this line alongside the existing declarations:
      void register_custom_benchmark(std::vector<Workload>& workloads);

   **2. Implement the registration function in** ``protoxl/src/benchmark_registry.cpp``:

   .. code-block:: cpp

      #ifdef ENABLE_custom_benchmark
      void register_custom_benchmark(std::vector<Workload>& workloads) {
          std::string suite = "custom_benchmark";
          std::cout << "[INFO] Registering " << suite << " Workloads..." << std::endl;
          workloads.push_back(create_workload<RawData_M1, FPGA_Friendly_M1>(
              suite, "M1", 1, "M1_Set_F1",
              [](auto& w) { /* reserve calls if needed */ },
              run_fill_M1,
              [](std::vector<FieldEntry>& table) { build_table_generic<RawData_M1>(table); }
          ));
      }
      #else
      void register_custom_benchmark(std::vector<Workload>& workloads) {}
      #endif

   The ``create_workload<RawT, WrapT>`` template connects your ``RawData_*`` structs (from ``benchmark_data.h``), FPGA wrapper (from ``fpga_wrappers.h``), and the ``benchmark.inc`` data-population function together. The ``suite`` name must match the benchmark folder name under ``testbench/hw/``.

----

Step 2: Run and Capture Trace
-----------------------------

Run the simulation:

.. code-block:: bash

   make run TARGET=sw_emu BENCHMARK=[custom_benchmark]

----

Step 3: Analyze Performance Statistics
--------------------------------------

After a successful run, inspect the output in the console. You will see performance summaries like:

.. code-block:: text

   ========================================
   ProtoXL Performance Summary
   ========================================
   Processing Elements (PEs) : 8
   Total Iterations          : 1
   PIR Population Time (Avg) : .. ms
   FPGA Kernel Time (Avg)    : .. ms
   Total Serialized Bytes    : .. bytes
   Estimated Throughput      : .. GB/s
   [TEST PASSED] (All serialized outputs verified successfully!)

Analyzing the Steps
-------------------

1. **PIR Population**: This is the host-side step where OpenMP threads populated the flat PIR buffer. In this example, it took only **0.124 ms**.
2. **FPGA Kernel Execution**: The FPGA read the PIR stream via AXI interfaces, parsed the headers in pipeline, computed length offsets using hardware stacks, and packed the serialized bytes. It processed the entire workload in **0.849 ms**.
3. **Verification**: The host validated the FPGA-generated output byte-by-byte against standard Protobuf libraries to confirm correctness.

----

Where to Go Next
----------------

* You have now run the full ProtoXL pipeline in software emulation and understand the key performance metrics.
* To migrate your own schema, follow :doc:`../how_to_guides/migration_schema`.
* To run on real FPGA hardware, follow :doc:`../how_to_guides/build_run_board`.
