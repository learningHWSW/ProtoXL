Hardware Configuration
======================

ProtoXL provides a parameterized hardware configuration flow. This allows developers to easily scale the design without manually editing hardware description code.

Parameterization
----------------

All hardware and software compilation parameters are defined in a JSON configuration file (typically ``hw_config.json``).

Below is an example of a typical ``hw_config.json`` configuration:

.. code-block:: json

   {
       "num_pes": 8,
       "num_iter": 1,
       "alignment": 16,
       "max_pir_size_mb": 64,
       "dma_alignment": 4096,
       "page_size_2mb": 2097152,
       "write_burstlen": 256,
       "ext_fifo_size": 262144,
       "blk_size_log": 14,
       "sublen": 32,
       "ext_fifo_burstlen": 256,
       "ext_fifo_burstnum": 1024,
       "ext_fifo_len_depth": 1022,
       "max_stack_depth": 15,
       "platform": "xilinx_u55c_gen3x16_xdma_3_202210_1",
       "kernel_freq_mhz": 300,
       "target_device_name": "u55c",
       "rec_stream_depth": 2,
       "pass_stream_depth": 8,
       "enc_stream_depth": 8,
       "len_streams_depth": 512,
       "output_stream_depth_mult": 2
   }

Key Parameter Descriptions
~~~~~~~~~~~~~~~~~~~~~~~~~~

Software & Buffer Parameters
............................

* **num_pes**: The number of parallel Processing Elements (PEs) instantiated on the FPGA and corresponding host threads. (Valid range: 1 to 16).
* **num_iter**: The number of kernel execution iterations.
* **alignment**: Memory alignment unit in bytes (typically 16).
* **max_pir_size_mb**: Total Pre-serialization Intermediate Representation (PIR) buffer size allocated in the host memory (in MB).
* **dma_alignment**: Memory alignment required for DMA transfers (typically 4096 bytes / 4KB).
* **page_size_2mb**: Size of a 2MB hugepage in bytes (2097152), used for pinning host buffers.

Hardware & Stream Parameters
............................

* **write_burstlen**: AXI write burst length for external memory writes.
* **ext_fifo_size**: Depth of the external field FIFO queues.
* **blk_size_log**: Log2 of the PIR block size. A value of 14 translates to a block size of 16,384 bytes (16KB).
* **sublen**: Bitwidth of the sub-length fields in the parser (typically 32-bit).
* **ext_fifo_burstlen** / **ext_fifo_burstnum**: Burst length and count for the external FIFO stream.
* **ext_fifo_len_depth**: Depth of the external length stream FIFO.
* **max_stack_depth**: Maximum supported nesting depth of embedded Protobuf messages.
* **rec_stream_depth** / **pass_stream_depth** / **enc_stream_depth**: Depth of HLS streams for reconstruct, pass-through, and encoding blocks.
* **len_streams_depth**: Depth of the message length streams.
* **output_stream_depth_mult**: Multiplier factor used to size output streams to prevent backpressure.

Build & Device Parameters
.........................

* **platform**: The target AMD Vitis platform string (e.g., ``xilinx_u55c_gen3x16_xdma_3_202210_1``).
* **kernel_freq_mhz**: The target clock frequency (in MHz) for the FPGA kernel (e.g., 300 MHz).
* **target_device_name**: Substring used for filtering the target OpenCL device name (e.g., ``u55c``).

Configuration Engine
--------------------

At the repository level, ``protoxl/generate_hw.py`` acts as the top-level configuration engine.

Usage
~~~~~

To apply parameters and regenerate source and configuration files, run the script from the ``protoxl/`` directory:

.. code-block:: bash

   python3 generate_hw.py --config hw_config.json

Details
~~~~~~~

* **Role**: Reads configuration parameters (from a JSON file or command-line arguments), validates architectural constraints, and dynamically rewrites the HLS headers, host application configuration, Vitis linker settings, and physical optimization scripts.
* **Outputs**:
  * ``src/serialize.h``: Defines parameters and constants for the FPGA HLS kernel.
  * ``src/host.cpp``: Updates buffer sizes and thread mapping configuration for the host.
  * ``makefile_us_alveo.mk``: Updates platform settings and build options.
  * ``link_config.ini``: Configures physical AXI ports mapping to HBM channels.
  * ``rs_u55c.py``: Generates the physical layout placement and routing script for RapidStream.
