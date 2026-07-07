Software Sim and Hardware Emulation
====================================

This guide describes how to run Software Simulation (``sw_emu``) and Hardware Emulation (``hw_emu``) to test and debug the ProtoXL accelerator before committing to long hardware compilation times.

Vitis Emulation Targets
------------------------

Xilinx Vitis provides two emulation environments:

1. **Software Emulation (sw_emu)**: Compiles the host application and kernel code into standard C++ and runs them on the host. This is fast to compile and useful for verifying functional correctness and software-side APIs.
2. **Hardware Emulation (hw_emu)**: Runs the RTL model of the synthesized FPGA kernel under an HDL simulator (like XSim). This helps check hardware bus transactions (AXI/HBM), latency characteristics, and hardware-specific timing behaviors, but compiles and runs much slower.

Running Software Emulation
--------------------------

1. Make sure your shell has Xilinx environment tools sourced.
2. Compile the design targeting ``sw_emu``:

.. code-block:: bash

   cd protoxl
   make build TARGET=sw_emu BENCHMARK=bench0

3. Run the compiled application:

.. code-block:: bash

   make run TARGET=sw_emu BENCHMARK=bench0

Running Hardware Emulation
--------------------------

1. Compile the design targeting ``hw_emu`` (takes longer due to RTL generation):

.. code-block:: bash

   cd protoxl
   make build TARGET=hw_emu BENCHMARK=bench0

2. Run the emulation:

.. code-block:: bash

   make run TARGET=hw_emu BENCHMARK=bench0

Debugging & Logs
----------------

When running in emulation, the Vitis/XRT runtime writes log outputs to several files in the ``protoxl/`` directory:

* ``compile.log``: Contains stdout/stderr logs from the kernel compilation step.
* ``sim_debug.log``: RTL simulation logs generated during ``hw_emu`` execution.
* ``xrt.run_summary``: A summary that can be opened in **Vitis Analyzer** to inspect execution timeline and performance bottlenecks.
* ``emconfig.json``: Automatically generated file that describes the simulated FPGA platform configuration. Do not modify this file.
