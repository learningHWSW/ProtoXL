#!/usr/bin/env python3
"""
Builds the Table 3 report from HW run logs (PIR population/transfer time,
input/output size) and HW_EMU profile_kernels.csv (RTL kernel time).

Both halves are optional. A benchmark that has only been run on HW_EMU still
gets its sizes, iteration count and PIR population time, read out of the
hw_emu run.log instead -- those are target-independent or host-side numbers.
PIR transfer is the only column that needs a real HW run.

    python3 generate_table3.py [--reports-dir reports] [--output reports/table3/table3_report]

The stages are overlapped, so E2E = max(PIR population, PIR transfer, kernel).
"""

import argparse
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
    """Reads times (ms), sizes (MB), iteration count and status from a run.log.

    Both the HW and the HW_EMU run.log carry the same Performance Summary block
    (under emulation host.cpp prints it only when PROTOXL_FORCE_PERF=1), so this
    parser serves either. Mind that "PIR Transfer Time (Avg)" is a host-side
    OpenCL event duration and is meaningless when it comes from an emulation
    log -- see parse_emu_kernel_from_run_log.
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

    return result


def parse_emu_kernel_from_run_log(log_path: str) -> dict:
    """Emulated time (ms, total over all iterations) from an HW_EMU run.log.

    Reads the Vitis emulation summary line, e.g.

        INFO::[ Vitis-EM 22 ] [Time elapsed: 7 minute(s) 8 seconds,
                               Emulation time: 0.635742 ms]

    "Emulation time" is simulated device time; "Time elapsed" is the simulator's
    host wall clock and is deliberately ignored.

    Do NOT substitute the OpenCL kernel-event duration that host.cpp prints as
    "PIR Transfer Time (Avg)". Under hw_emu those event timestamps follow the
    simulator's wall clock rather than emulated time, so they are wrong by
    several orders of magnitude: lobster reported 189512.6446 ms against an
    emulated 0.635742 ms, after a 7m08s simulation.
    """
    out = {"emu_time_ms": None, "num_iter": None}
    if not os.path.exists(log_path):
        return out
    with open(log_path, "r") as f:
        content = f.read()
    # Last occurrence: one line per device, and the final one closes the run.
    ms = re.findall(r"Emulation time:\s*([\d.]+)\s*ms", content)
    if ms:
        out["emu_time_ms"] = float(ms[-1])
    m = re.search(r"Number of iteration\s*:\s*(\d+)", content)
    if m:
        out["num_iter"] = int(m.group(1))
    return out


def parse_hw_emu_profile(reports_dir: str, bench: str) -> dict:
    """Reads the RTL kernel time for one benchmark from reports/<bench>/hw_emu/.

    Preferred source is profile_kernels.csv (XRT CU running time). When that is
    absent -- XRT 2021 and later emit profile_summary.csv instead, so on current
    tool versions it always is -- the kernel time is taken from the run.log
    Performance Summary instead. Either way a benchmark with no hw_emu data at
    all leaves the Kernel column empty rather than failing.
    """
    result = {
        "max_kernel_us": None,
        "emu_total_ms": None,
        "emu_num_iter": None,
        "per_pe_us": {},
        "status": "N/A",
        "source": None,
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
        # No CU profile: fall back to the kernel event time in the run log.
        emu = parse_emu_kernel_from_run_log(emu_log)
        if emu["emu_time_ms"] is not None:
            result["emu_total_ms"] = emu["emu_time_ms"]
            result["emu_num_iter"] = emu["num_iter"]
            result["source"] = "run.log:Emulation time"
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
        result["source"] = "profile_kernels.csv"
    else:
        emu = parse_emu_kernel_from_run_log(emu_log)
        if emu["emu_time_ms"] is not None:
            result["emu_total_ms"] = emu["emu_time_ms"]
            result["emu_num_iter"] = emu["num_iter"]
            result["source"] = "run.log:Emulation time"

    return result


# Report generation

def generate_report(reports_dir: str, output_base: str, benchmarks: list):
    """Merges the HW and HW_EMU data into the Table 3 report."""
    rows = []

    for bench in benchmarks:
        hw_log = os.path.join(reports_dir, bench, "hw", "run.log")
        emu_log = os.path.join(reports_dir, bench, "hw_emu", "run.log")
        hw_data = parse_hw_run_log(hw_log)
        # The hw_emu run.log holds the same Performance Summary block, so it can
        # stand in for the host-side numbers when hw has not been run yet, e.g.
        # after "make run TARGET=hw_emu" on its own followed by "make report".
        emu_log_data = parse_hw_run_log(emu_log)

        def pick(key, hw=hw_data, emu=emu_log_data):
            return hw[key] if hw[key] is not None else emu[key]

        emu_data = parse_hw_emu_profile(reports_dir, bench)

        # Sizes and the iteration count do not depend on the target.
        input_mb = pick("input_mb")
        output_mb = pick("output_mb")

        # PIR population is pure host work (filling the pointer table), so an
        # emulation run measures it just as well as hardware. PIR transfer is
        # the OpenCL kernel-event duration, which under emulation tracks the
        # simulator's wall clock and is off by orders of magnitude, so it is
        # only ever taken from a real HW run.
        pir_pop_ms = pick("pir_pop_ms")
        pir_transfer_ms = hw_data["pir_transfer_ms"]
        host_src = "hw" if hw_data["pir_pop_ms"] is not None else (
            "hw_emu" if emu_log_data["pir_pop_ms"] is not None else None
        )

        # Compute derived metrics
        kernel_ms = None
        e2e_ms = None
        throughput_gbps = None

        if emu_data["max_kernel_us"] is not None:
            # The csv holds the total over every iteration of the emulation run,
            # so scale by that run's iteration count -- not the HW run's, which
            # may differ or be absent entirely.
            num_iter = emu_log_data["num_iter"] or hw_data["num_iter"] or 1
            kernel_ms = (emu_data["max_kernel_us"] / num_iter) / 1000.0  # us -> ms
        elif emu_data["emu_total_ms"] is not None:
            # Emulation time covers the whole run; scale to one iteration
            num_iter = emu_data["emu_num_iter"] or emu_log_data["num_iter"] or hw_data["num_iter"] or 1
            kernel_ms = emu_data["emu_total_ms"] / num_iter

        # Overlapped pipeline, so E2E is the slowest stage
        vals = [v for v in [pir_pop_ms, pir_transfer_ms, kernel_ms] if v is not None]
        if vals:
            e2e_ms = max(vals)

        if e2e_ms is not None and output_mb is not None and e2e_ms > 0:
            # bytes / seconds / 1e9 = GB/s
            output_bytes = output_mb * 1024 * 1024
            throughput_gbps = output_bytes / (e2e_ms * 1e-3) / 1e9

        rows.append({
            "benchmark": bench,
            "input_mb": input_mb,
            "output_mb": output_mb,
            "pir_pop_ms": pir_pop_ms,
            "pir_transfer_ms": pir_transfer_ms,
            "kernel_ms": kernel_ms,
            "e2e_ms": e2e_ms,
            "throughput_gbps": throughput_gbps,
            "hw_status": hw_data["status"],
            "emu_status": emu_data["status"],
            "kernel_src": emu_data["source"],
            "host_src": host_src,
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
    lines.append("    HW   :  PIR Transfer (Avg); also PIR Population (Avg) and Input/Output")
    lines.append("            Size, which fall back to the hw_emu run.log when HW has not run")
    lines.append("    EMU  :  Serialization Kernel Time (Avg), from RTL simulation --")
    lines.append("            profile_kernels.csv CU running time when XRT emitted one,")
    lines.append("            else the Vitis-EM \"Emulation time\" in the hw_emu run.log")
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

    # Print to stdout
    print(report_txt)
    srcs = sorted({r["kernel_src"] for r in rows if r["kernel_src"]})
    if srcs:
        print(f"  Kernel time source: {', '.join(srcs)}")
    emu_host = [r["benchmark"] for r in rows if r["host_src"] == "hw_emu"]
    if emu_host:
        print("  PIR Population / sizes read from the hw_emu run.log (no HW run yet): "
              f"{', '.join(emu_host)}")
        print("  PIR Transfer stays blank for those: the emulated value is not comparable.")
    missing = [r["benchmark"] for r in rows if r["kernel_ms"] is None]
    if missing:
        print(f"  No hw_emu kernel time yet: {', '.join(missing)}")
        print("    -> run 'make collect-profile TARGET=hw_emu Benchmark=<b>' if the run")
        print("       finished but reports/<b>/hw_emu/profile_kernels.csv is missing.")
    print(f"  Reports saved to:")
    print(f"    {txt_path}")
    print(f"    {csv_path}")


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
