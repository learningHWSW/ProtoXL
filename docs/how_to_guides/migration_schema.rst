Migration Schema for PIR
========================

This guide walks you through migrating a standard Protobuf schema to the ProtoXL-optimized PIR (Pre-serialization Intermediate Representation) layout.

Migration Workflow
------------------
.. code-block:: text

   ┌───────────────────────────┐
   │ 1. Define Protobuf Schema │
   └─────────────┬─────────────┘
                 │
                 ▼
   ┌───────────────────────────┐
   │  2. Run Code Generators   │
   └─────────────┬─────────────┘
                 │
                 ▼
   ┌───────────────────────────┐
   │3. Integrate Host Wrappers │
   └───────────────────────────┘

----

Important Rules for Schema and .inc Files
-----------------------------------------

To ensure that the ProtoXL generators and ``runtime_inc_parser.h`` can correctly parse your schema and C++ ``.inc`` files, you **MUST** strictly adhere to the following structural rules:

**1. Schema (.proto) Rules:**
*   **Message Definitions**: Define your messages with clear, identifiable structures (e.g., ``message Mxx { ... }``). Supported field types include standard scalars, strings, nested messages, and ``repeated`` fields.

    *   For example, repeated primitive or string fields should be declared as:
        
        .. code-block:: protobuf
           
           message M1 {
             repeated string ip = 1;
             repeated int32 response_status = 4;
           }

**2. .inc / Host Application C++ Rules:**
*   **Function Signature**: The function definition for setting fields must strictly follow the pointer-based format so the parser can locate it:
    
    .. code-block:: cpp
       
       int M10_Set_F1(M10* message, M10* other_message, std::string* serialized) { ... }

*   **Pointer Access Only**: You must use the arrow operator (``->``) to access object setters, not the dot operator (``.``). 
    *   **Correct**: ``message->set_i64(301);``
    *   **Incorrect**: ``message.set_i64(301);``
*   **No Chained `mutable_` Calls**: The line-by-line parser does not support chained ``mutable_`` method calls. You must break them down into separate variables.
    *   **Correct**:
        
        .. code-block:: cpp

           M3* lev2a = lev1_item1->mutable_lev2a();
           M4* lev3a = lev2a->mutable_lev3();

    *   **Incorrect**: ``M4* lev3a = lev1_item1->mutable_lev2a()->mutable_lev3();``
*   **Repeated Submessage Factory**: When adding elements to a repeated submessage field, assign it to a pointer first:
    
    .. code-block:: cpp
       
       auto* s = message->add_sequences();
       s->set_sequence_id(32);
*   **Repeated Primitive Array Assignment**: When adding elements to a repeated primitive field (like strings or integers), you should declare a static const array and use either a range-based for loop or the ``->Add()`` method:
    
    .. code-block:: cpp
       
       int M10_Set_F1(M10* message, M10* other_message, std::string* serialized) {
         // Using range-based for loop (e.g., for strings)
         static const char* ip_data_0[] = {"10.128.2.1", "10.131.2.1"};
         for(const char* val : ip_data_0) message->add_ip(val);
         
         // Using ->Add() (e.g., for scalars)
         static const int32_t response_status_data_0[] = {200, 302, 200};
         message->mutable_response_status()->Add(
             response_status_data_0, 
             response_status_data_0 + (sizeof(response_status_data_0)/sizeof(response_status_data_0[0]))
         );
       }

**Summary of .inc API Usage**

.. list-table:: 
   :widths: 25 25 50
   :header-rows: 1

   * - Field Type
     - Action
     - API Example
   * - Scalar / String
     - Set single value
     - ``message->set_fieldName(value);``
   * - Nested Message
     - Get mutable pointer
     - ``M_Sub* sub = message->mutable_fieldName();``
   * - Repeated Message
     - Add new element
     - ``auto* sub = message->add_fieldName();``
   * - Repeated String
     - Add values via loop
     - ``for(const char* v : arr) message->add_fieldName(v);``
   * - Repeated Scalar
     - Add array block
     - ``message->mutable_fieldName()->Add(arr, arr + size);``

----

Step 1: Define Your Schema & Data
---------------------------------

First, define your message structures in a standard Protobuf schema file (e.g., ``benchmark.proto``) using the ``proto3`` syntax.

**1. Schema Definition (benchmark.proto)**

.. code-block:: protobuf

   syntax = "proto3";

   message M4 {
     repeated uint64 ru64 = 1;
   }

   message M3 {
     M4 lev3 = 1;
   }

   message M2 {
     M3 lev2a = 1;
     M3 lev2b = 2;
   }

   message M1 {
     int64 i64 = 1;
     string str = 2;
     double fp64 = 3;
     M2 lev1 = 4;
   }

**2. Traditional C++ Representation**

In a traditional application, you would populate and serialize this message using Google's default Protobuf APIs like this:

.. code-block:: cpp

   // Traditional slow way: Dynamic memory allocations and serialization
   M1 message;
   message.set_i64(301);
   message.set_str("Hi");
   message.set_fp64(42.0);

   M2* lev1_item1 = message.mutable_lev1();

   M4* lev3a = lev1_item1->mutable_lev2a()->mutable_lev3();
   lev3a->add_ru64(10);

   M4* lev3b = lev1_item1->mutable_lev2b()->mutable_lev3();
   lev3b->add_ru64(20);
   lev3b->add_ru64(30);

   std::string serialized;
   message.SerializeToString(&serialized);

----

Step 2: Update the Host Application with PIR Wrappers
------------------------------------------------------

In your C++ host code, replace standard Protobuf serialization calls with the generated PIR wrapper functions to stream serialized bytes directly to the FPGA.

.. code-block:: cpp

   int M10_Set_F1(M10* message, M10* other_message, std::string* serialized) {
     message->set_i64(301);
     message->set_str("Hi");
     message->set_fp64(42.0);

     M2* lev1_item1 = message->mutable_lev1();

     M3* lev2a = lev1_item1->mutable_lev2a();
     M4* lev3a = lev2a->mutable_lev3();
     lev3a->add_ru64(10);

     M3* lev2b = lev1_item1->mutable_lev2b();
     M4* lev3b = lev2b->mutable_lev3();
     lev3b->add_ru64(20);
     lev3b->add_ru64(30);
   }

----

Step 3: Run Code Generators
---------------------------

Run the AOT compiler scripts located in the benchmark suite directory (e.g., ``testbench/hw/bench0/``) to compile your ``.proto`` schema into custom C++ PIR headers:

.. code-block:: bash

   # 1. Generate the static C++ struct structures (benchmark_data.h)
   python3 gen_prepare_data.py -i benchmark.proto > benchmark_data.h

   # 2. Generate the FPGA-friendly wrapper classes and serialization setters (fpga_wrappers.h)
   python3 gen_wrapper.py -i benchmark.proto --syntax proto3 > fpga_wrappers.h
   python3 gen_set_data.py -i benchmark.proto >> fpga_wrappers.h

   # 3. Generate the static host-side registry parser (runtime_parser.h)
   python3 gen_runtime_parser.py -i benchmark.proto > runtime_parser.h

What these files do:
* **``benchmark_data.h``**: Contains standard C++ representation structs (e.g., ``RawData_M1``) representing the layout.
* **``fpga_wrappers.h``**: Generates custom wrapper classes (e.g., ``FPGA_Friendly_M1``) and fast serialization functions (e.g., ``run_fill_M1``) that write sequentially directly to the 16-byte aligned PIR buffer.
* **``runtime_parser.h``**: Generates lookup metadata and tables for runtime execution.

----