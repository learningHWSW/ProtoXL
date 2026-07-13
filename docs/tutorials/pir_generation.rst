Lab 1: PIR Generation
=====================

In this lab, you will learn how to write a simple Protobuf schema, compile it using ProtoXL's generator scripts, and inspect the resulting Pre-serialization Intermediate Representation (PIR) layout headers.

.. note::
   **Goal**: By the end of this lab, you will understand how a ``.proto`` schema becomes the C++ headers that ProtoXL uses to communicate with the FPGA.

Prerequisites
-------------

* Completed :doc:`../overview/installation`.
* Your shell has Vitis and XRT environment variables sourced.

----

Background: Why Do We Need Code Generation?
--------------------------------------------

When you define a Protobuf message like this:

.. code-block:: protobuf

   message M1 {
     int64 f1 = 1;
     string f2 = 2;
   }

Standard Protobuf generates C++ classes with hidden internal pointers, dynamic memory allocation, and a virtual dispatch mechanism. This is **pointer-rich** — the FPGA cannot directly traverse these structures across the CXL boundary without expensive coherent lookups.

ProtoXL's code generators solve this by converting the schema into **flat C++ structs and layout tables**, so the host can write all field data into one contiguous PIR buffer, and the FPGA can stream through it linearly without any pointer chasing.

.. code-block:: text

   .proto schema
        │
        ▼  (AOT code generators)
   ┌──────────────────────────────────────────────┐
   │ benchmark_data.h  - Flat C++ struct layout   │
   │ fpga_wrappers.h   - Serialization functions  │
   │ runtime_parser.h  - Runtime field registry   │
   └──────────────────────────────────────────────┘
        │
        ▼
   PIR Buffer  ──►  FPGA

----

Step 1: Inspect the Protobuf Definition
---------------------------------------

Navigate to the benchmark directory:

.. code-block:: bash

   cd testbench/hw/custom_benchmark

Open ``benchmark.proto``. You will see a schema like this:

.. code-block:: protobuf

   syntax = "proto3";
   package hyperprotobench;

   message M1 {
     message M2 {
       int64 f1 = 3;
       bytes f2 = 4;
     }
     M2 f1 = 2;
     int64 f3 = 4;
   }

Here, message ``M1`` contains a nested message ``M2`` (field 2). In standard Protobuf, this creates nested pointer structures that are expensive to traverse. ProtoXL's generator will flatten these into a contiguous layout.

----

Step 2: Generate Layout Tables
--------------------------------

Run the Makefile in the ``custom_benchmark`` directory to trigger all Python generator scripts:

.. code-block:: bash

   make clean
   make all

This executes the following scripts in order:

.. list-table::
   :widths: 35 65
   :header-rows: 1

   * - Script
     - What it generates
   * - ``gen_prepare_data.py``
     - ``benchmark_data.h``: Flat C++ struct definitions for the PIR layout.
   * - ``gen_wrapper.py`` + ``gen_set_data.py``
     - ``fpga_wrappers.h``: Serialization wrapper classes and field-setter functions.
   * - ``gen_runtime_parser.py``
     - ``runtime_parser.h``: A registry of field entries used by the runtime parser to map field names to offsets.

----

Step 3: Write Your Data Population (.inc) File
------------------------------------------------

The ``benchmark.inc`` file contains C++ functions that **fill the generated structures with actual data values**. It must follow strict formatting rules for the ``runtime_inc_parser.h`` to correctly parse it.

See :doc:`../how_to_guides/migration_schema` for the complete rules. Here is a minimal example:

.. code-block:: cpp

   int M1_Set_F1(M1* message, M1* other_message, std::string* serialized) {
     // Set a scalar field
     message->set_f3(42);

     // Set a nested message field
     M1::M2* nested = message->mutable_f1();
     nested->set_f1(100);
     nested->set_f2("hello");

     return 0;
   }

.. important::
   Always use the arrow operator (``->``) for pointer access. Do **not** chain ``mutable_`` calls — split them onto separate lines.

----

Where to Go Next
----------------

* You have now generated the PIR layout headers and understand how data flows from ``.proto`` to the FPGA.
* Continue to :doc:`fpga_execution` (Lab 2) to run the full pipeline in software emulation and see the performance results.
