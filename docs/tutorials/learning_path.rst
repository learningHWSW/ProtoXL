Learning Path
=============

Welcome to the ProtoXL tutorials! This guided learning path takes you from zero to running a real FPGA benchmark step by step.

.. note::
   **Estimated time**: 1–2 hours for the full path (excluding FPGA hardware compilation, which can take 2–4 hours).

----

Recommended Roadmap
-------------------

Follow these steps in order. Each step builds on the previous one.

.. code-block:: text

   ┌─────────────────────────────────────────────────────────┐
   │ STAGE 1: Understand the Concepts                        │
   │                                                         │
   │   Read: Introduction      →  Read: Programming Model    │
   │   (What is ProtoXL?)          (How PIR works)           │
   └──────────────────────────────┬──────────────────────────┘
                                  │
   ┌──────────────────────────────▼──────────────────────────┐
   │ STAGE 2: Install & Build                                │
   │                                                         │
   │   Install Prerequisites   →  Run First Build (sw_emu)   │
   └──────────────────────────────┬──────────────────────────┘
                                  │
   ┌──────────────────────────────▼──────────────────────────┐
   │ STAGE 3: Hands-On Labs                                  │
   │                                                         │
   │   Lab 1: PIR Generation   →  Lab 2: FPGA Execution      │
   │   (Write .proto & .inc)       (Analyze results)         │
   └──────────────────────────────┬──────────────────────────┘
                                  │
   ┌──────────────────────────────▼──────────────────────────┐
   │ STAGE 4: Customize & Extend                             │
   │                                                         │
   │   Migrate your own schema → Run on real FPGA hardware   │
   └─────────────────────────────────────────────────────────┘

----

Stage 1: Understand the Concepts
---------------------------------

Before writing any code, make sure you understand the core ideas.

**1. Read the Introduction**

→ :doc:`../overview/introduction`

This explains what ProtoXL is, the problems it solves, and the key terms (PIR, PE, AOT, etc.) used throughout.

**2. Read the Programming Model**

→ :doc:`../how_protoxl_works/programming_model`

This explains how Protobuf binary encoding works, why naive FPGA offloading fails, and how the PIR representation solves the problem.

----

Stage 2: Install & Run
-----------------------

**3. Install Prerequisites**

→ :doc:`../overview/installation`

Install the required software tools: ``g++``, Bazelisk, AMD Vitis 2023.2, and XRT.

**4. Run a Quick First Build**

→ :doc:`../overview/first_build`

Build and run the ``bench0`` benchmark in software emulation mode to verify your installation. You should see ``[TEST PASSED]`` in the output.

----

Stage 3: Hands-On Labs
-----------------------

**Lab 1: PIR Generation** → :doc:`pir_generation`

In this lab you will:

* Inspect a ``.proto`` schema definition.
* Run the Python AOT compiler scripts (``gen_prepare_data.py``, ``gen_wrapper.py``, etc.) to generate C++ layout headers.
* Understand what each generated header file contains and why.
* Write a simple ``benchmark.inc`` data-population function following the :doc:`../how_to_guides/migration_schema` rules.

**Lab 2: FPGA Execution** → :doc:`fpga_execution`

In this lab you will:

* Build the ProtoXL accelerator for software emulation (``sw_emu``).
* Run the benchmark and inspect the performance summary.
* Understand what each metric (PIR population time, FPGA kernel time, throughput) means.

----

Stage 4: Customize & Extend
-----------------------------

Once you are comfortable with the basics, try these next steps:

* **Migrate your own schema**: Follow :doc:`../how_to_guides/migration_schema` to write ``.proto`` and ``.inc`` files for your own data structures.
* **Run in hardware emulation**: Follow :doc:`../how_to_guides/sim_and_emulation` to run RTL-level simulation with ``hw_emu``.
* **Run on real FPGA hardware**: Follow :doc:`../how_to_guides/build_run_board` to flash and run on a physical Alveo U55C board.

----

Learning Objectives
-------------------

By completing these tutorials, you will be able to:

* Understand the difference between standard Protobuf serialization and PIR-based FPGA offloading.
* Migrate any standard ``.proto`` file into ProtoXL-compliant host wrappers.
* Generate layout descriptions for the FPGA kernel.
* Parameterize physical hardware limits (like number of PEs, queue depth, and memory burst length).
* Evaluate end-to-end acceleration speedup compared to standard software serialization.
