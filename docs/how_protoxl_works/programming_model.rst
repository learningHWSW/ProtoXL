The Programming Model
=====================

This page explains the core architectural concepts of ProtoXL, including Protocol Buffers encoding mechanics, the Pre-serialization Intermediate Representation (PIR), and the hardware Processing Element (PE) model.

Protocol Buffers (Protobuf) Overview
------------------------------------

Protocol Buffers (Protobuf) is a language-neutral, platform-neutral, extensible mechanism developed by Google for serializing structured data. Unlike text-based formats like JSON or XML, Protobuf compiles structured schema definitions (``.proto`` files) into a highly compact binary wire format. 

Key-Value Pairs in Wire Format
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Each serialized field is represented as a key-value pair:
* **Key (Tag)**: Encodes the field number and its wire type. It is computed as:
  
  .. code-block:: text

     Key = (field_number << 3) | wire_type

* **Value**: The encoded payload representing the field's data.

The Protobuf specification defines four primary wire types:

.. list-table:: Protobuf Wire Types
   :widths: 15 25 60
   :header-rows: 1

   * - Code
     - Wire Type
     - Field Types
   * - 0
     - VARINT
     - int32, int64, uint32, uint64, sint32, sint64, bool, enum
   * - 1
     - I64
     - fixed64, sfixed64, double
   * - 2
     - LEN
     - string, bytes, repeated, embedded messages
   * - 5
     - I32
     - fixed32, sfixed32, float

Encoding Mechanics
------------------

ProtoXL utilizes standard Protobuf encoding rules on the FPGA. The most critical encoding schemes under the **proto3** specification are **Varint**, **String (Length-delimited)**, and **Repeated Field** encoding.

Varint Encoding (Wire Type 0)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Varints are a method of serializing integers using one or more bytes. Smaller numbers take a smaller number of bytes.
* **Continuation Bit (MSB)**: Each byte in a varint, except the last byte, has the most significant bit (MSB) set to ``1``.
* **Payload (Lower 7 bits)**: The lower 7 bits of each byte are used to store the two's complement representation of the number in groups of 7 bits, ordered **least-significant group first** (little-endian).

For example, encoding the value ``301``:
1. ``301`` in binary is ``100101101`` (9 bits).
2. Split into 7-bit groups: ``0000010`` (most significant) and ``0101101`` (least significant).
3. Set the continuation bit (MSB) to ``1`` for the first byte, and ``0`` for the second:

   * First byte: ``1`` + ``0101101`` = ``10101101`` (``0xAD``)
   * Second byte: ``0`` + ``0000010`` = ``00000010`` (``0x02``)

4. The resulting wire format bytes are ``AD 02``.


String Encoding (Wire Type 2)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Strings are encoded as length-delimited values: ``[Key] [Length (Varint)] [Value Bytes]``.

For example, a string field ``str`` (Field Number 2, Wire Type 2) containing ``"Hi"``:
1. **Key**: ``(2 << 3) | 2 = 18`` (``0x12``).
2. **Length**: ``2`` bytes (``0x02``).
3. **Value**: ASCII bytes for ``"Hi"`` (``0x48 0x69``).
4. The resulting wire format is ``12 02 48 69``.

Repeated Field Encoding in proto3 (Packed vs. Non-Packed)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Under the **proto3** specification, repeated fields are handled differently depending on the data type:

1. **Packed Repeated Fields (Numeric / Varint Types)**:
   * By default, proto3 encodes repeated fields of primitive numeric types (e.g., ``uint64``, ``int32``) as **packed** repeated fields.
   * Instead of repeating the Key for each element, all elements are concatenated into a single **LEN (Wire Type 2)** payload.
   * Format: ``[Key (Wire Type 2)] [Total Payload Length (Varint)] [Value 1 (Varint)] [Value 2 (Varint)] ...``
   * *Example*: A repeated field ``ru64`` (Field Number 1) containing ``[10, 20]``:

     * Key: ``(1 << 3) | 2 = 10`` (``0x0a`` - Wire Type 2).
     * Total Length: ``2`` bytes (``0x02``) because the values ``10`` and ``20`` are varint-encoded as ``0x0a`` (1 byte) and ``0x14`` (1 byte) respectively.
     * Payload: ``0a 14``.
     * Resulting wire format: ``0a 02 0a 14``.

2. **Non-Packed Repeated Fields (String / Message Types)**:
   * Repeated fields of non-primitive types (such as ``string``, ``bytes``, or embedded sub-messages) **cannot be packed**.
   * Each element is serialized as a completely separate Key-Value record with the exact same Key.
   * *Example*: A repeated string field ``names`` (Field Number 2) containing ``["A", "B"]``:

     * First element: Key ``0x12`` (Field 2, Wire Type 2) + Length ``0x01`` + Value ``A`` (``0x41``) ➡️ ``12 01 41``
     * Second element: Key ``0x12`` + Length ``0x01`` + Value ``B`` (``0x42``) ➡️ ``12 01 42``
     * Resulting wire format: ``12 01 41 12 01 42``.

Pre-serialization Intermediate Representation (PIR)
----------------------------------------------------

Standard Protobuf objects are pointer-heavy and stored non-contiguously in memory due to dynamic allocations (especially in nested sub-messages and repeated structures).

ProtoXL introduces **PIR**, a host-constructed, intermediate representation.

* **Linear Buffer**: PIR transforms the hierarchical, pointer-based Protobuf tree into a contiguous linear byte stream of 16-byte aligned entries.

* **Pre-computed Fields**: Field headers and boundary information are pre-allocated in software prior to serialization.

* **Hardware Friendly**: The FPGA can read the PIR buffer in a pure sequential streaming manner using maximum AXI burst lengths, without traversing pointers.

PIR Layout Structure
~~~~~~~~~~~~~~~~~~~~

Each field in the PIR buffer consists of two main parts, aligned in 8-byte (64-bit) words:

1. **Field Header (8 Bytes / Word 0)**:
   
   * **Valid Bit**: 1-bit flag indicating if the field exists.
   
   * **Wire Type**: The target Protobuf wire type (e.g., VARINT, LEN, I64).
   
   * **Field Type**: Internal data type category (e.g., int64, string, double, emsg, repeat).
   
   * **Field Num**: Schema-defined field ID number.
   
   * **Length / Count**:

     * For string/bytes: Length of the payload in bytes (e.g., ``2B``).
     * For embedded messages (``emsg``): Number of immediate child sub-fields.
     * For repeated fields (``repeat``): Number of elements in the array.

2. **Field Value (8 Bytes / Word 1)**:
   
   * For primitive scalar types (e.g., ``int64``, ``double``), the value is written directly as an 8-byte word following the header.
   
   * **String & Repeated Values**: For variable-length data (strings and repeated arrays), the payload values follow the header word in contiguous 8-byte aligned slots.

PIR Mapping Example
~~~~~~~~~~~~~~~~~~~

To illustrate how a hierarchical Protobuf object is serialized into the flat PIR layout, consider the following schema definition and field population code:

**1. Schema Definition (.proto)**

.. code-block:: protobuf

   message L3Msg {
     repeated uint64 ru64 = 1;
   }

   message L2Msg {
     L3Msg lev3 = 1;
   }

   message L1Msg {
     L2Msg lev2a = 1;
     L2Msg lev2b = 2;
   }

   message TopMsg {
     int64 i64 = 1;
     string str = 2;
     double fp64 = 3;
     L1Msg lev1 = 4;
   }

**2. Field Population (C++)**

.. code-block:: cpp

   TopMsg tmsg;
   tmsg.set_i64(301);
   tmsg.set_str("Hi");
   tmsg.set_fp64(42.0);

   L1Msg* lev1_item1 = tmsg.mutable_lev1();

   L3Msg* lev3a = lev1_item1->mutable_lev2a()->mutable_lev3();
   lev3a->add_ru64(10);

   L3Msg* lev3b = lev1_item1->mutable_lev2b()->mutable_lev3();
   lev3b->add_ru64(20);
   lev3b->add_ru64(30);

   string output;
   tmsg.SerializeToString(&output);

**3. Resulting PIR Buffer Layout**

The populated message is flattened and mapped into the PIR buffer as follows:

.. table:: PIR Buffer Layout Example

   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | Field  | PIR Addr | Valid Bit | Wire Type | Field Type | Field Num | Length/Count | Field Value (8B) |
   +========+==========+===========+===========+============+===========+==============+==================+
   | i64    | 0x00     | 1         | VARINT    | int64      | 1         | X            | 301              |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | str    | 0x10     | 1         | LEN       | string     | 2         | 2B           | X                |
   |        +----------+-----------+-----------+------------+-----------+--------------+------------------+
   |        | 0x20     |                              Hi                               |                  |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | fp64   | 0x30     | 1         | I64       | double     | 3         | X            | 42.0             |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | lev1   | 0x40     | 1         | LEN       | emsg       | 4         | 2            | X                |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | lev2a  | 0x50     | 1         | LEN       | emsg       | 1         | 1            | X                |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | lev3   | 0x60     | 1         | LEN       | emsg       | 1         | 1            | X                |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | ru64   | 0x70     | 1         | LEN       | repeat     | 1         | 1            | X                |
   |        +----------+-----------+-----------+------------+-----------+--------------+------------------+
   |        | 0x80     |                              10                               | X                |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | lev2b  | 0x90     | 1         | LEN       | emsg       | 2         | 1            | X                |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | lev3   | 0xA0     | 1         | LEN       | emsg       | 1         | 1            | X                |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+
   | ru64   | 0xB0     | 1         | LEN       | repeat     | 1         | 2            | X                |
   |        +----------+-----------+-----------+------------+-----------+--------------+------------------+
   |        | 0xC0     |                              20                               | 30               |
   +--------+----------+-----------+-----------+------------+-----------+--------------+------------------+


Multi-PE Architecture
---------------------

ProtoXL replicates the core serialization logic into multiple **Processing Elements (PEs)** on the FPGA:

* **PE Parallelism**: Multiple PEs can read separate chunks of the PIR buffer and serialize independent message packets concurrently.

* **HBM (High Bandwidth Memory)**: Each PE is mapped to its own HBM channels or memory ports to avoid bandwidth contention.

* **Configurable Scale**: The number of PEs (e.g., 8, 16) is a parameterized value configured during hardware synthesis, matching the available hardware resources.