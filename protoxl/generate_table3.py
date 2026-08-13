#!/usr/bin/env python3
"""
generate_table3.py — ProtoXL-CXL Performance Report

Merges HW run results with HW_EMU emulation results into a unified Table 3.

Data Sources (per benchmark):
    HW   :  reports/<bench>/hw/run.log
             -> PIR Population Time (Avg)     [ms]
             -> PIR Transfer Time (CXL 4.0)   [ms]
             -> Total Input Size              [MB]
             -> Total Output Size             [MB]

    EMU  :  reports/<bench>/hw_emu/profile_kernels.csv
             -> Serialization Kernel Time     [ms]  (max PE from RTL sim)

Derived:
    E2E Latency  = max(PIR Population, CXL Transfer, Kernel Time)
    Throughput   = Output Size / E2E Latency

Usage:
    python3 generate_table3.py [--reports-dir reports] [--output reports/table3/table3_report]
"""

import argparse
import csv
import os
import re
import sys

import glob

# ── Default benchmark list (matches Makefile BENCHMARKS) ──
BENCHMARKS = [
    "bench0", "bench1", "bench2", "bench3", "bench4", "bench5",
    "gnutella", "tinystories", "lobster", "web", "legal", "stackoverflow",
]


# ═══════════════════════════════════════════════════════════
#  Parsers
# ═══════════════════════════════════════════════════════════

def parse_hw_run_log(log_path: str) -> dict:
    """
    Parse HW run.log for host-side metrics.

    Extracts:
      - PIR Population Time (Avg)       in ms
      - PIR Transfer Time (CXL 4.0)    in ms
      - Total Input Size                in MB
      - Total Output Size               in MB
      - Iterations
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

    # ── PIR Population Time (Avg) ──
    m = re.search(r"PIR Population Time \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["pir_pop_ms"] = float(m.group(1))

    # ── PIR Transfer Time (CXL X.X) ──
    m = re.search(r"PIR Transfer Time \(CXL [\d.]+\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["pir_transfer_ms"] = float(m.group(1))
    # Fallback: main branch format
    if result["pir_transfer_ms"] is None:
        m = re.search(r"PIR Transfer Time \(Avg\)\s*:\s*([\d.]+)\s*ms", content)
        if m:
            result["pir_transfer_ms"] = float(m.group(1))

    # ── Total Input Size ──
    m = re.search(r"Total Input Size\s*:\s*([\d.]+)\s*MB", content)
    if m:
        result["input_mb"] = float(m.group(1))
    if result["input_mb"] is None:
        m = re.search(r"\[Total\].*Input Size:\s*([\d.]+)\s*MB", content)
        if m:
            result["input_mb"] = float(m.group(1))

    # ── Total Output Size ──
    m = re.search(r"Total Output Size\s*:\s*([\d.]+)\s*MB", content)
    if m:
        result["output_mb"] = float(m.group(1))
    if result["output_mb"] is None:
        m = re.search(r"\[Total\].*Output Size:\s*([\d.]+)\s*MB", content)
        if m:
            result["output_mb"] = float(m.group(1))

    # ── Iterations ──
    m = re.search(r"Iterations\s*:\s*(\d+)", content)
    if m:
        result["num_iter"] = int(m.group(1))
    if result["num_iter"] is None:
        m = re.search(r"Number of iteration\s*:\s*(\d+)", content)
        if m:
            result["num_iter"] = int(m.group(1))

    return result


def parse_hw_emu_profile(reports_dir: str, bench: str) -> dict:
    """
    Parse HW_EMU profile_kernels.csv to extract the true RTL kernel time.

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

    # Look for profile_kernels.csv in the benchmark's own hw_emu report directory
    profile_csv = os.path.join(reports_dir, bench, "hw_emu", "profile_kernels.csv")
    if not os.path.exists(profile_csv):
        return result

    # Parse: "Compute Units: Running Time and Stalls" section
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


# ═══════════════════════════════════════════════════════════
#  Report Generation
# ═══════════════════════════════════════════════════════════

def generate_report(reports_dir: str, output_base: str, benchmarks: list):
    """
    Generate Table 3 by merging:
      - HW run.log     → PIR Pop, CXL Transfer, Input/Output
      - EMU profile.csv → Kernel Time (RTL)
    """
    rows = []

    for bench in benchmarks:
        # ── Source 1: HW run.log ──
        hw_log = os.path.join(reports_dir, bench, "hw", "run.log")
        hw = parse_hw_run_log(hw_log)

        # ── Source 2: HW_EMU profile_kernels.csv ──
        emu = parse_hw_emu_profile(reports_dir, bench)

        # Kernel time: exclusively from EMU RTL simulation
        kernel_ms = None
        if emu["max_kernel_us"] is not None:
            num_iter = hw["num_iter"] if hw["num_iter"] else 1
            kernel_ms = (emu["max_kernel_us"] / num_iter) / 1000.0  # us → ms

        # E2E = max(PIR Pop, CXL Transfer, Kernel)  [overlapped pipeline]
        e2e_ms = None
        vals = [v for v in [hw["pir_pop_ms"], hw["pir_transfer_ms"], kernel_ms] if v is not None]
        if vals:
            e2e_ms = max(vals)

        # Throughput = Output / E2E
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

    # ── Format helpers ──
    def fmt(val, prec=4, suffix=""):
        if val is None:
            return "—"
        return f"{val:.{prec}f}{suffix}"

    # ── Text Table ──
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

    # Filter to only benchmarks that have at least one result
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
