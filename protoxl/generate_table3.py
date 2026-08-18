#!/usr/bin/env python3
"""Builds Table 3 from HW run logs and HW_EMU kernel profiles.

Host metrics come from reports/<bench>/hw/run.log, kernel time from
reports/<bench>/hw_emu/profile_kernels.csv. E2E latency is the max of PIR
population, CXL transfer and kernel time; throughput is output size over E2E.

    python3 generate_table3.py [--reports-dir reports] [--output reports/table3/table3_report]
"""

import argparse
import csv
import os
import re
import sys

import glob

# Must match BENCHMARKS in the Makefile.
BENCHMARKS = [
    "bench0", "bench1", "bench2", "bench3", "bench4", "bench5",
    "gnutella", "tinystories", "lobster", "web", "legal", "stackoverflow",
]


def parse_hw_run_log(log_path: str) -> dict:
    """Host-side metrics: PIR population and transfer time, I/O sizes, iterations, status."""
    result = {
        "pir_pop_ms": None,
        "pir_transfer_ms": None,
        "input_mb": None,
        "output_mb": None,
        "num_iter": None,
        "status": "N/A",
    }
    if not os.path.exists(log_path):
        return result

    with open(log_path, "r") as f:
        content = f.read()

    if "[TEST PASSED]" in content:
        result["status"] = "PASS"
    elif "[TEST FAILED]" in content:
        result["status"] = "FAIL"

    # PIR population time
    m = re.search(r"PIR Population Time \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["pir_pop_ms"] = float(m.group(1))

    # PIR transfer time
    m = re.search(r"PIR Transfer Time \(CXL [\d.]+\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["pir_transfer_ms"] = float(m.group(1))
    # fall back to the main-branch format
    if result["pir_transfer_ms"] is None:
        m = re.search(r"PIR Transfer Time \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
        if m:
            result["pir_transfer_ms"] = float(m.group(1))

    # input size
    m = re.search(r"Total Input Size\s*:\s*([\d.]+)\s*MB", content)
    if m:
        result["input_mb"] = float(m.group(1))
    if result["input_mb"] is None:
        m = re.search(r"\[Total\].*Input Size:\s*([\d.]+)\s*MB", content)
        if m:
            result["input_mb"] = float(m.group(1))

    # output size
    m = re.search(r"Total Output Size\s*:\s*([\d.]+)\s*MB", content)
    if m:
        result["output_mb"] = float(m.group(1))
    if result["output_mb"] is None:
        m = re.search(r"\[Total\].*Output Size:\s*([\d.]+)\s*MB", content)
        if m:
            result["output_mb"] = float(m.group(1))

    # iterations
    m = re.search(r"Iterations\s*:\s*(\d+)", content)
    if m:
        result["num_iter"] = int(m.group(1))
    if result["num_iter"] is None:
        m = re.search(r"Number of iteration\s*:\s*(\d+)", content)
        if m:
            result["num_iter"] = int(m.group(1))

    return result


def parse_hw_emu_profile(reports_dir: str, bench: str) -> dict:
    """RTL kernel time from profile_kernels.csv: slowest PE, per-PE times, and run status."""
    result = {
        "max_kernel_us": None,
        "per_pe_us": {},
        "status": "N/A",
    }

    # status
    emu_log = os.path.join(reports_dir, bench, "hw_emu", "run.log")
    if os.path.exists(emu_log):
        with open(emu_log, "r") as f:
            content = f.read()
        if "[TEST PASSED]" in content:
            result["status"] = "PASS"
        elif "[TEST FAILED]" in content:
            result["status"] = "FAIL"

    profile_csv = os.path.join(reports_dir, bench, "hw_emu", "profile_kernels.csv")
    if not os.path.exists(profile_csv):
        return result

    # "Compute Units: Running Time and Stalls" section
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
        if in_cu_section and (line == "" or line.startswith("Functions:")):
            break  # end of section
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

    return result


def generate_report(reports_dir: str, output_base: str, benchmarks: list):
    """Merges the HW run logs and the EMU kernel profiles into Table 3."""
    rows = []

    for bench in benchmarks:
        hw_log = os.path.join(reports_dir, bench, "hw", "run.log")
        hw = parse_hw_run_log(hw_log)

        emu = parse_hw_emu_profile(reports_dir, bench)

        # kernel time comes only from the RTL simulation
        kernel_ms = None
        if emu["max_kernel_us"] is not None:
            num_iter = hw["num_iter"] if hw["num_iter"] else 1
            kernel_ms = (emu["max_kernel_us"] / num_iter) / 1000.0  # us -> ms

        # the pipeline overlaps, so E2E is the slowest stage
        e2e_ms = None
        vals = [v for v in [hw["pir_pop_ms"], hw["pir_transfer_ms"], kernel_ms] if v is not None]
        if vals:
            e2e_ms = max(vals)

        throughput_gbps = None
        if e2e_ms is not None and hw["output_mb"] is not None and e2e_ms > 0:
            output_bytes = hw["output_mb"] * 1024 * 1024
            throughput_gbps = output_bytes / (e2e_ms * 1e-3) / 1e9

        rows.append({
            "benchmark": bench,
            "input_mb": hw["input_mb"],
            "output_mb": hw["output_mb"],
            "pir_pop_ms": hw["pir_pop_ms"],
            "pir_transfer_ms": hw["pir_transfer_ms"],
            "kernel_ms": kernel_ms,
            "e2e_ms": e2e_ms,
            "throughput_gbps": throughput_gbps,
            "hw_status": hw["status"],
            "emu_status": emu["status"],
        })

    def fmt(val, prec=4, suffix=""):
        if val is None:
            return "—"
        return f"{val:.{prec}f}{suffix}"

    # text table
    hdr = (
        f"{'Benchmark':<16} | {'Input':>8} | {'Output':>8} | "
        f"{'PIR Pop':>10} | {'CXL Trans':>10} | {'Kernel':>10} | "
        f"{'E2E Lat':>10} | {'Thru':>10} | {'HW':>4} | {'EMU':>4}"
    )
    units = (
        f"{'':16} | {'(MB)':>8} | {'(MB)':>8} | "
        f"{'(ms)':>10} | {'(ms)':>10} | {'(ms)':>10} | "
        f"{'(ms)':>10} | {'(GB/s)':>10} | {'':>4} | {'':>4}"
    )
    sep = "─" * len(hdr)

    lines = []
    lines.append("")
    lines.append("═" * len(hdr))
    lines.append("  ProtoXL-CXL Performance Report  ")
    lines.append("═" * len(hdr))
    lines.append("")
    lines.append("  Data Sources:")
    lines.append("    HW   :  PIR Population (Avg), CXL Transfer (CXL 4.0), Input/Output Size")
    lines.append("    EMU  :  Serialization Kernel Time (from profile_kernels.csv RTL sim)")
    lines.append("    E2E  =  max(PIR Population, CXL Transfer, Kernel Time)  [overlapped pipeline]")
    lines.append("    Thru =  Output Size / E2E Latency")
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
            f"{r['emu_status']:>4}"
        )
        lines.append(line)

    lines.append(sep)
    lines.append("")

    report_txt = "\n".join(lines)

    # text report
    txt_path = output_base + ".txt"
    os.makedirs(os.path.dirname(txt_path) or ".", exist_ok=True)
    with open(txt_path, "w") as f:
        f.write(report_txt)

    # CSV report
    csv_path = output_base + ".csv"
    with open(csv_path, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow([
            "Benchmark", "Input (MB)", "Output (MB)",
            "PIR Population (ms)", "CXL Transfer (ms)",
            "Kernel Time (ms)", "E2E Latency (ms)",
            "Throughput (GB/s)", "HW Status", "EMU Status",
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
            ])

    print(report_txt)
    print(f"  Reports saved to:")
    print(f"    {txt_path}")
    print(f"    {csv_path}")


def main():
    parser = argparse.ArgumentParser(
        description="ProtoXL-CXL Table 3 Report Generator: merges HW + HW_EMU results",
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
    args = parser.parse_args()

    benchmarks = args.benchmarks if args.benchmarks else BENCHMARKS

    # keep only benchmarks with at least one result
    available = []
    for b in benchmarks:
        hw_exists = os.path.exists(os.path.join(args.reports_dir, b, "hw", "run.log"))
        emu_exists = os.path.exists(os.path.join(args.reports_dir, b, "hw_emu", "run.log"))
        if hw_exists or emu_exists:
            available.append(b)

    if not available:
        print(f"[ERROR] No benchmark results found in '{args.reports_dir}/'.")
        print(f"        Run benchmarks first, then call this script to generate the report.")
        sys.exit(1)

    print(f"[INFO] Found results for {len(available)} benchmark(s): {', '.join(available)}")
    generate_report(args.reports_dir, args.output, available)


if __name__ == "__main__":
    main()
