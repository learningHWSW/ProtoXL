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

FPGA Tools: Vitis [2022.2], Vivado [2022.2], XRT (Xilinx Runtime)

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
3. Running the Accelerator
Execute the host binary with the generated bitstream (.xclbin).
```
    cd serialize
    make run TARGET=hw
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
