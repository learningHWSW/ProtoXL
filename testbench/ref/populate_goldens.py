#!/usr/bin/env python3
"""
Populates testbench/sw/<suite>/results/ from the generated wire corpus.

host.cpp verifies each workload against
    ../sw/<suite>/results/<suite>_<workload>_0.bin
but those directories are not in the repository -- they are a by-product of
running the software benchmarks under bazel. Without them the existing
verification cannot run at all; every workload reports "Cannot open golden file".

The corpus generator replays each benchmark.inc through the real protobuf
runtime, which produces exactly those bytes. Workload names carry a _cN suffix
(M1_c0, M1_c1, ...) and all copies of a message replay the same _Set_F1, so they
share one golden file.

    python3 populate_goldens.py --corpus <dir> [--suite bench0 ...] [--dry-run]
"""
import argparse
import re
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
REGISTRY = REPO / "protoxl" / "src" / "benchmark_registry.cpp"

SUITES = ["bench0", "bench1", "bench2", "bench3", "bench4", "bench5",
          "gnutella", "lobster", "tinystories", "stackoverflow", "legal", "web"]


def workload_names(suite):
    """Workload names registered for a suite, in registration order."""
    text = REGISTRY.read_text(errors="replace")
    m = re.search(r"void register_%s\(std::vector<Workload>& workloads\) \{(.*?)\n\}" % suite,
                  text, re.S)
    if not m:
        return []
    return re.findall(r'suite,\s*"([^"]+)"', m.group(1))


def message_of(name):
    """M1_c0 -> M1"""
    return re.sub(r"_c\d+$", "", name)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--corpus", required=True)
    ap.add_argument("--suite", nargs="*", default=SUITES)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    corpus = Path(args.corpus)
    total, missing = 0, []
    print(f"{'suite':<15}{'workloads':>10}{'written':>9}{'missing':>9}")
    print("-" * 45)

    for suite in args.suite:
        names = workload_names(suite)
        if not names:
            print(f"{suite:<15}{'-':>10}{'-':>9}{'-':>9}  (not in registry)")
            continue
        outdir = REPO / "testbench" / "sw" / suite / "results"
        if not args.dry_run:
            outdir.mkdir(parents=True, exist_ok=True)

        wrote, miss = 0, 0
        for n in names:
            src = corpus / suite / f"{message_of(n)}.bin"
            if not src.exists():
                miss += 1
                missing.append(f"{suite}/{n}")
                continue
            dst = outdir / f"{suite}_{n}_0.bin"
            if not args.dry_run:
                shutil.copyfile(src, dst)
            wrote += 1
        total += wrote
        print(f"{suite:<15}{len(names):>10}{wrote:>9}{miss:>9}")

    print("-" * 45)
    print(f"{'total':<15}{'':>10}{total:>9}")
    if missing:
        print(f"\n{len(missing)} workload(s) had no corpus file:")
        for m in missing[:10]:
            print(f"  {m}")
    if args.dry_run:
        print("\n(dry run -- nothing written)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
