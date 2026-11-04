#!/usr/bin/env python3
"""Print a kernel-time / throughput table for a set of benchmark runs.

Used by `make run BENCHMARK=all ...` to summarise every benchmark in one table
instead of leaving the numbers scattered across per-benchmark logs.

Kernel time follows the same convention as generate_table3.py:

  * hw_emu with PROFILE=1 -> the maximum per-CU "Running Time (us)" from
    profile_kernels.csv, divided by the iteration count. This is RTL time and
    is the figure to quote.
  * otherwise             -> "PIR Transfer Time (Avg)" from the host log. On hw
    that is real wall-clock kernel time; on sw_emu it is C-simulation time and
    is NOT a performance number (flagged as such in the Src column).

Throughput is the serialized input volume divided by the kernel time.

Usage:
  summarize_runs.py <target> <bench> [<bench> ...]
  summarize_runs.py <target> --reports-dir reports <bench> ...
"""

import argparse
import csv
import hashlib
import os
import re
import sys


def _md5(path):
    """Fingerprint of a profile csv, used to spot the same file reported for
    several benchmarks (the symptom of a cross-benchmark copy)."""
    try:
        with open(path, "rb") as f:
            return hashlib.md5(f.read()).hexdigest()
    except OSError:
        return None


def parse_run_log(path):
    """Times (ms), sizes (MB), iteration count and verdict from a host run.log."""
    out = {
        "pir_transfer_ms": None,
        "pir_pop_ms": None,
        "input_mb": None,
        "output_mb": None,
        "num_iter": None,
        "status": "NO LOG",
    }
    if not os.path.exists(path):
        return out
    with open(path, "r", errors="replace") as f:
        content = f.read()

    # Verdicts, newest first. [OUTPUT DIFFERS] is the reverse-input notice:
    # verification is skipped there by design, so it is not a failure.
    if "[OUTPUT DIFFERS]" in content:
        out["status"] = "DIFFERS"
    elif "[TEST PASSED]" in content:
        out["status"] = "PASS"
    elif "[TEST FAILED]" in content:
        out["status"] = "FAIL"
    elif "[TEST SKIPPED]" in content:
        out["status"] = "SKIPPED"
    else:
        out["status"] = "NO VERDICT"

    def grab(pattern, cast=float):
        m = re.search(pattern, content)
        return cast(m.group(1)) if m else None

    out["pir_transfer_ms"] = grab(r"PIR Transfer Time \(Avg\)\s*:\s*([\d.]+)\s*ms")
    if out["pir_transfer_ms"] is None:
        out["pir_transfer_ms"] = grab(r"Serialization Kernel \(Avg\)\s*:\s*([\d.]+)\s*ms")
    out["pir_pop_ms"] = grab(r"PIR Population Time \(Avg\)\s*:\s*([\d.]+)\s*ms")
    out["input_mb"] = grab(r"Total Input Size\s*:\s*([\d.]+)\s*MB")
    if out["input_mb"] is None:
        out["input_mb"] = grab(r"\[Total\].*Input Size:\s*([\d.]+)\s*MB")
    out["output_mb"] = grab(r"Total Output Size\s*:\s*([\d.]+)\s*MB")
    if out["output_mb"] is None:
        out["output_mb"] = grab(r"\[Total\].*Output Size:\s*([\d.]+)\s*MB")
    out["num_iter"] = grab(r"Number of iteration\s*:\s*(\d+)", int)
    return out


def parse_profile_csv(path):
    """Maximum per-CU running time (us) from the XRT profile, and the CU count.

    The slowest CU sets the kernel time: all 8 CUs run concurrently, so the
    kernel is not done until the last one is.
    """
    if not os.path.exists(path) or os.path.getsize(path) == 0:
        return None, 0
    in_section = False
    per_cu = {}
    with open(path, "r", errors="replace") as f:
        for line in f:
            s = line.strip()
            if s.startswith("Compute Units: Running Time"):
                in_section = True
                continue
            if in_section and s.startswith("Compute Unit,"):
                continue
            if in_section and (s == "" or s.startswith("Functions:")):
                break
            if in_section:
                parts = s.split(",")
                if len(parts) >= 2 and parts[0].startswith("protoxl_"):
                    try:
                        per_cu[parts[0]] = float(parts[1])
                    except ValueError:
                        pass
    if not per_cu:
        return None, 0
    return max(per_cu.values()), len(per_cu)


def collect(reports_dir, target, bench):
    row = {"bench": bench}
    log = parse_run_log(os.path.join(reports_dir, bench, target, "run.log"))
    row.update(log)

    kernel_ms = None
    src = "-"
    if target == "hw_emu":
        csv_path = os.path.join(reports_dir, bench, target, "profile_kernels.csv")
        # A profile is only trustworthy alongside this benchmark's own run.log:
        # the log supplies the iteration count AND proves a run of THIS
        # benchmark completed here. Without it the csv may be a leftover that an
        # earlier build step copied in from another benchmark's .run directory,
        # which would silently report one benchmark's time under another's name.
        if log["status"] == "NO LOG":
            row["csv_orphan"] = os.path.exists(csv_path)
        else:
            max_us, n_cu = parse_profile_csv(csv_path)
            if max_us is not None:
                n_iter = log["num_iter"] or 1
                kernel_ms = (max_us / n_iter) / 1000.0
                src = "RTL"
                row["max_cu_us"] = max_us
                row["n_cu"] = n_cu
                row["csv_md5"] = _md5(csv_path)
    if kernel_ms is None and log["pir_transfer_ms"] is not None:
        if target == "hw_emu":
            # On hw_emu the host-side figure is RTL-simulation WALL-CLOCK time
            # (minutes to hours), not kernel time. Reporting it in the same
            # column as RTL times would invite a wrong comparison, so leave the
            # kernel time empty and say why.
            row["status"] = "NO PROFILE"
            src = "-"
        else:
            kernel_ms = log["pir_transfer_ms"]
            # On sw_emu this is C-simulation time, not hardware time.
            src = "sim" if target == "sw_emu" else "host"
    row["kernel_ms"] = kernel_ms
    row["src"] = src

    # Throughput against the serialized input volume. input_mb is MiB, as the
    # host divides by 1024*1024.
    row["in_gbps"] = None
    row["out_gbps"] = None
    if kernel_ms and kernel_ms > 0:
        if log["input_mb"]:
            row["in_gbps"] = (log["input_mb"] * 1048576.0) / (kernel_ms * 1e-3) / 1e9
        if log["output_mb"]:
            row["out_gbps"] = (log["output_mb"] * 1048576.0) / (kernel_ms * 1e-3) / 1e9
    return row


def fmt(v, spec):
    return format(v, spec) if v is not None else "-"


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("target", help="sw_emu | hw_emu | hw | rs")
    ap.add_argument("benches", nargs="+", help="benchmark names")
    ap.add_argument("--reports-dir", default="reports")
    ap.add_argument("--csv", metavar="PATH", help="also write the table as CSV")
    ap.add_argument("--config", default="", help="label for the configuration under test")
    args = ap.parse_args()

    rows = [collect(args.reports_dir, args.target, b) for b in args.benches]

    hdr = ("Benchmark", "Kernel (ms)", "Src", "In (MB)", "Out (MB)",
           "In GB/s", "Out GB/s", "Status")
    w = (12, 13, 5, 10, 10, 10, 10, 11)

    title = f"Kernel time and throughput - TARGET={args.target}"
    if args.config:
        title += f"  [{args.config}]"
    bar = "=" * sum(w)
    print()
    print(bar)
    print(title)
    print(bar)
    print("".join(h.ljust(x) for h, x in zip(hdr, w)))
    print("-" * sum(w))

    n_ok = 0
    for r in rows:
        if r["kernel_ms"] is not None:
            n_ok += 1
        cells = (
            r["bench"],
            fmt(r["kernel_ms"], ".4f"),
            r["src"],
            fmt(r["input_mb"], ".2f"),
            fmt(r["output_mb"], ".2f"),
            fmt(r["in_gbps"], ".3f"),
            fmt(r["out_gbps"], ".3f"),
            r["status"],
        )
        print("".join(str(c).ljust(x) for c, x in zip(cells, w)))

    print("-" * sum(w))
    done = [r for r in rows if r["kernel_ms"] is not None]
    if done:
        tot_k = sum(r["kernel_ms"] for r in done)
        tot_in = sum(r["input_mb"] or 0.0 for r in done)
        agg = (tot_in * 1048576.0) / (tot_k * 1e-3) / 1e9 if tot_k > 0 else 0.0
        print(f"{len(done)}/{len(rows)} benchmarks measured | "
              f"total kernel {tot_k:.4f} ms | total input {tot_in:.2f} MB | "
              f"aggregate {agg:.3f} GB/s")
    else:
        print(f"0/{len(rows)} benchmarks measured - no kernel time found")
    print(bar)

    notes = {
        "RTL": "RTL kernel time: max per-CU 'Running Time' from profile_kernels.csv / iterations.",
        "host": "host wall-clock 'PIR Transfer Time (Avg)'.",
        "sim": "C-SIMULATION time, NOT a performance number. Use hw_emu PROFILE=1 or hw.",
    }
    for s in ("RTL", "host", "sim"):
        if any(r["src"] == s for r in rows):
            print(f"  Src={s:4s} {notes[s]}")
    if any(r["status"] == "DIFFERS" for r in rows):
        print("  Status=DIFFERS  reverse input: output differs by design, "
              "verification skipped; timing is the valid metric.")
    if any(r["status"] == "NO PROFILE" for r in rows):
        print("  Status=NO PROFILE  the run finished but profile_kernels.csv is "
              "absent/empty, so no RTL kernel time exists.")
        print("                     hw_emu needs PROFILE=1; and xrt.ini "
              "debug_mode=gui needs $DISPLAY, so set debug_mode=batch")
        print("                     (or XRT_INI_PATH to a batch copy) for "
              "unattended runs.")
    seen = {}
    for r in rows:
        h = r.get("csv_md5")
        if h:
            seen.setdefault(h, []).append(r["bench"])
    dupes = {h: bs for h, bs in seen.items() if len(bs) > 1}
    if dupes:
        print("  !! IDENTICAL PROFILES: the same profile_kernels.csv is reported for")
        for h, bs in dupes.items():
            print(f"       {', '.join(bs)}  (md5 {h[:8]})")
        print("     Those rows cannot all be real. A failed run can inherit another")
        print("     benchmark's csv; delete reports/<bench>/hw_emu/profile_kernels.csv")
        print("     and re-run the affected benchmarks.")
    orphans = [r["bench"] for r in rows if r.get("csv_orphan")]
    if orphans:
        print("  !! ORPHAN PROFILES (csv present, no run.log -> ignored): "
              + ", ".join(orphans))
    if any(r["status"] in ("NO LOG", "NO VERDICT") for r in rows):
        print("  Rows read whatever is in reports/<bench>/<target>/ right now. "
              "Those files are overwritten by")
        print("  every run, so a stale row can belong to an earlier "
              "configuration. Clear them before a sweep.")
    print()

    if args.csv:
        os.makedirs(os.path.dirname(os.path.abspath(args.csv)) or ".", exist_ok=True)
        with open(args.csv, "w", newline="") as f:
            wr = csv.writer(f)
            wr.writerow(["benchmark", "kernel_ms", "source", "input_mb", "output_mb",
                         "in_gbps", "out_gbps", "status", "max_cu_us", "num_iter"])
            for r in rows:
                wr.writerow([r["bench"], r.get("kernel_ms"), r["src"], r.get("input_mb"),
                             r.get("output_mb"), r.get("in_gbps"), r.get("out_gbps"),
                             r["status"], r.get("max_cu_us"), r.get("num_iter")])
        print(f"CSV: {args.csv}\n")

    return 0 if n_ok else 1


if __name__ == "__main__":
    sys.exit(main())
