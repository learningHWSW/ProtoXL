Learning Path
=============

Welcome to the ProtoXL tutorials! This learning path is designed to guide you through the process of developing, testing, and optimizing Protobuf acceleration layouts.

Recommended Roadmap
-------------------

To get the most out of ProtoXL, we recommend following these steps:

1. **Understand the Architecture**: Read the :doc:`../how_protoxl_works/programming_model` to learn why standard serialization is slow and how PIR addresses pointer-chasing issues.
2. **Build and Run baseline**: Run the quick-start simulation using :doc:`../overview/first_build`.
3. **Lab 1: PIR Generation**: Walk through :doc:`pir_generation` to learn how Python scripts compile `.proto` definitions into specialized layout headers, and practice editing a custom message.
4. **Lab 2: FPGA Execution**: Follow :doc:`fpga_execution` to run the actual hardware simulation, analyze execution traces, and measure performance characteristics.

Learning Objectives
-------------------

By completing these tutorials, you will be able to:
* Migrate any standard ``.proto`` file into ProtoXL-compliant host wrappers.
* Generate layout descriptions for the FPGA kernel.
* Parameterize physical hardware limits (like number of PEs, queue depth, and memory burst length).
* Evaluate end-to-end acceleration speedup compared to standard software serialization.
