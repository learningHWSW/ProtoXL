Installation
============

This guide describes how to install and configure the system requirements for ProtoXL.

System Requirements
-------------------

Before setting up ProtoXL, verify that your host system meets the following specifications:

Hardware Requirements
~~~~~~~~~~~~~~~~~~~~~

* **FPGA Accelerator Board**: AMD Alveo U55C (specifically tested and tuned for HBM bandwidth).
* **Host System**: x86_64 CPU (multi-core recommended for OpenMP host thread parallelization) with at least 32GB of RAM.

Software Requirements
~~~~~~~~~~~~~~~~~~~~~

* **Operating System**: Ubuntu 22.04 LTS (recommended).
* **Python**: Version 3.13 or later.
* **FPGA Toolchain**: AMD Vitis HLS & Vitis Unified Software Platform 2023.2 (with Xilinx Runtime - XRT).
* **Build System**: Git, Bazelisk (or Bazel) for software-only serialization benchmarks.

Step-by-Step Installation
--------------------------

1. Install Core System Utilities
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Update your package listings and install basic build tools:

.. code-block:: bash

   sudo apt-get update
   sudo apt-get install -y g++ git python3 wget make

2. Install Bazelisk
~~~~~~~~~~~~~~~~~~~

ProtoXL uses Bazel to compile the software-only benchmarks. Bazelisk is a launcher that automatically downloads the correct version of Bazel.

.. code-block:: bash

   # Download Bazelisk binary
   wget https://github.com/bazelbuild/bazelisk/releases/download/v1.27.0/bazelisk-linux-amd64
   chmod +x bazelisk-linux-amd64

   # Install into your local path
   mkdir -p ~/.local/bin
   mv bazelisk-linux-amd64 ~/.local/bin/bazelisk
   export PATH=$PATH:~/.local/bin

3. Clone the ProtoXL Repository
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Clone the repository recursively to fetch any submodules:

.. code-block:: bash

   git clone https://github.com/learningHWSW/ProtoXL.git
   cd ProtoXL

4. Verify FPGA Utilities (For Hardware Flow)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Ensure the Xilinx Vivado/Vitis environment scripts are properly sourced in your active shell:

.. code-block:: bash

   source /opt/Xilinx/Vitis/2023.2/settings64.sh
   source /opt/xilinx/xrt/setup.sh

Make sure your shell can find ``v++`` and ``platforminfo`` commands by running:

.. code-block:: bash

   v++ --version
   platforminfo --list
