Introduction
============

Welcome to **ProtoXL**, a general-purpose FPGA framework for Protocol Buffers (Protobuf) serialization in a Compute Express Link (CXL) Type-2 environment.

What is ProtoXL?
----------------

Protocol Buffers (Protobuf) is a widely used serialization library for structured data. However, the serialization process is highly CPU-intensive, involving extensive pointer-chasing and hierarchical message parsing.

Offloading serialization to traditional PCIe-based FPGAs has been impractical due to two key issues:

1. **Coherence Overhead**: Traversing nested, pointer-rich objects across the host-device boundary requires frequent coherent pointer-chasing, causing high latency.

2. **Dynamic Serialization Pipelines**: Standard FPGAs lack efficient support for dynamic memory allocations and variable-length field processing.

ProtoXL addresses these challenges by introducing a software-hardware co-design:

- **Pre-serialization Intermediate Representation (PIR)**: A host-constructed, contiguous, hardware-friendly stream representation that linearizes pointer-rich structures.

- **Streaming FPGA Serializer**: A high-throughput, pipelined hardware architecture that handles forward length dependencies and packs variable-width output.

Key Features
------------

- **General-Purpose CXL Offloading**: The first general-purpose Protobuf serialization accelerator targeted at commodity CXL Type-2 FPGA platforms.
- **End-to-End Latency Reduction**: Combines ahead-of-time (AOT) schema compilation with dynamic runtime field population, achieving massive latency improvements.
- **High-Throughput Serialization**: A multi-Processing Element (PE) pipeline sustaining gigabytes-per-second serialization throughput.
- **PIR**: A cross-device intermediate representation that regularizes pointer-rich and hierarchically nested Protobuf objects into a contiguous hardware-friendly stream.

System Architecture
-------------------

The ProtoXL framework is split into two layers:

1. **Host-Side (C++ & OpenMP)**:

- Compiles a standard `.proto` schema into optimized layout tables.

- Populates field data directly into the contiguous **PIR** buffer at runtime.

- Orchestrates multi-PE execution via OpenCL and Xilinx Runtime (XRT).


2. **FPGA-Side (Vitis HLS & OpenCL Kernel)**:

- Standard processing blocks read the PIR stream.

- Writes the completed binary stream back to memory.
