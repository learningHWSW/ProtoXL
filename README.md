# ProtoXL: A CXL-Based FPGA Framework for Protobuf Serialization

ProtoXL is a general-purpose FPGA framework for Protobuf serialization in a CXL Type-2 environment. It introduces a host-constructed Pre-serialization Intermediate Representation (PIR) that linearizes pointer-rich Protobuf objects into a contiguous hardware-friendly stream, allowing the FPGA to avoid fine-grained coherent pointer chasing across the host-device boundary.

For detailed instructions, see the [User Guide](https://protoxl.readthedocs.io/en/latest/index.html).

---

## Key Features

* **General-Purpose CXL FPGA Acceleration**: ProtoXL is proposed as the first general-purpose Protobuf serialization accelerator for commodity CXL Type-2 FPGA platforms.
* **End-to-End Latency Reduction**: End-to-end latency is reduced by combining ahead-of-time preparation with lightweight runtime field value population and block-level host-FPGA overlap.
* **High-Throughput Streaming Serializer**: A high-throughput streaming FPGA serializer is developed to resolve the forward length dependencies of embedded messages and pack variable-width output while sustaining pipelined execution.
* **Pre-serialization Intermediate Representation (PIR)**: PIR is designed as a cross-device intermediate representation that regularizes pointer-rich and hierarchically nested Protobuf objects into a contiguous hardware-friendly stream.
* **Workload Characterization**: The workload in which coherent FPGA offloading is beneficial is characterized.

---

## Quick Start

### Prerequisites

#### Hardware Requirements
* **FPGA Board**: AMD Alveo U55C
* **Host Machine**: x86_64 CPU, at least 32GB RAM

#### Software Requirements
* **OS**: Ubuntu 22.04 LTS
* **Python**: 3.13 or later
* **Version Control & Build**: Git, Bazel or Bazelisk (latest)
* **FPGA Tools**: Vitis HLS 2023.2

---

### Installation

The steps below install the open-source ProtoXL framework locally from source:

```bash
# 1. Install system dependencies (Ubuntu example)
sudo apt-get update && sudo apt-get install -y g++ git python3 wget

# 2. Install Bazelisk
wget https://github.com/bazelbuild/bazelisk/releases/download/v1.27.0/bazelisk-linux-amd64
chmod +x bazelisk-linux-amd64
mkdir -p ~/.local/bin
mv bazelisk-linux-amd64 ~/.local/bin/bazelisk
export PATH=$PATH:~/.local/bin

# 3. Clone repository and enter the directory
git clone https://github.com/learningHWSW/ProtoXL.git
cd ProtoXL
```

---

### Compilation and Execution

```bash
# Software simulation
make build TARGET=sw_emu BENCHMARK=bench0
make run TARGET=sw_emu BENCHMARK=bench0

# Hardware emulation
make build TARGET=hw_emu BENCHMARK=bench0
make run TARGET=hw_emu BENCHMARK=bench0

# Hardware compilation
make build TARGET=hw BENCHMARK=bench0
make run TARGET=hw BENCHMARK=bench0
```

#### Run All Benchmarks
```bash
make run TARGET=hw BENCHMARK=all
```

---

## References
1. [Google Protocol Buffers Documentation](https://protobuf.dev/).

---

## Authors
* **Jinsuklee** - 1st author
* **ykc** - Principal Investigator

## License
This project is licensed under the MIT License - see the LICENSE file for details.
