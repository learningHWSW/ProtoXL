#!/usr/bin/env python3
"""
Runs the reference deserializer over every benchmark suite and checks each
decode against an independent protobuf parse of the same bytes.

For each suite this
  1. compiles benchmark.proto into the reference schema table,
  2. replays benchmark.inc through protobuf to produce golden wire format,
  3. decodes each message with ./deserialize_ref, and
  4. diffs the reference's field dump against protobuf_oracle.py's.

Step 4 is the point: protobuf produced the bytes and protobuf re-parses them, so
the C++ model never gets a vote on what the right answer is.

    python3 run_ref_check.py [--corpus DIR] [--suite bench0 ...] [--keep]
"""
import argparse
import json
import subprocess
import sys
from pathlib import Path

import protobuf_oracle as oracle

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]            # testbench/ref -> repo root
HW = REPO / "testbench" / "hw"

SUITES = ["bench0", "bench1", "bench2", "bench3", "bench4", "bench5",
          "gnutella", "lobster", "tinystories", "stackoverflow", "legal", "web"]


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw)


def prepare_suite(suite, corpus_root):
    """Generate the schema table and the golden wire corpus for one suite."""
    proto = HW / suite / "benchmark.proto"
    inc = HW / suite / "benchmark.inc"
    if not proto.exists() or not inc.exists():
        return None, f"missing {proto.name} or {inc.name}"

    out = corpus_root / suite
    out.mkdir(parents=True, exist_ok=True)
    schema = out / f"{suite}.schema"

    r = run([sys.executable, str(HERE / "gen_ref_schema.py"),
             "-i", str(proto), "-o", str(schema)])
    if r.returncode != 0:
        return None, f"gen_ref_schema failed: {r.stderr.strip()}"

    r = run([sys.executable, str(HERE / "gen_wire_corpus.py"),
             "-p", str(proto), "-c", str(inc), "-o", str(out)])
    manifest = out / "manifest.json"
    if not manifest.exists():
        return None, f"gen_wire_corpus produced no manifest: {r.stderr.strip()}"

    info = json.loads(manifest.read_text())
    skipped = [l for l in r.stderr.splitlines() if "SKIP" in l]
    return (schema, out, info, skipped), None


def check_suite(suite, schema, outdir, info, binary, stats_rows, pdir_mode="fast"):
    proto = HW / suite / "benchmark.proto"
    pool, fds = oracle.load_pool(proto)
    pkg = info["package"]

    passed, failures = 0, []
    for entry in info["messages"]:
        name = entry["message"]
        wire = outdir / f"{name}.bin"
        dump = outdir / f"{name}.ref.txt"
        pdir = outdir / f"{name}.pdir"

        r = run([str(binary), "--schema", str(schema), "--root", name,
                 "--in", str(wire), "--dump", str(dump), "--pdir", str(pdir),
                 "--pdir-mode", pdir_mode, "--stats"])
        if r.returncode != 0:
            failures.append((name, r.stderr.strip() or "decode failed"))
            continue
        if r.stdout.strip():
            stats_rows.append((suite, name, r.stdout.strip()))

        # Independent parse of the very same bytes.
        from google.protobuf import message_factory
        fqn = f"{pkg}.{name}" if pkg else name
        cls = message_factory.GetMessageClass(pool.FindMessageTypeByName(fqn))
        msg = cls()
        data = wire.read_bytes()
        consumed = msg.MergeFromString(data)
        if consumed != len(data):
            failures.append((name, f"protobuf consumed {consumed}/{len(data)} bytes"))
            continue
        lines = []
        oracle.walk(msg, "", lines)
        lines.sort()

        got = dump.read_text().splitlines()
        if got != lines:
            # Report the first divergence rather than a wall of diff.
            detail = "dump differs"
            for i, (a, b) in enumerate(zip(got, lines)):
                if a != b:
                    detail = f"line {i}: ref={a!r} oracle={b!r}"
                    break
            else:
                detail = f"length differs: ref={len(got)} oracle={len(lines)}"
            failures.append((name, detail))
            continue

        passed += 1
    return passed, failures


def check_edge(corpus_root, binary):
    """Edge cases the benchmark suites do not reach: zigzag extremes, the
    sign-extended int32, slot-boundary strings, odd packed tails, repeated
    submessages, and unknown fields of every wire type."""
    edge_dir = HERE / "edge"
    out = corpus_root / "edge"
    out.mkdir(parents=True, exist_ok=True)

    r = run([sys.executable, str(edge_dir / "gen_edge_corpus.py"), "-o", str(out)])
    cases = out / "cases.txt"
    if not cases.exists():
        return 0, [("<corpus>", r.stderr.strip() or "generation failed")]

    schema = out / "edge.schema"
    r = run([sys.executable, str(HERE / "gen_ref_schema.py"),
             "-i", str(edge_dir / "edge.proto"), "-o", str(schema)])
    if r.returncode != 0:
        return 0, [("<schema>", r.stderr.strip())]

    pool, _ = oracle.load_pool(edge_dir / "edge.proto")
    from google.protobuf import message_factory
    cls = message_factory.GetMessageClass(pool.FindMessageTypeByName("protoxl_edge.Edge"))

    passed, failures = 0, []
    for line in cases.read_text().split("\n"):
        if not line.strip():
            continue
        name = line.split()[0]
        wire = out / f"{name}.bin"
        dump = out / f"{name}.ref.txt"
        r = run([str(binary), "--schema", str(schema), "--root", "Edge",
                 "--in", str(wire), "--dump", str(dump)])
        if r.returncode != 0:
            failures.append((name, r.stderr.strip() or "decode failed"))
            continue
        msg = cls()
        msg.MergeFromString(wire.read_bytes())
        lines = []
        oracle.walk(msg, "", lines)
        lines.sort()
        got = dump.read_text().splitlines()
        if got != lines:
            detail = f"length differs: ref={len(got)} oracle={len(lines)}"
            for i, (a, b) in enumerate(zip(got, lines)):
                if a != b:
                    detail = f"line {i}: ref={a!r} oracle={b!r}"
                    break
            failures.append((name, detail))
            continue
        passed += 1
    return passed, failures


def check_robustness(corpus_root, binary):
    """Single-byte flips and truncations of a dense message.

    The model must never accept a stream protobuf rejects for a *structural*
    reason.  UTF-8 validation is the one allowed difference: protobuf enforces
    it on string fields, and neither this model nor the FPGA will.
    """
    out = corpus_root / "edge"
    schema = out / "edge.schema"
    src = out / "kitchen_sink.bin"
    if not src.exists() or not schema.exists():
        return 0, 0, [("<setup>", "edge corpus not generated")]

    data = src.read_bytes()
    mutants = []
    for i in range(len(data)):
        d = bytearray(data)
        d[i] ^= 0xFF
        mutants.append((f"flip_{i}", bytes(d)))
    for k in range(1, len(data)):
        mutants.append((f"trunc_{k}", data[:k]))

    fuzz_dir = corpus_root / "fuzz"
    fuzz_dir.mkdir(parents=True, exist_ok=True)

    edge_dir = HERE / "edge"
    pool, _ = oracle.load_pool(edge_dir / "edge.proto")
    from google.protobuf import message_factory
    cls = message_factory.GetMessageClass(pool.FindMessageTypeByName("protoxl_edge.Edge"))

    rejected, accepted, bad = 0, 0, []
    for name, blob in mutants:
        path = fuzz_dir / f"{name}.bin"
        path.write_bytes(blob)
        r = run([str(binary), "--schema", str(schema), "--root", "Edge", "--in", str(path)])
        if r.returncode != 0:
            rejected += 1
            continue
        accepted += 1
        msg = cls()
        try:
            msg.MergeFromString(blob)
        except Exception as e:                       # noqa: BLE001
            if "UTF-8" not in str(e):
                bad.append((name, f"protobuf rejected structurally: {str(e)[:70]}"))
    return rejected, accepted, bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--corpus", default="/tmp/protoxl_corpus")
    ap.add_argument("--suite", nargs="*", default=SUITES)
    ap.add_argument("--stats-out", help="write the per-message stats lines here")
    ap.add_argument("--skip-edge", action="store_true")
    ap.add_argument("--skip-fuzz", action="store_true")
    ap.add_argument("--pdir-mode", default="fast", choices=["fast", "pir"])
    args = ap.parse_args()

    binary = HERE / "deserialize_ref"
    if not binary.exists():
        sys.exit(f"{binary} not built -- run make first")

    corpus_root = Path(args.corpus)
    corpus_root.mkdir(parents=True, exist_ok=True)

    total_pass, total_fail, stats_rows = 0, 0, []
    print(f"{'suite':<15}{'msgs':>6}{'pass':>7}{'fail':>6}   notes")
    print("-" * 62)

    for suite in args.suite:
        prep, err = prepare_suite(suite, corpus_root)
        if err:
            print(f"{suite:<15}{'-':>6}{'-':>7}{'-':>6}   {err}")
            total_fail += 1
            continue
        schema, outdir, info, skipped = prep
        n = len(info["messages"])
        passed, failures = check_suite(suite, schema, outdir, info, binary, stats_rows,
                                       args.pdir_mode)
        total_pass += passed
        total_fail += len(failures)
        note = ""
        if skipped:
            note = f"{len(skipped)} message(s) not built from .inc"
        print(f"{suite:<15}{n:>6}{passed:>7}{len(failures):>6}   {note}")
        for name, why in failures[:5]:
            print(f"{'':<15}  FAIL {name}: {why}")

    if not args.skip_edge:
        passed, failures = check_edge(corpus_root, binary)
        total_pass += passed
        total_fail += len(failures)
        print(f"{'edge':<15}{passed + len(failures):>6}{passed:>7}{len(failures):>6}   "
              f"zigzag/sign/slot-boundary/unknown-field")
        for name, why in failures[:5]:
            print(f"{'':<15}  FAIL {name}: {why}")

    print("-" * 62)
    print(f"{'total':<15}{total_pass + total_fail:>6}{total_pass:>7}{total_fail:>6}")

    if not args.skip_fuzz:
        rejected, accepted, bad = check_robustness(corpus_root, binary)
        print(f"\nrobustness: {rejected + accepted} mutants "
              f"({rejected} rejected, {accepted} accepted)")
        if bad:
            total_fail += len(bad)
            print(f"  {len(bad)} structural divergence(s) from protobuf:")
            for name, why in bad[:5]:
                print(f"    {name}: {why}")
        else:
            print("  no structural divergence from protobuf "
                  "(UTF-8 validation excepted by design)")

    if args.stats_out:
        with open(args.stats_out, "w") as f:
            for suite, name, line in stats_rows:
                f.write(f"suite={suite} {line}\n")
        print(f"\nstats -> {args.stats_out} ({len(stats_rows)} rows)")

    return 0 if total_fail == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
