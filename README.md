## FPGA Protobuf Accelerator

> A high-performance Protocol Buffers serialization engine running on FPGA.

## Introduction
To offload CPU, achieve deterministic latency, or increase throughput with CXL Type 2, we research and develop FPGA accelerator. 

---

## Prerequisites & Installation
Hardware Requirements
FPGA Board: Xilinx Alveo U50

Host Machine: x86_64 CPU, 32GB RAM

Interface: PCIe Gen3 x16

---

## Software Dependencies

OS: Ubuntu 22.04.4 LTS

FPGA Tools: Vitis [2023.2], Vivado [2023.2], XRT (Xilinx Runtime)

Compiler: GCC / G++ (C++14 or higher)

Libraries: Protobuf v3.2, Bazelisk

---

## Usage
1. Generating RTL (HLS Synthesis)
Run the HLS script to generate the hardware kernel.
```
    cd serialize
    make build TARGET=hw Benchmark=bench0
```
2. Running the Accelerator
Execute the host binary with the generated bitstream (.xclbin).
```
    cd serialize
    make run TARGET=hw Benchmark=bench0
```
---

## Test Hyperprotobench
1. We can test all Hyperprotobench(serialization)

```
    make run TARGET=hw Benchmark=bench0 ~ bench5

```
---

---

## Test gnutella, lobster, tinystories

```
    make run TARGET=hw Benchmark=gnutella or loster or tinystories

```
---

---

## Hyperprotobench (SW)
1. Modified version(Bazel)

```
    cd HyperProtoBench/
    make -j6

```
---

## References
1. Google Protocol Buffers Documentation

2. Xilinx Vitis HLS User Guide

Project Paper or Article Link

---

## Authors
Jinsuklee - Main Developer - GitHub Profile

ykc - Principal Investigator

## License
This project is licensed under the MIT License - see the LICENSE file for details.
