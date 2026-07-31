.. serialization documentation master file, created by
   sphinx-quickstart on Tue Jul  7 16:55:16 2026.
   You can adapt this file completely to your liking, but it should at least
   contain the root `toctree` directive.

ProtoXL: CXL-Based FPGA Framework for Protobuf Serialization
============================================================

.. warning::
   🚧 **Documentation Under Construction** 🚧

   현재 문서 개편 작업이 진행 중입니다. 빠른 시일 내에 완료될 예정입니다.

----

..
   ProtoXL is a general-purpose FPGA framework for Protocol Buffers (Protobuf) serialization in a CXL Type-2 environment. It introduces a host-constructed **Pre-serialization Intermediate Representation (PIR)** that linearizes pointer-rich Protobuf objects into a contiguous hardware-friendly stream, avoiding fine-grained coherent pointer chasing across the host-device boundary.

   .. note::
      **New to ProtoXL?** Start with the :doc:`overview/introduction` to understand the core concepts, then follow the :ref:`quick-start-guide` below to run your first benchmark.

   ----

   .. _quick-start-guide:

   Quick Start Guide (5 Minutes)
   ------------------------------

   Follow these four steps to get ProtoXL running:

   .. list-table::
      :widths: 10 30 60
      :header-rows: 1

      * - Step
        - What to do
        - Where to go
      * - **1**
        - Understand the problem & solution
        - :doc:`overview/introduction`
      * - **2**
        - Install prerequisites
        - :doc:`overview/installation`
      * - **3**
        - Run your first build
        - :doc:`overview/first_build`
      * - **4**
        - Follow the hands-on tutorials
        - :doc:`tutorials/learning_path`

   ----

   How This Documentation Is Organized
   -------------------------------------

   This documentation is divided into four sections:

   * **Overview** – Start here if you are new to ProtoXL. Explains what it is, how to install it, and how to run a quick build.

   * **How ProtoXL Works** – Explains the underlying technical concepts: the Protobuf wire format, PIR layout, compile phases, and hardware configuration. Read this when you want to understand *why* things work the way they do.

   * **How-To Guides** – Practical, step-by-step recipes for specific tasks such as migrating a new Protobuf schema, running emulation, and executing on real FPGA hardware.

   * **Tutorials** – Guided learning labs. Start with :doc:`tutorials/learning_path` to follow a complete beginner-to-advanced walkthrough.

   ----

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
