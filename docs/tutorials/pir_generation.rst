Lab 1: PIR Generation
=====================

In this lab, you will learn how to write a simple Protobuf schema, compile it using ProtoXL's generator scripts, and inspect the resulting Pre-serialization Intermediate Representation (PIR) layout headers.

Prerequisites
-------------
* Completed the :doc:`../overview/installation`.

Step 1: Inspect the Protobuf Definition
---------------------------------------

Let's look at a sample Protobuf schema ``benchmark.proto`` under ``testbench/hw/bench0/``:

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

Here, message ``M1`` contains a nested message ``M2`` (field 2), which introduces pointer structures in standard C++ serialization.

Step 2: Generate layout tables
------------------------------

Run the Makefile in the ``bench0`` directory to trigger all Python generator scripts:

.. code-block:: bash

   cd testbench/hw/bench0
   make clean
   make all

This will execute:
* ``gen_prepare_data.py`` to create ``benchmark_data.h``.
* ``gen_wrapper.py`` and ``gen_set_data.py`` to create ``fpga_wrappers.h``.
* ``gen_runtime_parser.py`` to create ``runtime_parser.h``.

Step 3: Analyze the Generated Headers
-------------------------------------

Open ``fpga_wrappers.h`` to see the generated structures. You will find that instead of standard Protobuf objects, ProtoXL generates flat C++ structure wrappers:

.. code-block:: cpp

   struct M2_Wrapper {
     int64_t f1;
     // Helper fields to map string/bytes length
     uint32_t f2_len;
     const uint8_t* f2_data;
   };

   struct M1_Wrapper {
     M2_Wrapper* f1;
     int64_t f3;
   };

These structures allow the host to populate field values directly into flat memory blocks, avoiding standard dynamic allocation trees entirely. The generated compiler writes the data sequentially, appending headers and payload lengths in the exact format the FPGA expects.
