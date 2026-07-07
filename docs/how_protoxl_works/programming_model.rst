The Programming Model
=====================

This page explains the core architectural concepts of ProtoXL, including the Pre-serialization Intermediate Representation (PIR), the hardware Processing Element (PE) model, and the overlapped pipeline design.

Pre-serialization Intermediate Representation (PIR)
----------------------------------------------------

Standard Protobuf objects are pointer-heavy and stored non-contiguously in memory due to dynamic allocations (especially in nested sub-messages and repeated structures). If an FPGA tries to serialize this structure directly, it faces a major bottleneck: traversing pointers across the host-FPGA boundary requires frequent host-memory reads, causing massive latency over PCIe or even coherent links.

ProtoXL solves this by introducing **PIR**, a host-constructed, intermediate representation:

* **Linear Buffer**: PIR transforms the hierarchical, pointer-based Protobuf tree into a contiguous linear byte stream.
* **Pre-computed Fields**: Field headers (wire type and field number) and field value boundaries are pre-allocated in software prior to serialization.
* **Hardware Friendly**: The FPGA can read the PIR buffer in a pure sequential streaming manner using maximum AXI burst lengths, without traversing pointers.

PIR Layout
~~~~~~~~~~

PIR consists of a sequence of structured words containing:
1. **PIR Header Word**: Encodes the field type, field number, length of the field, and nesting information.
2. **Value Bytes**: Immediately follows the header word, representing primitive values (integers, strings, sub-messages).

Multi-PE Architecture
---------------------

ProtoXL replicates the core serialization logic into multiple **Processing Elements (PEs)** on the FPGA:

* **PE Parallelism**: Multiple PEs can read separate chunks of the PIR buffer and serialize independent message packets concurrently.
* **HBM (High Bandwidth Memory)**: Each PE is mapped to its own HBM channels or memory ports to avoid bandwidth contention.
* **Configurable Scale**: The number of PEs (e.g., 8, 16) is a parameterized value configured during hardware synthesis, matching the available hardware resources.

Block-Level Overlapped Execution
--------------------------------

To completely hide the host-side PIR population latency, ProtoXL implements a double-buffered, overlapped execution model:

* **Streaming Blocks**: The host divides the total workload into multiple block-level sub-buffers.
* **Synchronization Flags**: At the end of each PIR block, the host writes a synchronization flag (using volatile memory writes or polling offsets).
* **Pipelined Flow**: While the FPGA PE is busy serializing Block $N$, the host CPU threads are concurrently generating the PIR layout for Block $N+1$ in a separate buffer.
* **Zero Overhead**: This overlapping eliminates the serialization start-up delay and ensures both the host CPU and the FPGA are active at the same time.
