# PDIR expansion and host-link budget (task 2, revised)

Measured over the full benchmark corpus: 244 messages, **39.2 MB** of golden wire
format, all 12 suites. Raw numbers in `EXPANSION.txt`; regenerate with

```
python3 run_ref_check.py --stats-out stats.txt
python3 analyze_expansion.py stats.txt
```

Slot counts are measured by the reference decoder, not estimated.

## Two corrections since the first version

**1. The topology is HBM in, host RAM out.** Wire input is device-resident — the
serialize kernel writes wire format to HBM, and the host can DMA it there
directly. Only PDIR egress crosses to host RAM. That has two consequences:

- Ingest costs no host-link bandwidth. HBM supplies ~460 GB/s aggregate against a
  PE's 4.8 GB/s appetite, so the inbound side is free and does not bound PE count.
- **Zero-copy strings are not possible.** A `(wire_offset, len)` reference is
  useless to the host when the buffer it points into is device memory. Pulling
  each string back individually over the PCIe BAR would be far slower than
  streaming the bytes across once with everything else. String payload must cross
  to host RAM regardless, so it rides the PDIR stream.

**2. The corpus was missing 24 MB of string data.** `gen_wire_corpus.py` silently
dropped `static const char* x[] = {...}` arrays and the range-`for` loop that
populates them. legal grew 12 KB → 16.9 MB, stackoverflow 92 KB → 6.9 MB, web
31 KB → 1.1 MB. The earlier claim that those suites contained no strings was an
artifact of my parser, not a property of the data.

## Candidate formats

| Format | Overall | note |
| --- | --- | --- |
| **A** 16 B slots, strings copied, 64-bit packed lanes (PIR-identical) | 1.268 | |
| **E** A + width-aware packed lanes | **1.132** | achievable; this is the design |
| ~~D~~ E + strings by reference | 0.217 | **not achievable** — needs a host-visible wire buffer |
| ~~C~~ 8 B compact slots | — | rejected earlier; saving swamped by packed payload |

The achievable win is **1.268 → 1.132, about 11%** — far less than the 3.5×
claimed before the topology was corrected. Nearly all of that earlier figure came
from zero-copy strings, which this architecture cannot use.

### Width-aware packed lanes still earn their place

PIR spends a 64-bit lane on every packed element regardless of declared type, so
a `repeated uint32` pays 8 bytes to carry 4 bytes of value. Packing at natural
width roughly halves the numeric suites:

- gnutella 4.12 → 2.07, tinystories 3.68 → 1.84, lobster 2.67 → 1.56, web 2.03 → 1.97

`legal` does not improve — it is `repeated int64`, already at 8 bytes per element.

**Trade:** this deviates from PIR for packed slots, so the round-trip check needs
a width-aware comparison there rather than a plain `memcmp`. Strings and scalars
keep PIR-identity, so a `pir` debug mode (`DE_STRING_COPY=1`,
`DE_EMIT_DST_OFFSET=0`, 64-bit lanes) is still byte-identical for bring-up.

## Host-link budget

Per PE at 300 MHz, one 16 B wire lane per cycle: 4.8 GB/s ingest **from HBM**.

| Format | egress GB/s/PE | PEs @ 16 GB/s | PEs @ 13 GB/s |
| --- | --- | --- | --- |
| A | 6.1 | 2.63 | 2.14 |
| **E** | **5.4** | **2.95** | **2.39** |

Roughly **2.4 PEs' worth of full-rate decode** is what the host link supports.

That is a ceiling, not a target. A PE only reaches 4.8 GB/s ingest when fields are
dense and `WALK_LOOP` never stalls, and synthesis shows `WALK_LOOP` does not
pipeline. Real per-PE throughput will be well below the ceiling, so provisioning
more than 2.4 PEs is reasonable — they will not all be saturating at once. The
current default of 4 is defensible; task 18 should set it from measurement.

Note the encode side does *not* compete for this budget in the same direction: it
reads PIR from host RAM and writes wire to HBM, so serialize consumes host→device
and deserialize consumes device→host. On a full-duplex link those are separate.

## Varint widths (input to task 7)

67.9% of varints are 1–2 bytes; 91.3% are ≤ 4 bytes. This supports the tag
scanner design: after the continuation mask locates all boundaries in parallel,
the serial *selection* chain advances 1–2 bytes per field in the common case.

## Worst cases

Small, field-dense messages dominate: bench5/M92 at 8.38×, bench1/M15 at 6.59×,
bench2/M252 at 3.69×. These are the shapes that size the link, not the large
string-heavy messages, which sit near 1.0×.
