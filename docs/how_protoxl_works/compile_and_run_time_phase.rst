The AOT Preparation Phase and Runtime Phase
===========================================


To reduce end-to-end latency from application value generation to serialized wire-format production, ProtoXL separates execution into an ahead-of-time (AOT) preparation phase and a lightweight runtime phase.

Ahead-Of-Time (AOT) Preparation Phase
-------------------------------------

The ProtoXL framework translates a standard Protobuf layout schema into a customized Intermediate Representation (PIR) configuration during the compilation stage.

.. code-block:: text

   [benchmark.proto]
          │
          ├─────────────────────────┐
          ▼                         ▼
   [gen_runtime_parser.py]   [gen_wrapper.py / gen_prepare_data.py]
          │                         │
          ▼                         ▼
   [runtime_parser.h]        [fpga_wrappers.h / benchmark_data.h]
          │                         │
          ▼                         ▼
   [Host Application]        [HLS Compiler (Vitis)]

The generation flow splits into two paths:
* **Left Path (Software)**: Generates static schema-traversal parsing code for the host application to construct the PIR buffer without reflection.
* **Right Path (Hardware)**: Generates memory layout descriptors and utility headers required by Vitis HLS to synthesize the FPGA serialization kernel.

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
* **Role**: Creates helper functions for the host application to allocate, populate (set fields), and destroy messages in the PIR representation.

3. ``gen_runtime_parser.py``
~~~~~~~~~~~~~~~~~~~~~~~~~~~~
* **Output**: ``runtime_parser.h``
* **Role**: Compiles the message schema into static lookup tables and helper functions, allowing the host application to construct the PIR representation.


Runtime Phase
-------------

Programmers supply field values through ProtoXL APIs that mirror the standard Protobuf mutator methods. 

ProtoXL receives these values and, using the pre-generated hierarchical field headers, dynamically populates the Pre-serialization Intermediate Representation (PIR) buffer. 

PIR employs buffer pre-allocation and OpenMP-based multi-threading, allowing the PIR buffer for each FPGA serialization PE to be populated concurrently.

Runtime Engine Components
~~~~~~~~~~~~~~~~~~~~~~~~~

The host application links the following runtime headers to parse inputs and construct the PIR buffer:

1. ``runtime_inc_parser.h``
~~~~~~~~~~~~~~~~~~~~~~~~~~~
* **Role**: Parses workload source/configuration files at runtime and dynamically maps and initializes the base object's fields using the generated ``FieldEntry`` table.

2. ``runtime_populate.h``
~~~~~~~~~~~~~~~~~~~~~~~~~
* **Role**: Traverses the base object using the ``FieldEntry`` table to construct the linear PIR buffer. It handles value packing, alignment padding, and publishes block-ready flags to enable host-FPGA execution overlap.
