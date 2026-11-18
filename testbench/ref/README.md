# Reference deserializer (task 1)

A scalar C++ model of the ProtoXL deserialization kernel: it consumes Protobuf
wire format and emits PDIR. It is the golden model every later task is checked
against, and the C-simulation reference for the HLS port.

## Why it exists before any hardware

Deserialization has no independent oracle on the FPGA. Building the model first
means the kernel is developed against a known-correct target rather than against
a second implementation that might be wrong in the same way.

## Build and run

```
make                 # builds ./deserialize_ref
make test            # full check: 12 suites + edge cases + robustness
```

`make test` needs `protoc` and the Python `protobuf` package. It does **not**
need Vitis, bazel, or the C++ protobuf runtime.

Single message:

```
./deserialize_ref --schema b0.schema --root M1 --in M1.bin \
                  --pdir M1.pdir --dump M1.txt --stats
```

## Layout

| File | Role |
| --- | --- |
| `pdir.h` | PDIR slot format and writer |
| `ref_schema.h` | schema table loader (stand-in for the on-chip ROM) |
| `deserialize_ref.h/.cc` | the six decode stages |
| `ref_main.cc` | CLI driver |
| `gen_ref_schema.py` | `.proto` → schema table |
| `gen_wire_corpus.py` | `.proto` + `.inc` → golden wire format |
| `protobuf_oracle.py` | independent field dump from protobuf's own parser |
| `run_ref_check.py` | the whole harness |
| `edge/` | edge-case schema and corpus |

## Stage mapping

Each class is the software twin of one HLS dataflow stage, with the same state,
so the port is mechanical and csim can compare stage by stage.

| Model | Kernel stage | Task |
| --- | --- | --- |
| `LaneAligner` | D1 `lane_aligner` — inverse of `output_packer` | 6 |
| `continuation_mask` / `varint_len_from_mask` | D2 `tag_scanner` | 7 |
| `decode_varint` / `varint_to_app_value` | D3 `field_decoder` — inverse of `encode_field` | 8 |
| `walk_message` | D4 `schema_walker` — depth stack | 9 |
| `PdirVisitor` | D5/D6 `pdir_packer` / `pdir_writer` | 10 |

## How it is verified

Three layers, none of which lets the model grade its own work:

1. **12 benchmark suites, 244 messages.** `gen_wire_corpus.py` replays each
   `.inc`'s `_Set_F1` through the real protobuf runtime, so the wire bytes are
   golden by construction. The model decodes them; `protobuf_oracle.py` parses
   the same bytes independently; the two field dumps must be identical.
2. **51 edge cases.** The benchmarks contain no `sint64` field, no repeated
   submessage, and no unknown field, so those are constructed deliberately —
   along with zigzag extremes, the sign-extended `int32`, strings at the 15/16/17
   slot boundary, odd-length packed tails, and unknown fields of every wire type.
3. **277 mutants.** Every single-byte flip and every truncation of a dense
   message. The model must never accept a stream protobuf rejects structurally.

Current status: **295/295 decodes match, 0 structural divergences.**

Values are compared as raw hex of the application-width word, so float
formatting can never account for a difference.

## PDIR format (decided in task 3)

The format lives in `protoxl/include/deserialize.h`. One 16-byte layout mirroring a
PIR slot, with two modes selected by `--pdir-mode`:

| | `pir` | `fast` (default) |
| --- | --- | --- |
| string payload | copied into slots | `(wire_offset, len)` reference |
| packed elements | one 64-bit lane each | packed at declared width |
| `dst_offset` | not emitted | shipped in the slot |
| measured expansion | 1.522 | **0.435** |

`pir` mode is byte-identical to what the host would have built, so bring-up and
the round-trip check (task 16) can use a plain `memcmp`. `fast` mode takes the
wins task 2 measured — 3.5x less link traffic overall, 112x on a message like
bench0/M1.

Both modes decode identically; only the emitted representation differs, and the
full corpus passes in each.

`dst_offset` rides in the slot at **zero bandwidth cost**: `len` is unused in PIR
for scalar and submessage slots, so the host struct offset fits in bytes 4..7
without widening anything. That mattered because task 2 showed link bandwidth is
the scarce resource and host cycles are not — widening the slot to carry it would
have been the wrong trade.

Submessage ends are emitted explicitly rather than folded into `close_levels`,
because `close_expander` re-expands them in hardware anyway; the explicit form is
the canonical one to compare against.

## Known divergences from protobuf

**UTF-8 is not validated.** protobuf rejects invalid UTF-8 in a `string` field;
this model does not, and neither will the FPGA. All 11 accepted mutants that
protobuf rejects are this case. Structural framing agrees on every input.

**Negative enums would encode differently — in the existing serializer.** Found
while tracing type mappings for the schema table; latent, since every enum
constant in the benchmark suites is positive.

`gen_wrapper.py` has no `TYPE_MAP` entry for enum types, so an enum field falls
through to `("int32_t", 0)` and its PIR header carries `varint_type = 0`
(uint32). But `build_table_generic` gives the same field `FT_INT32`, so the host
writes a 4-byte `int32_t`. For a negative enum those disagree:

- host writes `d0 = 0xFFFFFFFF, d1 = 0`
- `encode_field` sees `varint_type == 0`, skips the sign-extension branch that
  `varint_type == 2` would take, and encodes `0x00000000FFFFFFFF` as a **5-byte**
  varint
- protobuf encodes a negative enum as a **10-byte** sign-extended varint

So a negative enum would serialize to bytes protobuf reads as a large positive
number. The fix is one line in `gen_wrapper.py` — map enum to `varint_type = 2`
so it takes the int32 path. Worth doing before task 20's schema-migration guide
tells anyone to bring their own schema.

This decoder is unaffected: it truncates varints to 32 bits for 32-bit
application types, so it reads both the 5-byte and the 10-byte form correctly.

## Side effect: the missing goldens

`testbench/sw/<suite>/results/` does not exist in the repo — it is produced by
running the software benchmarks under bazel. `gen_wire_corpus.py` produces the
same wire bytes without that toolchain, which is what let this task proceed and
what tasks 16 and 17 can reuse.

## Feeding task 2

`--stats` prints one machine-readable line per message: wire bytes, PDIR bytes,
expansion ratio, field and string counts, nesting depth, and a varint-length
histogram. `run_ref_check.py --stats-out FILE` collects them across the corpus,
which is the input the bandwidth study needs.

## Schema ROM (task 4)

`testbench/hw/template/gen_schema_rom.py` compiles a `.proto` into the two-level
ROM the decode kernel indexes by `(msg_id, field_num)`. Build it per suite with

```
cd testbench/hw/<suite> && make schema-rom
```

Two design points worth keeping:

**The ROM is uploaded by the host, not baked into the bitstream.** ProtoXL's
serialize kernel is schema-agnostic because PIR is self-describing. Compiling the
schema into the decode bitstream would give that property up and make every
schema change a multi-hour rebuild, so the host packs the ROM at init and writes
it to device memory.

**`dst_offset` is emitted as an `OFFSET_OF()` expression, not a literal.** The
compiler computes it from the same `RawData_*` structs `build_table_generic()`
uses, so there is exactly one source of offsets. A Python reimplementation of C++
struct layout would be a second, and the failure mode of drift is the host
scatter writing to the wrong member — silent corruption, not a build error.

`check_schema_rom.sh` cross-checks every suite's ROM against its host field
table: **9,165 field offsets, 0 mismatches** across all 12 suites.

### Current limits

- Field numbers must be < 64 (`DE_ROM_FIELDS`). The corpus peaks at 32.
  `build_schema_rom()` rejects a schema that exceeds it rather than letting the
  kernel treat a known field as unknown and drop data. A schema needing more
  wants an overflow table.
- Nested messages are named by leaf (`RawData_M5`), following
  `gen_prepare_data.py`. Two nested messages sharing a leaf name would be
  ambiguous; the generator detects that and fails rather than emitting a header
  that points at the wrong struct.
- Repeated submessage fields get the offset of the vector member; placing each
  element still needs the host element-pointer path (task 13).

## Found: gen_prepare_data.py is non-deterministic

Unrelated to the deserialize work, but it surfaced while wiring up the Makefiles
and it affects reproducibility of the existing benchmarks.

`gen_prepare_data.py` iterates `set(msgs.keys())` to order struct emission, so it
produces **different output on every run** — and not only in ordering. Across
three runs of bench0 the total `push_back("test_str")` count stays at 24, but
*which* fields receive them changes (`f13` in one run, `f3`/`f4`/`f5` in
another). That changes what the benchmark populates, which changes PIR content,
which changes the serialized output.

So `make` in a benchmark directory silently rewrites the committed
`benchmark_data.h` with different test data, and the committed file cannot be
reproduced from the generator.

Because of that, `schema_rom.h` is deliberately **not** part of the default `all`
target — building the ROM must not drag anyone into regenerating benchmark data.
Use `make schema-rom`.

The fix is small: sort the set iterations in `gen_prepare_data.py`. It is left
alone here because regenerating would rewrite committed data for all 12 suites,
which is the maintainers' call, not a side effect of adding a ROM generator.

`gen_schema_rom.py` itself is deterministic; verified across repeat runs.
