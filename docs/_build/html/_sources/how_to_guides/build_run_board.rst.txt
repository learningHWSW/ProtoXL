Build & Run on Board
====================

This guide describes how to synthesize the ProtoXL design into a hardware bitstream and execute it on an actual AMD Alveo U55C board.

FPGA Board Synthesis (TARGET=hw)
--------------------------------

Compiling the design for real hardware requires running full synthesis and place-and-route. This process typically takes several hours.

1. Navigate to the ``protoxl`` directory:

.. code-block:: bash

   cd protoxl

2. Trigger the hardware build for a specific benchmark (e.g. ``bench0``):

.. code-block:: bash

   make build TARGET=hw BENCHMARK=bench0

This command generates the hardware container file (``.xclbin``) inside the ``build_dir.hw.xilinx_u55c_gen3x16_xdma_3_202210_1/`` directory.

Timing and Frequency Optimization
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The build parameters inside ``makefile_us_alveo.mk`` specify a target kernel clock frequency of 300MHz:

.. code-block:: make

   VPP_LDFLAGS += --kernel_frequency 300
   VPP_LDFLAGS += --vivado.prop run.impl_1.strategy=Congestion_SpreadLogic_high

If the compilation fails to close timing, you can adjust these properties in ``makefile_us_alveo.mk`` or tune the parameters in ``hw_config.json``.

Running on the Board
--------------------

Once the build is complete (or if you are using a pre-built bitstream):

1. Program the board and run the host application:

.. code-block:: bash

   make run TARGET=hw BENCHMARK=bench0

2. Run All Benchmarks:

To evaluate the accelerator performance across all predefined workloads, run:

.. code-block:: bash

   make run TARGET=hw BENCHMARK=all

Verification and Performance Reports
------------------------------------

The run logs will be output to ``summary.csv`` and console stdout. Verify that the output prints:

.. code-block:: text

   [TEST PASSED] (All serialized outputs verified successfully!)

You can inspect:
* **Throughput (GB/s)**: Total serialized bytes divided by the FPGA kernel run time.
* **PIR Population Time**: The host CPU overhead.
* **FPGA Kernel Time**: The actual processing time on the Alveo U55C card.
