#!/usr/bin/env python3
"""
Builds the Table 3 report from HW run logs (PIR population/transfer time,
input/output size) and HW_EMU profile_kernels.csv (RTL kernel time).

    python3 generate_table3.py [--reports-dir reports] [--output reports/table3/table3_report]

The stages are overlapped, so E2E = max(PIR population, PIR transfer, kernel).

Provenance rules. A row merges numbers from two separate runs, so each rule below
blanks the affected cell rather than guessing, notes why on the row, and makes
the script exit non-zero (override with --allow-invalid):
  * profile_kernels.csv holds the TOTAL over all iterations, so it is divided by
    the iteration count of the HW_EMU run that produced it - never by the HW
    run's count, and never by a default of 1.
  * the Kernel column is only merged into a row when the HW and HW_EMU logs
    agree on the configuration they were built with.
  * if any stage of the E2E max is missing, E2E and the throughput derived from
    it are LOWER BOUNDS, not the latency and throughput.
"""

import argparse
import hashlib
import csv
import glob
import os
import re
import sys
from pathlib import Path

# Must match BENCHMARKS in the Makefile
BENCHMARKS = [
    "bench0", "bench1", "bench2", "bench3", "bench4", "bench5",
    "gnutella", "tinystories", "lobster", "web", "legal", "stackoverflow",
]

KERNEL_FREQ_MHZ = 300  # Default kernel clock frequency


# Parsers

def parse_hw_run_log(log_path: str) -> dict:
    """Reads times (ms), sizes (MB), iteration count and status from a HW run.log."""
    result = {
        "pir_pop_ms": None,
        "pir_transfer_ms": None,
        "input_mb": None,
        "output_mb": None,
        "num_iter": None,
        "status": "N/A",
        "config": None,
    }
    if not os.path.exists(log_path):
        return result

    with open(log_path, "r") as f:
        content = f.read()

    # [OUTPUT DIFFERS] is the reverse-input notice (ABL_READ_REV): records are
    # decoded back-to-front, so the output differs by design and verification is
    # skipped. It is NOT a failure - the timing is the valid metric.
    if "[OUTPUT DIFFERS]" in content:
        result["status"] = "DIFF"
    elif "[TEST PASSED]" in content:
        result["status"] = "PASS"
    elif "[TEST FAILED]" in content:
        result["status"] = "FAIL"

    # Performance Summary block printed by host.cpp
    m = re.search(r"PIR Population Time \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["pir_pop_ms"] = float(m.group(1))

    m = re.search(r"PIR Transfer Time \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["pir_transfer_ms"] = float(m.group(1))

    # Older log format
    if result["pir_transfer_ms"] is None:
        m = re.search(r"Serialization Kernel \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
        if m:
            result["pir_transfer_ms"] = float(m.group(1))

    m = re.search(r"Total Input Size\s*:\s*([\d.]+)\s*MB", content)
    if m:
        result["input_mb"] = float(m.group(1))

    # Fallback: parse from [Total] line
    if result["input_mb"] is None:
        m = re.search(r"\[Total\].*Input Size:\s*([\d.]+)\s*MB", content)
        if m:
            result["input_mb"] = float(m.group(1))

    m = re.search(r"Total Output Size\s*:\s*([\d.]+)\s*MB", content)
    if m:
        result["output_mb"] = float(m.group(1))

    if result["output_mb"] is None:
        m = re.search(r"\[Total\].*Output Size:\s*([\d.]+)\s*MB", content)
        if m:
            result["output_mb"] = float(m.group(1))

    m = re.search(r"Number of iteration\s*:\s*(\d+)", content)
    if m:
        result["num_iter"] = int(m.group(1))

    # The host echoes the -D flags it was COMPILED with, so this is the
    # authoritative record of which configuration produced these numbers.
    m = re.search(r">> Ablation config:\s*(.+)", content)
    if m:
        result["config"] = m.group(1).strip()

    return result


def parse_hw_emu_profile(reports_dir: str, bench: str) -> dict:
    """Reads the RTL kernel time from profile_kernels.csv, per PE and maximum.

    Looks in reports/<bench>/hw_emu/ first, then in the latest .run/*/hw_emu/.
    """
    result = {
        "max_kernel_us": None,
        "per_pe_us": {},
        "status": "N/A",
        "config": None,
        "csv_md5": None,
        "num_iter": None,
    }

    # Check hw_emu run.log for status
    emu_log = os.path.join(reports_dir, bench, "hw_emu", "run.log")
    if os.path.exists(emu_log):
        with open(emu_log, "r") as f:
            content = f.read()
        m = re.search(r">> Ablation config:\s*(.+)", content)
        if m:
            result["config"] = m.group(1).strip()
        # The divisor for the profile MUST come from the run that produced it.
        m = re.search(r"Number of iteration\s*:\s*(\d+)", content)
        if m:
            result["num_iter"] = int(m.group(1))
        if "[OUTPUT DIFFERS]" in content:
            result["status"] = "DIFF"
        elif "[TEST PASSED]" in content:
            result["status"] = "PASS"
        elif "[TEST FAILED]" in content:
            result["status"] = "FAIL"

    # Look for profile_kernels.csv (only from the benchmark's own report directory)
    profile_csv = os.path.join(reports_dir, bench, "hw_emu", "profile_kernels.csv")
    if not os.path.exists(profile_csv):
        return result

    # Parse: first section "Compute Units: Running Time and Stalls"
    # Format: protoxl_N,<Running Time (us)>,<stall%>,<ext_mem%>,<ext_stream%>
    with open(profile_csv, "r") as f:
        lines = f.readlines()

    in_cu_section = False
    max_time = 0.0
    for line in lines:
        line = line.strip()
        if line.startswith("Compute Units: Running Time"):
            in_cu_section = True
            continue
        if in_cu_section and line.startswith("Compute Unit,"):
            continue  # skip header
        if in_cu_section and line == "":
            break  # end of section
        if in_cu_section and line.startswith("Functions:"):
            break
        if in_cu_section:
            parts = line.split(",")
            if len(parts) >= 2 and parts[0].startswith("protoxl_"):
                try:
                    time_us = float(parts[1])
                    result["per_pe_us"][parts[0]] = time_us
                    if time_us > max_time:
                        max_time = time_us
                except ValueError:
                    pass

    if max_time > 0:
        result["max_kernel_us"] = max_time
        # Fingerprint the csv so rows sharing one file can be detected: a failed
        # run used to inherit another benchmark's profile, which produced
        # fabricated per-benchmark numbers that looked entirely plausible.
        try:
            with open(profile_csv, "rb") as fh:
                result["csv_md5"] = hashlib.md5(fh.read()).hexdigest()
        except OSError:
            pass

    return result


# Report generation

def generate_report(reports_dir: str, output_base: str, benchmarks: list):
    """Merges the HW and HW_EMU data into the Table 3 report."""
    rows = []

    for bench in benchmarks:
        hw_log = os.path.join(reports_dir, bench, "hw", "run.log")
        hw_data = parse_hw_run_log(hw_log)
        emu_data = parse_hw_emu_profile(reports_dir, bench)

        # Compute derived metrics
        kernel_ms = None
        e2e_ms = None
        throughput_gbps = None
        notes = []

        # The Kernel column is an HW_EMU measurement spliced into a row of HW
        # measurements, so it is only emitted when it can be scaled and
        # attributed. Both checks below replace a silent fallback that used to
        # fabricate a plausible-looking number.
        if emu_data["max_kernel_us"] is not None:
            if emu_data["num_iter"] is None:
                # Was: num_iter = hw_data["num_iter"] if hw_data["num_iter"] else 1
                # Two defects in one line: it read the count from the HW run (a
                # different run from the one that produced the profile), and on
                # a HW log that failed to parse it fell back to 1, quoting the
                # TOTAL over all iterations as the per-iteration time - an
                # N-fold overstatement that is invisible in the output.
                notes.append("no iteration count in the hw_emu run.log, so the "
                             "profile total cannot be scaled: kernel time dropped")
            elif (hw_data["config"] is not None and emu_data["config"] is not None
                    and hw_data["config"] != emu_data["config"]):
                # The row would mix two configurations in one line of the table.
                notes.append("hw and hw_emu logs disagree on the configuration: "
                             "kernel time dropped")
            else:
                # csv holds the total over all iterations of the run that wrote it
                kernel_ms = (emu_data["max_kernel_us"] / emu_data["num_iter"]) / 1000.0
                if hw_data["config"] is None or emu_data["config"] is None:
                    notes.append("configuration not recorded on both sides, so "
                                 "the kernel/hw pairing is unverified")

        # Overlapped pipeline, so E2E is the slowest stage. With a stage missing
        # the max over the rest is only a LOWER BOUND on E2E, so say so rather
        # than quoting it as the E2E latency (and with it, the throughput).
        stage_names = ("PIR population", "PIR transfer", "kernel")
        stages = (hw_data["pir_pop_ms"], hw_data["pir_transfer_ms"], kernel_ms)
        vals = [v for v in stages if v is not None]
        e2e_complete = all(v is not None for v in stages)
        if vals:
            e2e_ms = max(vals)
            if not e2e_complete:
                missing = [n for n, v in zip(stage_names, stages) if v is None]
                notes.append("E2E/throughput are LOWER BOUNDS: "
                             + ", ".join(missing) + " not measured")

        if e2e_ms is not None and hw_data["output_mb"] is not None and e2e_ms > 0:
            # bytes / seconds / 1e9 = GB/s
            output_bytes = hw_data["output_mb"] * 1024 * 1024
            throughput_gbps = output_bytes / (e2e_ms * 1e-3) / 1e9

        rows.append({
            "benchmark": bench,
            "input_mb": hw_data["input_mb"],
            "output_mb": hw_data["output_mb"],
            "pir_pop_ms": hw_data["pir_pop_ms"],
            "pir_transfer_ms": hw_data["pir_transfer_ms"],
            "kernel_ms": kernel_ms,
            "e2e_ms": e2e_ms,
            "throughput_gbps": throughput_gbps,
            "hw_status": hw_data["status"],
            "emu_status": emu_data["status"],
            "hw_config": hw_data["config"],
            "emu_config": emu_data["config"],
            "csv_md5": emu_data["csv_md5"],
            "max_kernel_us": emu_data["max_kernel_us"],
            "emu_num_iter": emu_data["num_iter"],
            "e2e_complete": e2e_complete,
            "notes": notes,
        })

    # Format helpers
    def fmt(val, prec=4, suffix=""):
        if val is None:
            return "—"
        return f"{val:.{prec}f}{suffix}"

    # Text table
    hdr = (
        f"{'Benchmark':<16} | {'Input':>8} | {'Output':>8} | "
        f"{'PIR Pop':>10} | {'PIR Trans':>10} | {'Kernel':>10} | "
        f"{'E2E Lat':>10} | {'Thru':>10} | {'HW':>4} | {'EMU':>4} | {'':>3}"
    )
    units = (
        f"{'':16} | {'(MB)':>8} | {'(MB)':>8} | "
        f"{'(ms)':>10} | {'(ms)':>10} | {'(ms)':>10} | "
        f"{'(ms)':>10} | {'(GB/s)':>10} | {'':>4} | {'':>4} | {'':>3}"
    )
    sep = "─" * len(hdr)

    lines = []
    lines.append("")
    lines.append("═" * len(hdr))
    lines.append("  ProtoXL Performance Report  ")
    lines.append("═" * len(hdr))
    lines.append("")
    lines.append("  Data Sources:")
    lines.append("    HW   :  PIR Population (Avg), PIR Transfer (Avg), Input/Output Size")
    lines.append("    EMU  :  Serialization Kernel Time (Avg) (from profile_kernels.csv RTL sim)")
    lines.append("    E2E  =  max(PIR Population, PIR Transfer, Kernel Time)  [overlapped pipeline]")
    lines.append("    Thru =  Output Size / E2E Latency")
    lines.append("    (!)  =  see ROW NOTES below; a cell is left blank rather than guessed,")
    lines.append("            and an E2E missing a stage is a lower bound, not a latency")
    lines.append("")

    # Which configuration produced these numbers. Taken from the ">> Ablation
    # config:" banner the host prints, i.e. the flags the binary was compiled
    # with - not from a command line that could disagree with the artifact.
    hw_cfgs = sorted({r["hw_config"] for r in rows if r["hw_config"]})
    emu_cfgs = sorted({r["emu_config"] for r in rows if r["emu_config"]})
    lines.append("  Configuration (from each run.log's host banner):")
    lines.append(f"    HW   :  {hw_cfgs[0] if len(hw_cfgs) == 1 else ('(none recorded)' if not hw_cfgs else 'MIXED')}")
    lines.append(f"    EMU  :  {emu_cfgs[0] if len(emu_cfgs) == 1 else ('(none recorded)' if not emu_cfgs else 'MIXED')}")

    warns = []
    if len(hw_cfgs) > 1:
        warns.append("HW logs disagree on the configuration: " + " | ".join(hw_cfgs))
    if len(emu_cfgs) > 1:
        warns.append("EMU logs disagree on the configuration: " + " | ".join(emu_cfgs))
    # The two columns come from separate runs, so they can be from different
    # configurations without anything else looking wrong.
    if len(hw_cfgs) == 1 and len(emu_cfgs) == 1 and hw_cfgs[0] != emu_cfgs[0]:
        warns.append("HW and EMU columns are from DIFFERENT configurations - "
                     "the Kernel column does not match the rest of the row.")
    for r in rows:
        if r["hw_config"] and r["emu_config"] and r["hw_config"] != r["emu_config"]:
            warns.append(f"{r['benchmark']}: hw={r['hw_config']} vs emu={r['emu_config']}")
    seen = {}
    for r in rows:
        if r["csv_md5"]:
            seen.setdefault(r["csv_md5"], []).append(r["benchmark"])
    for h, bs in seen.items():
        if len(bs) > 1:
            warns.append(f"identical profile_kernels.csv reported for {', '.join(bs)} "
                         f"(md5 {h[:8]}) - those Kernel values cannot all be real")
    # A row that lost a cell to a provenance check is not a complete measurement
    # and must not be read as one, so it is called out and sets the exit status.
    dropped = [r for r in rows if r["max_kernel_us"] is not None and r["kernel_ms"] is None]
    if dropped:
        warns.append("the Kernel column was DROPPED for "
                     + ", ".join(r["benchmark"] for r in dropped)
                     + " - a profile exists but could not be attributed or scaled")
    if warns:
        lines.append("")
        lines.append("  !! WARNINGS")
        for w in warns:
            lines.append(f"     - {w}")
    lines.append("")
    lines.append(hdr)
    lines.append(units)
    lines.append(sep)

    for r in rows:
        line = (
            f"{r['benchmark']:<16} | "
            f"{fmt(r['input_mb'], 2):>8} | "
            f"{fmt(r['output_mb'], 2):>8} | "
            f"{fmt(r['pir_pop_ms']):>10} | "
            f"{fmt(r['pir_transfer_ms']):>10} | "
            f"{fmt(r['kernel_ms']):>10} | "
            f"{fmt(r['e2e_ms']):>10} | "
            f"{fmt(r['throughput_gbps']):>10} | "
            f"{r['hw_status']:>4} | "
            f"{r['emu_status']:>4} | "
            f"{('(!)' if r['notes'] else ''):>3}"
        )
        lines.append(line)

    lines.append(sep)

    noted = [r for r in rows if r["notes"]]
    if noted:
        lines.append("")
        lines.append("  ROW NOTES")
        for r in noted:
            for n in r["notes"]:
                lines.append(f"     (!) {r['benchmark']:<14} {n}")
    lines.append("")

    report_txt = "\n".join(lines)

    # Write text report
    txt_path = output_base + ".txt"
    os.makedirs(os.path.dirname(txt_path) or ".", exist_ok=True)
    with open(txt_path, "w") as f:
        f.write(report_txt)

    # Write CSV report
    csv_path = output_base + ".csv"
    with open(csv_path, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow([
            "Benchmark", "Input (MB)", "Output (MB)",
            "PIR Population (ms)", "PIR Transfer (ms)",
            "Kernel Time (ms)", "E2E Latency (ms)",
            "Throughput (GB/s)", "HW Status", "EMU Status",
            # Provenance of the Kernel column and completeness of the E2E one,
            # so a consumer can tell a measurement from a lower bound.
            "Kernel Total (us)", "EMU Iterations", "E2E Complete", "Notes",
        ])
        for r in rows:
            writer.writerow([
                r["benchmark"],
                r["input_mb"] if r["input_mb"] is not None else "",
                r["output_mb"] if r["output_mb"] is not None else "",
                r["pir_pop_ms"] if r["pir_pop_ms"] is not None else "",
                r["pir_transfer_ms"] if r["pir_transfer_ms"] is not None else "",
                r["kernel_ms"] if r["kernel_ms"] is not None else "",
                r["e2e_ms"] if r["e2e_ms"] is not None else "",
                r["throughput_gbps"] if r["throughput_gbps"] is not None else "",
                r["hw_status"],
                r["emu_status"],
                r["max_kernel_us"] if r["max_kernel_us"] is not None else "",
                r["emu_num_iter"] if r["emu_num_iter"] is not None else "",
                "yes" if r["e2e_complete"] else "no",
                "; ".join(r["notes"]),
            ])

    # Print to stdout
    print(report_txt)
    print(f"  Reports saved to:")
    print(f"    {txt_path}")
    print(f"    {csv_path}")

    # True only if every row is a single coherent measurement.
    return not warns


# Main

def main():
    parser = argparse.ArgumentParser(
        description="ProtoXL Table 3 Report Generator: merges HW + HW_EMU results",
    )
    parser.add_argument(
        "--reports-dir", default="reports",
        help="Base directory containing benchmark report subdirectories (default: reports)",
    )
    parser.add_argument(
        "--output", default="reports/table3/table3_report",
        help="Output file base name without extension (default: reports/table3/table3_report)",
    )
    parser.add_argument(
        "--benchmarks", nargs="*", default=None,
        help="List of benchmark names to include (default: all known benchmarks)",
    )
    parser.add_argument(
        "--allow-invalid", action="store_true",
        help="Exit 0 even when the report carries warnings. Off by default so a "
             "table that mixes configurations or cannot scale a profile fails "
             "the build instead of being published silently.",
    )
    args = parser.parse_args()

    benchmarks = args.benchmarks if args.benchmarks else BENCHMARKS

    # Filter to only benchmarks that have at least one result
    available = []
    for b in benchmarks:
        hw_exists = os.path.exists(os.path.join(args.reports_dir, b, "hw", "run.log"))
        emu_exists = os.path.exists(os.path.join(args.reports_dir, b, "hw_emu", "run.log"))
        if hw_exists or emu_exists:
            available.append(b)

    if not available:
        print(f"[ERROR] No benchmark results found in '{args.reports_dir}/'.")
        print(f"        Run 'make run BENCHMARK=table3' first to generate results.")
        sys.exit(1)

    print(f"[INFO] Found results for {len(available)} benchmark(s): {', '.join(available)}")
    ok = generate_report(args.reports_dir, args.output, available)

    # The reports are written either way, so they can be inspected; only the
    # exit status changes. A silently-published bad table is the failure mode
    # this guards against.
    if not ok and not args.allow_invalid:
        print("[ERROR] The report carries warnings (see above): it is NOT a set of "
              "comparable measurements.")
        print("        Re-run the missing/mismatched configurations, or pass "
              "--allow-invalid to accept it.")
        sys.exit(2)


if __name__ == "__main__":
    main()
