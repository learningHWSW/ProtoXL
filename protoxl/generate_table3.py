#!/usr/bin/env python3
"""
generate_table3.py — ProtoXL Performance Report

Merges HW run results (PIR Population, PIR Transfer, Input/Output Size)
with HW_EMU emulation results (true RTL Kernel Time from profile_kernels.csv)
into a unified Table 3 report.

Usage:
    python3 generate_table3.py [--reports-dir reports] [--output reports/table3/table3_report]

Data Sources:
    HW   mode:  reports/<bench>/hw/run.log
                 -> PIR Population Time (Avg), PIR Transfer Time (Avg),
                    Total Input Size, Total Output Size
    HW_EMU mode: reports/<bench>/hw_emu/run.log      (for verification status)
                 reports/<bench>/hw_emu/profile_kernels.csv
                 -> Max PE Kernel Running Time (us) from Vitis RTL simulation

Output:
    reports/table3/table3_report.txt   — formatted text table
    reports/table3/table3_report.csv   — machine-readable CSV

Note:
    E2E Latency = max(PIR Population, PIR Transfer, Kernel Time)
    because the three stages run in an overlapped (pipelined) fashion.
"""

import argparse
import csv
import glob
import os
import re
import sys
from pathlib import Path

# ── Default benchmark list (matches Makefile BENCHMARKS) ──
BENCHMARKS = [
    "bench0", "bench1", "bench2", "bench3", "bench4", "bench5",
    "gnutella", "tinystories", "lobster", "web", "legal", "stackoverflow",
]

KERNEL_FREQ_MHZ = 300  # Default kernel clock frequency


# ═══════════════════════════════════════════════════════════
#  Parsers
# ═══════════════════════════════════════════════════════════

def parse_hw_run_log(log_path: str) -> dict:
    """
    Parse HW run.log to extract:
      - PIR Population Time (Avg) in ms
      - PIR Transfer Time (Avg)   in ms  (== OCL kernel enqueue→finish)
      - Total Input Size          in MB
      - Total Output Size         in MB
      - Number of iteration
      - TEST PASSED / FAILED
    """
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

    # Patterns from host.cpp Performance Summary (!is_emulation branch)
    m = re.search(r"PIR Population Time \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["pir_pop_ms"] = float(m.group(1))

    m = re.search(r"PIR Transfer Time \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["pir_transfer_ms"] = float(m.group(1))

    # Also try the older format with "Serialization Kernel (Avg)"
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

    return result


def parse_hw_emu_profile(reports_dir: str, bench: str) -> dict:
    """
    Parse HW_EMU results to extract the true RTL kernel execution time.

    Search order for profile_kernels.csv:
      1. reports/<bench>/hw_emu/profile_kernels.csv   (if copied by Makefile)
      2. Latest .run/*/hw_emu/.../profile_kernels.csv (fallback)

    Returns:
      - max_kernel_us: Maximum PE kernel running time in microseconds
      - per_pe_us:     Dict of {pe_name: running_time_us}
      - status:        PASS / FAIL from hw_emu run.log
    """
    result = {
        "max_kernel_us": None,
        "per_pe_us": {},
        "status": "N/A",
    }

    # Check hw_emu run.log for status
    emu_log = os.path.join(reports_dir, bench, "hw_emu", "run.log")
    if os.path.exists(emu_log):
        with open(emu_log, "r") as f:
            content = f.read()
        if "[TEST PASSED]" in content:
            result["status"] = "PASS"
        elif "[TEST FAILED]" in content:
            result["status"] = "FAIL"

    # Look for profile_kernels.csv (only from the benchmark's own report directory)
    profile_csv = os.path.join(reports_dir, bench, "hw_emu", "profile_kernels.csv")
    if not os.path.exists(profile_csv):
        return result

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

    return result


# ═══════════════════════════════════════════════════════════
#  Report Generation
# ═══════════════════════════════════════════════════════════

def generate_report(reports_dir: str, output_base: str, benchmarks: list):
    """
    Generate the combined Table 3 report by merging HW + HW_EMU data.
    """
    rows = []

    for bench in benchmarks:
        hw_log = os.path.join(reports_dir, bench, "hw", "run.log")
        hw_data = parse_hw_run_log(hw_log)
        emu_data = parse_hw_emu_profile(reports_dir, bench)

        # Compute derived metrics
        kernel_ms = None
        e2e_ms = None
        throughput_gbps = None

        if emu_data["max_kernel_us"] is not None:
            # profile_kernels.csv reports total running time across all iterations.
            # Divide by NUM_ITER to get per-iteration average (consistent with host.cpp).
            num_iter = hw_data["num_iter"] if hw_data["num_iter"] else 1
            kernel_ms = (emu_data["max_kernel_us"] / num_iter) / 1000.0  # us -> ms

        # E2E = max(PIR Pop, PIR Transfer, Kernel) — overlapped pipeline
        vals = [v for v in [hw_data["pir_pop_ms"], hw_data["pir_transfer_ms"], kernel_ms] if v is not None]
        if vals:
            e2e_ms = max(vals)

        if e2e_ms is not None and hw_data["output_mb"] is not None and e2e_ms > 0:
            # output_mb * 1024 * 1024 bytes / (e2e_ms * 1e-3 s) / 1e9 = GB/s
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
        })

    # ── Format helpers ──
    def fmt(val, prec=4, suffix=""):
        if val is None:
            return "—"
        return f"{val:.{prec}f}{suffix}"

    # ── Text Table ──
    hdr = (
        f"{'Benchmark':<16} | {'Input':>8} | {'Output':>8} | "
        f"{'PIR Pop':>10} | {'PIR Trans':>10} | {'Kernel':>10} | "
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
    lines.append("  ProtoXL Performance Report  ")
    lines.append("═" * len(hdr))
    lines.append("")
    lines.append("  Data Sources:")
    lines.append("    HW   :  PIR Population (Avg), PIR Transfer (Avg), Input/Output Size")
    lines.append("    EMU  :  Serialization Kernel Time (Avg) (from profile_kernels.csv RTL sim)")
    lines.append("    E2E  =  max(PIR Population, PIR Transfer, Kernel Time)  [overlapped pipeline]")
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

    # ── Write text report ──
    txt_path = output_base + ".txt"
    os.makedirs(os.path.dirname(txt_path) or ".", exist_ok=True)
    with open(txt_path, "w") as f:
        f.write(report_txt)

    # ── Write CSV report ──
    csv_path = output_base + ".csv"
    with open(csv_path, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow([
            "Benchmark", "Input (MB)", "Output (MB)",
            "PIR Population (ms)", "PIR Transfer (ms)",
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

    # ── Print to stdout ──
    print(report_txt)
    print(f"  Reports saved to:")
    print(f"    {txt_path}")
    print(f"    {csv_path}")


# ═══════════════════════════════════════════════════════════
#  Main
# ═══════════════════════════════════════════════════════════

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
    generate_report(args.reports_dir, args.output, available)


if __name__ == "__main__":
    main()
