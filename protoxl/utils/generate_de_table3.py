#!/usr/bin/env python3
"""
Builds the deserialize Table 3 report from HW run logs (wire input, host
scatter, concurrency) and HW_EMU profile_kernels.csv (RTL kernel time).

    python3 utils/generate_de_table3.py [--reports-dir reports] [--output reports/table3/de_table3_report]

Deliberately the same shape as generate_table3.py: same parser split, same
argparse surface, same text-plus-CSV output. Three things differ, all forced by
the direction of the data flow.

  * There is no PIR population stage. Decode reads wire bytes that are already
    device-resident in HBM, so the host does no marshalling before the kernel.
    The stage that has no encode counterpart is on the far side instead: the
    host scatters PDIR slots back into objects after the kernel.

  * Compute units are protoxl_de_N rather than protoxl_N.

  * Throughput is wire bytes consumed over E2E, the mirror of the encode side
    measuring wire bytes produced.

Kernel time comes from hw_emu's profile_kernels.csv, which reports modelled
compute-unit running time. Do not substitute the OpenCL event timestamps that
host_de.cpp prints under hw_emu -- those are the simulator's wall clock and run
about 212,000x the real figure. On TARGET=hw the same host prints genuine device
time, and that is what --kernel-from-hw uses.
"""

import argparse
import csv
import os
import re
import sys

# Must match BENCHMARKS in the Makefile
BENCHMARKS = [
    "bench0", "bench1", "bench2", "bench3", "bench4", "bench5",
    "gnutella", "tinystories", "lobster", "web", "legal", "stackoverflow",
]

KERNEL_FREQ_MHZ = 200  # co-resident and de8 both link at 200 MHz


# Parsers

def parse_hw_run_log(log_path: str) -> dict:
    """Reads sizes (MB), times (ms), concurrency and status from a decode run.log."""
    result = {
        "wire_mb": None,
        "kernel_wall_ms": None,
        "kernel_device_ms": None,
        "scatter_ms": None,
        "total_ms": None,
        "concurrency": None,
        "launches": None,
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

    # Performance block printed by host_de.cpp
    m = re.search(r"Wire input\s*:\s*([\d.]+)\s*MB", content)
    if m:
        result["wire_mb"] = float(m.group(1))

    m = re.search(r"Wall time in kernels\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["kernel_wall_ms"] = float(m.group(1))

    # Older log format, before launches were batched across PEs
    if result["kernel_wall_ms"] is None:
        m = re.search(r"Kernel time \(sum\)\s*:\s*([\d.]+)\s*ms", content)
        if m:
            result["kernel_wall_ms"] = float(m.group(1))

    m = re.search(r"Device kernel time \(sum\)\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["kernel_device_ms"] = float(m.group(1))

    m = re.search(r"Host scatter\s*:\s*([\d.]+)\s*ms", content)
    if m:
        result["scatter_ms"] = float(m.group(1))

    m = re.search(r"^Total\s*:\s*([\d.]+)\s*ms", content, re.M)
    if m:
        result["total_ms"] = float(m.group(1))

    m = re.search(r"Concurrency achieved\s*:\s*([\d.]+)\s*of", content)
    if m:
        result["concurrency"] = float(m.group(1))

    m = re.search(r"Launches\s*:\s*(\d+)", content)
    if m:
        result["launches"] = int(m.group(1))

    m = re.search(r"Kernel iterations\s*:\s*(\d+)", content)
    if m:
        result["num_iter"] = int(m.group(1))

    return result


def parse_hw_emu_profile(reports_dir: str, bench: str) -> dict:
    """Reads the RTL kernel time from profile_kernels.csv, per PE and maximum.

    Looks under reports/<bench>/de.hw_emu/ first, then the older hw_emu/ layout.
    """
    result = {
        "max_kernel_us": None,
        "per_pe_us": {},
        "status": "N/A",
    }

    emu_dirs = [
        os.path.join(reports_dir, bench, "de.hw_emu"),
        os.path.join(reports_dir, bench, "hw_emu"),
    ]
    emu_dir = next((d for d in emu_dirs if os.path.isdir(d)), None)
    if emu_dir is None:
        return result

    emu_log = os.path.join(emu_dir, "run.log")
    if os.path.exists(emu_log):
        with open(emu_log, "r") as f:
            content = f.read()
        if "[TEST PASSED]" in content:
            result["status"] = "PASS"
        elif "[TEST FAILED]" in content:
            result["status"] = "FAIL"

    profile_csv = os.path.join(emu_dir, "profile_kernels.csv")
    if not os.path.exists(profile_csv):
        return result

    # Parse the "Compute Units: Running Time and Stalls" section: protoxl_de_N,<running us>,<stall%>,<ext_mem%>,<ext_stream%>.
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
            if len(parts) >= 2 and parts[0].startswith("protoxl_de_"):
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


# Report generation

def generate_report(reports_dir: str, output_base: str, benchmarks: list,
                    kernel_from_hw: bool = False):
    """Merges the HW and HW_EMU data into the deserialize Table 3 report."""
    rows = []

    for bench in benchmarks:
        hw_log = None
        for cand in (os.path.join(reports_dir, bench, "de.hw", "run.log"),
                     os.path.join(reports_dir, bench, "hw", "run.log")):
            if os.path.exists(cand):
                hw_log = cand
                break
        hw_data = parse_hw_run_log(hw_log or "")
        emu_data = parse_hw_emu_profile(reports_dir, bench)

        # Sizes, scatter and concurrency may come from an emulation log; kernel time only from profile_kernels.csv, never the emulated host's timers.
        if hw_data["wire_mb"] is None:
            for d in ("de.hw_emu", "hw_emu", "de.sw_emu"):
                cand = os.path.join(reports_dir, bench, d, "run.log")
                if not os.path.exists(cand):
                    continue
                emu_host = parse_hw_run_log(cand)
                for k in ("wire_mb", "scatter_ms", "concurrency", "launches", "num_iter"):
                    if hw_data[k] is None:
                        hw_data[k] = emu_host[k]
                break

        # Compute derived metrics
        kernel_ms = None
        e2e_ms = None
        throughput_gbps = None

        if kernel_from_hw and hw_data["kernel_wall_ms"] is not None:
            # Measured on the board: wall time across the batched launches.
            kernel_ms = hw_data["kernel_wall_ms"]
        elif emu_data["max_kernel_us"] is not None:
            # csv holds the total over all iterations; the host reports per run
            num_iter = hw_data["num_iter"] if hw_data["num_iter"] else 1
            kernel_ms = (emu_data["max_kernel_us"] / num_iter) / 1000.0  # us -> ms

        # Decode overlaps the kernel with earlier messages' scatter, so E2E is the slower of the two, not their sum.
        vals = [v for v in [kernel_ms, hw_data["scatter_ms"]] if v is not None]
        if vals:
            e2e_ms = max(vals)

        if e2e_ms is not None and hw_data["wire_mb"] is not None and e2e_ms > 0:
            # bytes / seconds / 1e9 = GB/s
            wire_bytes = hw_data["wire_mb"] * 1024 * 1024
            throughput_gbps = wire_bytes / (e2e_ms * 1e-3) / 1e9

        rows.append({
            "benchmark": bench,
            "wire_mb": hw_data["wire_mb"],
            "kernel_ms": kernel_ms,
            "scatter_ms": hw_data["scatter_ms"],
            "e2e_ms": e2e_ms,
            "throughput_gbps": throughput_gbps,
            "concurrency": hw_data["concurrency"],
            "hw_status": hw_data["status"],
            "emu_status": emu_data["status"],
        })

    # Format helpers
    def fmt(val, prec=4, suffix=""):
        if val is None:
            return "—"
        return f"{val:.{prec}f}{suffix}"

    # Text table
    hdr = (
        f"{'Benchmark':<16} | {'Wire':>8} | "
        f"{'Kernel':>10} | {'Scatter':>10} | "
        f"{'E2E Lat':>10} | {'Thru':>10} | {'Conc':>6} | {'HW':>4} | {'EMU':>4}"
    )
    units = (
        f"{'':16} | {'(MB)':>8} | "
        f"{'(ms)':>10} | {'(ms)':>10} | "
        f"{'(ms)':>10} | {'(GB/s)':>10} | {'(PEs)':>6} | {'':>4} | {'':>4}"
    )
    sep = "─" * len(hdr)

    src = "HW (device event time)" if kernel_from_hw else "EMU (profile_kernels.csv RTL sim)"

    lines = []
    lines.append("")
    lines.append("═" * len(hdr))
    lines.append("  ProtoXL Deserialization Performance Report  ")
    lines.append("═" * len(hdr))
    lines.append("")
    lines.append("  Data Sources:")
    lines.append("    HW   :  Wire Input, Host Scatter, Concurrency")
    lines.append(f"    Kernel: {src}")
    lines.append("    E2E  =  max(Kernel Time, Host Scatter)  [overlapped pipeline]")
    lines.append("    Thru =  Wire Input / E2E Latency")
    lines.append("")
    lines.append("    Decode has no PIR population stage: wire bytes are already")
    lines.append("    device-resident in HBM. The host-side stage is the scatter of")
    lines.append("    PDIR slots back into objects, after the kernel.")
    lines.append("")
    lines.append(hdr)
    lines.append(units)
    lines.append(sep)

    for r in rows:
        line = (
            f"{r['benchmark']:<16} | "
            f"{fmt(r['wire_mb'], 2):>8} | "
            f"{fmt(r['kernel_ms']):>10} | "
            f"{fmt(r['scatter_ms']):>10} | "
            f"{fmt(r['e2e_ms']):>10} | "
            f"{fmt(r['throughput_gbps']):>10} | "
            f"{fmt(r['concurrency'], 2):>6} | "
            f"{r['hw_status']:>4} | "
            f"{r['emu_status']:>4}"
        )
        lines.append(line)

    lines.append(sep)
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
            "Benchmark", "Wire (MB)",
            "Kernel Time (ms)", "Host Scatter (ms)",
            "E2E Latency (ms)", "Throughput (GB/s)",
            "Concurrency (PEs)", "HW Status", "EMU Status",
        ])
        for r in rows:
            writer.writerow([
                r["benchmark"],
                r["wire_mb"] if r["wire_mb"] is not None else "",
                r["kernel_ms"] if r["kernel_ms"] is not None else "",
                r["scatter_ms"] if r["scatter_ms"] is not None else "",
                r["e2e_ms"] if r["e2e_ms"] is not None else "",
                r["throughput_gbps"] if r["throughput_gbps"] is not None else "",
                r["concurrency"] if r["concurrency"] is not None else "",
                r["hw_status"],
                r["emu_status"],
            ])

    # Print to stdout
    print(report_txt)
    print(f"  Reports saved to:")
    print(f"    {txt_path}")
    print(f"    {csv_path}")


# Main

def main():
    parser = argparse.ArgumentParser(
        description="ProtoXL deserialize Table 3 Report Generator: merges HW + HW_EMU results",
    )
    parser.add_argument(
        "--reports-dir", default="reports",
        help="Base directory containing benchmark report subdirectories (default: reports)",
    )
    parser.add_argument(
        "--output", default="reports/table3/de_table3_report",
        help="Output file base name without extension (default: reports/table3/de_table3_report)",
    )
    parser.add_argument(
        "--benchmarks", nargs="*", default=None,
        help="List of benchmark names to include (default: all known benchmarks)",
    )
    parser.add_argument(
        "--kernel-from-hw", action="store_true",
        help="Take kernel time from the TARGET=hw run log instead of the hw_emu "
             "profile. Use when a board run exists; the host reports genuine "
             "device time there.",
    )
    args = parser.parse_args()

    benchmarks = args.benchmarks if args.benchmarks else BENCHMARKS

    # Filter to only benchmarks that have at least one result
    available = []
    for b in benchmarks:
        hw_exists = any(os.path.exists(os.path.join(args.reports_dir, b, d, "run.log"))
                        for d in ("de.hw", "hw"))
        emu_exists = any(os.path.exists(os.path.join(args.reports_dir, b, d, "run.log"))
                         for d in ("de.hw_emu", "hw_emu", "de.sw_emu"))
        if hw_exists or emu_exists:
            available.append(b)

    if not available:
        print(f"[ERROR] No deserialize results found in '{args.reports_dir}/'.")
        print(f"        Run 'make de_run TARGET=hw_emu BENCHMARK=<suite>' first.")
        sys.exit(1)

    print(f"[INFO] Found results for {len(available)} benchmark(s): {', '.join(available)}")
    generate_report(args.reports_dir, args.output, available, args.kernel_from_hw)


if __name__ == "__main__":
    main()
