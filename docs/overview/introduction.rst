Introduction
============

Welcome to **ProtoXL**, a general-purpose FPGA framework for Protocol Buffers (Protobuf) serialization in a Compute Express Link (CXL) Type-2 environment.

.. note::
   If you are completely new to Protobuf or FPGA, check the **Key Concepts** section below before reading further.

----

Key Concepts (Glossary)
-----------------------

Before diving in, here are the key terms you will encounter throughout this documentation:

.. list-table::
   :widths: 25 75
   :header-rows: 1

   * - Term
     - What it means
   * - **Protobuf (Protocol Buffers)**
     - A Google-designed format for serializing structured data into compact binary. Think of it as a faster, smaller alternative to JSON.
   * - **Serialization**
     - The process of converting a data structure (e.g., a C++ object) into a linear stream of bytes so it can be stored or transmitted.
   * - **FPGA**
     - A reconfigurable hardware chip that can be programmed to execute custom logic pipelines in parallel — much faster than CPU for specific workloads.
   * - **CXL (Compute Express Link)**
     - A high-speed, low-latency interconnect standard that allows the CPU and FPGA to share the same memory space coherently.
   * - **PIR (Pre-serialization Intermediate Representation)**
     - ProtoXL's key innovation. A flat, contiguous memory layout that represents a Protobuf message in a way the FPGA can process without chasing pointers.
   * - **PE (Processing Element)**
     - A single hardware serialization pipeline unit on the FPGA. ProtoXL uses multiple PEs in parallel for higher throughput.
   * - **AOT (Ahead-of-Time) Compilation**
     - Compiling the schema structure *before* runtime, so the FPGA kernel only handles dynamic field values at execution time.

----

What is ProtoXL?
----------------

Protocol Buffers (Protobuf) is a widely used serialization library for structured data. However, the serialization process is highly CPU-intensive, involving extensive pointer-chasing and hierarchical message parsing.

Offloading serialization to traditional PCIe-based FPGAs has been impractical due to two key issues:

1. **Coherence Overhead**: Traversing nested, pointer-rich objects across the host-device boundary requires frequent coherent pointer-chasing, causing high latency.

2. **Dynamic Serialization Pipelines**: Standard FPGAs lack efficient support for dynamic memory allocations and variable-length field processing.

ProtoXL addresses these challenges by introducing a software-hardware co-design:

- **Pre-serialization Intermediate Representation (PIR)**: A host-constructed, contiguous, hardware-friendly stream representation that linearizes pointer-rich structures.

- **Streaming FPGA Serializer**: A high-throughput, pipelined hardware architecture that handles forward length dependencies and packs variable-width output.

----

System Architecture
-------------------

The ProtoXL framework is split into two layers:

.. code-block:: text

   ┌─────────────────────────────────────────────────┐
   │                HOST SIDE (CPU)                  │
   │                                                 │
   │  1. .proto schema  ──►  AOT Compiler Scripts    │
   │     (benchmark.proto)   (Python generators)     │
   │                              │                  │
   │                              ▼                  │
   │                     Generated C++ Headers       │
   │             (benchmark_data.h, fpga_wrappers.h) │
   │                              │                  │
   │  2. User Data  ─────────────►│                  │
   │     (benchmark.inc)          ▼                  │
   │                         PIR Buffer              │
   │                    (flat, contiguous memory)    │
   └──────────────────────────────┬──────────────────┘
                                  │ CXL / PCIe
   ┌──────────────────────────────▼──────────────────┐
   │               FPGA SIDE (Alveo U55C)            │
   │                                                 │
   │    PE 0 ─┐                                      │
   │    PE 1 ─┤                                      │
   │    PE 2 ─┼─► Streaming Serializer ──► HBM       │
   │    ...   │   (reads PIR, writes binary)         │
   │    PE N ─┘                                      │
   └─────────────────────────────────────────────────┘

**Step 1 (AOT)**: Python scripts compile your ``.proto`` schema into optimized C++ layout headers *once*.

**Step 2 (Runtime)**: Your host code populates field values into the flat PIR buffer using the generated ``benchmark.inc`` functions.

**Step 3 (FPGA)**: Multiple PEs read the PIR stream in parallel and write the final Protobuf binary output to HBM memory.

----

Key Features
------------

- **General-Purpose CXL Offloading**: The first general-purpose Protobuf serialization accelerator targeted at commodity CXL Type-2 FPGA platforms.
- **End-to-End Latency Reduction**: Combines ahead-of-time (AOT) schema compilation with dynamic runtime field population, achieving massive latency improvements.
- **High-Throughput Serialization**: A multi-Processing Element (PE) pipeline sustaining gigabytes-per-second serialization throughput.
- **PIR**: A cross-device intermediate representation that regularizes pointer-rich and hierarchically nested Protobuf objects into a contiguous hardware-friendly stream.

----

Where to Go Next
----------------

* → **Install ProtoXL**: :doc:`installation`
* → **Run your first benchmark**: :doc:`first_build`
* → **Understand how PIR works internally**: :doc:`../how_protoxl_works/programming_model`
