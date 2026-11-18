#!/usr/bin/env python3
"""
Decodes every golden wire file in testbench/sw/<suite>/results/ and writes the
deserialized form to testbench/sw/<suite>/results/deserialize/.

populate_goldens.py fills results/ with the serialized bytes each workload is
verified against.  The decode side needs the other half of that pair: the PDIR
the kernel is supposed to produce for those same bytes.  This runs the reference
deserializer over the whole corpus and parks its output next to the input, so a
co-resident or decode-only run has a golden to compare against without
regenerating the corpus first.

For each <suite>_<workload>_0.bin it emits, in results/deserialize/:

    <suite>_<workload>_0.pdir   PDIR slots -- the deserialized representation
    <suite>_<workload>_0.txt    canonical field dump (human readable)
    <suite>.schema              the schema table the decode used
    manifest.tsv                one row per file: root, wire/pdir size, slots

The root message name comes from the filename: bench0_M1_c0_0.bin -> M1, the
_cN copy suffix being a workload distinction that populate_goldens.py maps back
onto one shared message.

    python3 extract_deserialized.py [--suite bench0 ...] [--pdir-mode fast|pir]
                                    [--no-dump] [--dry-run]
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
SW = REPO / "testbench" / "sw"
HW = REPO / "testbench" / "hw"
BINARY = HERE / "deserialize_ref"
GEN_SCHEMA = HERE / "gen_ref_schema.py"

SUITES = ["bench0", "bench1", "bench2", "bench3", "bench4", "bench5",
          "gnutella", "lobster", "tinystories", "stackoverflow", "legal", "web"]

# mode=fast root=M1 wire=91316 pdir=91984 slots=5749 ...
STAT_RE = re.compile(r"\b(wire|pdir|slots)=(\d+)")


def root_of(stem, suite):
    """bench0_M1_c0_0 -> M1;  web_M1_0 -> M1."""
    name = stem
    if name.startswith(suite + "_"):
        name = name[len(suite) + 1:]
    name = re.sub(r"_\d+$", "", name)     # trailing copy index
    name = re.sub(r"_c\d+$", "", name)    # _cN workload suffix
    return name


def proto_for(suite):
    for p in (SW / suite / "benchmark.proto", HW / suite / "benchmark.proto"):
        if p.exists():
            return p
    return None


def build_schema(suite, out_dir, dry_run):
    proto = proto_for(suite)
    if proto is None:
        return None, "no benchmark.proto"
    schema = out_dir / f"{suite}.schema"
    if dry_run:
        return schema, None
    r = subprocess.run([sys.executable, str(GEN_SCHEMA), "-i", str(proto), "-o", str(schema)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        return None, f"gen_ref_schema failed: {r.stderr.strip()}"
    return schema, None


def do_suite(suite, args):
    results = SW / suite / "results"
    if not results.is_dir():
        return None, "no results/ directory"
    wires = sorted(p for p in results.glob("*.bin") if p.is_file())
    if not wires:
        return None, "results/ holds no .bin files"

    out_dir = results / "deserialize"
    if not args.dry_run:
        out_dir.mkdir(parents=True, exist_ok=True)

    schema, err = build_schema(suite, out_dir, args.dry_run)
    if err:
        return None, err

    rows, failures = [], []
    for wire in wires:
        root = root_of(wire.stem, suite)
        pdir = out_dir / f"{wire.stem}.pdir"
        cmd = [str(BINARY), "--schema", str(schema), "--root", root,
               "--in", str(wire), "--pdir", str(pdir),
               "--pdir-mode", args.pdir_mode, "--stats"]
        if not args.no_dump:
            cmd += ["--dump", str(out_dir / f"{wire.stem}.txt")]
        if args.dry_run:
            rows.append((wire.name, root, "", "", ""))
            continue
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            failures.append((wire.name, r.stderr.strip() or "decode failed"))
            continue
        s = dict(STAT_RE.findall(r.stdout))
        rows.append((wire.name, root, s.get("wire", ""), s.get("pdir", ""), s.get("slots", "")))

    if not args.dry_run:
        manifest = out_dir / "manifest.tsv"
        with manifest.open("w") as f:
            f.write(f"# pdir-mode={args.pdir_mode}\n")
            f.write("file\troot\twire_bytes\tpdir_bytes\tslots\n")
            for row in rows:
                f.write("\t".join(row) + "\n")

    return (len(wires), rows, failures), None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--suite", nargs="*", default=SUITES)
    ap.add_argument("--pdir-mode", choices=["fast", "pir"], default="fast",
                    help="fast = production format (default); pir = byte-identical to host PIR")
    ap.add_argument("--no-dump", action="store_true", help="skip the .txt field dumps")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    if not BINARY.exists():
        sys.exit(f"{BINARY} not built -- run 'make' in {HERE}")

    print(f"{'suite':<15}{'inputs':>8}{'decoded':>9}{'failed':>8}{'wire KiB':>11}{'pdir KiB':>11}")
    print("-" * 62)
    total_ok = total_fail = 0
    all_failures = []
    for suite in args.suite:
        res, err = do_suite(suite, args)
        if err:
            print(f"{suite:<15}{'-':>8}{'-':>9}{'-':>8}  ({err})")
            continue
        n, rows, failures = res
        wire_kib = sum(int(r[2]) for r in rows if r[2]) / 1024
        pdir_kib = sum(int(r[3]) for r in rows if r[3]) / 1024
        print(f"{suite:<15}{n:>8}{len(rows):>9}{len(failures):>8}{wire_kib:>11.1f}{pdir_kib:>11.1f}")
        total_ok += len(rows)
        total_fail += len(failures)
        all_failures += [(suite, *f) for f in failures]

    print("-" * 62)
    print(f"{'total':<15}{'':>8}{total_ok:>9}{total_fail:>8}")
    if all_failures:
        print(f"\n{len(all_failures)} decode failure(s):")
        for suite, name, why in all_failures[:20]:
            print(f"  {suite}/{name}: {why}")
    if args.dry_run:
        print("\n(dry run -- nothing written)")
    return 1 if all_failures else 0


if __name__ == "__main__":
    sys.exit(main())
