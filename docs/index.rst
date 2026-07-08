.. serialization documentation master file, created by
   sphinx-quickstart on Tue Jul  7 16:55:16 2026.
   You can adapt this file completely to your liking, but it should at least
   contain the root `toctree` directive.

ProtoXL: CXL-Based FPGA Framework for Protobuf Serialization
============================================================

ProtoXL is a general-purpose FPGA framework for Protocol Buffers (Protobuf) serialization in a CXL Type-2 environment. It introduces a host-constructed **Pre-serialization Intermediate Representation (PIR)** that linearizes pointer-rich Protobuf objects into a contiguous hardware-friendly stream, avoiding fine-grained coherent pointer chasing across the host-device boundary.

Welcome to the documentation! Use the navigation menu below or on the side to learn about ProtoXL.

.. toctree::
   :maxdepth: 2
   :caption: Overview

   overview/introduction
   overview/installation
   overview/first_build

.. toctree::
   :maxdepth: 2
   :caption: How ProtoXL Works

   how_protoxl_works/programming_model
   how_protoxl_works/compile_and_run_time_phase
   how_protoxl_works/hw_configuration

.. toctree::
   :maxdepth: 2
   :caption: How-To Guides

   how_to_guides/migration_schema
   how_to_guides/sim_and_emulation
   how_to_guides/build_run_board

.. toctree::
   :maxdepth: 2
   :caption: Tutorials

   tutorials/learning_path
   tutorials/pir_generation
   tutorials/fpga_execution
