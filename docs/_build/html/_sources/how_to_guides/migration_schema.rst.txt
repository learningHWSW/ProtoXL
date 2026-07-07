Migration Schema for PIR
========================

This guide walks you through migrating a standard Protobuf schema to the ProtoXL-optimized PIR (Pre-serialization Intermediate Representation) layout.

Why Migration is Needed
-----------------------

Standard Protobuf uses dynamically allocated trees. To run on the ProtoXL FPGA accelerator, the schema layout must be analyzed ahead-of-time so the host can generate direct PIR population calls. 

Migration Workflow
------------------

1. Define Your Schema
~~~~~~~~~~~~~~~~~~~~~

Create your standard Protobuf file (e.g., ``benchmark.proto``). Ensure you specify ``syntax = "proto3";``.

.. code-block:: protobuf

   syntax = "proto3";
   package myproject;

   message Header {
     int32 version = 1;
     string device_id = 2;
   }

   message SensorData {
     Header header = 1;
     repeated double readings = 2;
     bool active = 3;
   }

2. Run Code Generators
~~~~~~~~~~~~~~~~~~~~~~

Use the compiler scripts in the benchmark directory to generate the PIR helper files:

.. code-block:: bash

   # Generate benchmark_data.h
   python3 gen_prepare_data.py -i benchmark.proto > benchmark_data.h

   # Generate fpga_wrappers.h and auto-generated data setters
   python3 gen_wrapper.py -i benchmark.proto --syntax proto3 > fpga_wrappers.h
   python3 gen_set_data.py -i benchmark.proto >> fpga_wrappers.h

   # Generate runtime_parser.h
   python3 gen_runtime_parser.py -i benchmark.proto > runtime_parser.h

These headers define direct PIR-mapping functions for your custom messages.

3. Update the Host Application
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In your host code, replace standard serialization calls with the generated PIR wrapper functions.

Instead of standard Protobuf writing:

.. code-block:: cpp

   // Traditional slow way:
   SensorData data;
   data.mutable_header()->set_version(1);
   data.mutable_header()->set_device_id("u55c");
   data.add_readings(24.5);
   data.set_active(true);
   data.SerializeToString(&output);

Use the PIR wrappers:

.. code-block:: cpp

   // Fast PIR population way:
   SensorData* msg = SensorData_Create_F1(&arena);
   SensorData_Set_Version(msg, 1);
   SensorData_Set_Device_Id(msg, "u55c");
   SensorData_Add_Readings(msg, 24.5);
   SensorData_Set_Active(msg, true);

   // This creates the contiguous PIR layout directly in memory, 
   // ready to be streamed to the FPGA.
