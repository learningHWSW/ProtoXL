The Compile Pipeline
====================

The compile pipeline of ProtoXL translates a standard Protobuf layout schema into a highly customized hardware-software interface.

Overview
--------

ProtoXL replaces standard Protobuf dynamic reflection with an **Ahead-Of-Time (AOT) Code Generation** flow. This ensures that the host-side PIR generation code and the FPGA HLS kernel match the exact layout of the target schema.

.. code-block:: text

   [benchmark.proto]
          │
          ├─────────────────────────┐
          ▼                         ▼
   [gen_runtime_parser.py]   [gen_wrapper.py/gen_prepare_data.py]
          │                         │
          ▼                         ▼
   [runtime_parser.h]        [fpga_wrappers.h / benchmark_data.h]
          │                         │
          ▼                         ▼
   [Host Application]        [HLS Compiler (Vitis)]

Generator Scripts
-----------------

The framework uses several Python generator scripts under ``testbench/hw/<benchmark>/``:

1. ``gen_prepare_data.py``
~~~~~~~~~~~~~~~~~~~~~~~~~~
* **Output**: ``benchmark_data.h``
* **Role**: Analyzes the message types in the ``.proto`` file and generates static descriptors. These describe the wire types, field IDs, and structure layouts for the FPGA-side parser.

2. ``gen_wrapper.py`` & ``gen_set_data.py``
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* **Output**: ``fpga_wrappers.h``
* **Role**: Generates convenient C++ helper structures for the host. It creates functions to allocate, populate (set fields), and destroy messages in the PIR representation.

3. ``gen_runtime_parser.py``
~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* **Output**: ``runtime_parser.h``
* **Role**: Generates the host-side parser. This script compiles the schema traversal into static sequential routines, replacing the standard slow recursive serialization.

Parameterization Engine
-----------------------

At the repository level, ``protoxl/generate_hw.py`` acts as the top-level configuration engine:

.. code-block:: bash

   python3 generate_hw.py --config hw_config.json

This script reads parameters (like number of PEs, buffer sizes, AXI burst lengths, and HLS stream depths) and dynamically re-writes:
* **HLS parameters** in ``serialize.h`` and ``protoxl.cpp``.
* **Host code configuration** in ``host.cpp``.
* **Build settings** in ``makefile_us_alveo.mk``.
