## FPGA Protobuf Accelerator

> A high-performance Protocol Buffers serialization engine running on FPGA.

## Introduction
To offload CPU, achieve deterministic latency, or increase throughput with CXL Type 2, we research and develop FPGA accelerator. 

---

## Prerequisites & Installation
Hardware Requirements
FPGA Board: Xilinx Alveo U250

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
    make build TARGET=hw
```
2. Running the Accelerator
Execute the host binary with the generated bitstream (.xclbin).
```
    cd serialize
    make run TARGET=hw
```
---

## Generate testbench
1. Normally, we already have an sample testbench data (serialize/src/benchmark_data.h), so you just execute 'Running the Accelerator'
2. if you want new testbench, then follow below command(generate benchmark_data.h, benchmark_runner.h, fpga_wrappers.h, benchmark.proto).

```
    cd serialize/src/gen_len
    make
    cp benchmark_* fpga_wrappers.h ..	
```
---

---

## Hyperprotobench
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
