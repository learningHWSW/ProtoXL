#!/usr/bin/env python3
"""
Prices candidate PDIR slot formats against the measured benchmark corpus.

Deserialization expands: a few wire bytes become a whole slot.  That makes the
device-to-host link, not the decoder, the thing most likely to set throughput --
so the slot format has to be chosen against measured field density and string
fraction rather than picked for tidiness.

Input is the stats file run_ref_check.py --stats-out produces.

    python3 analyze_expansion.py stats.txt
"""
import argparse
import sys
from collections import defaultdict

# U55C host link: Gen3 x16 is 16 GB/s per direction nominal, about 13 GB/s sustained.
LINK_GBPS_NOMINAL = 16.0
LINK_GBPS_SUSTAINED = 13.0
KERNEL_MHZ = 300.0


def parse(path):
    rows = []
    for line in open(path):
        d = {}
        for tok in line.split():
            if "=" not in tok:
                continue
            k, v = tok.split("=", 1)
            if k == "vhist":
                d[k] = [int(x) for x in v.split(",")]
            elif k in ("suite", "root", "mode"):
                d[k] = v
            else:
                d[k] = float(v) if "." in v else int(v)
        if d:
            rows.append(d)
    return rows


def price(r):
    """PDIR bytes under each candidate format, from measured slot counts."""
    scalar, submsg = r["s_scalar"], r["s_submsg"]
    strhdr, strpay = r["s_strhdr"], r["s_strpay"]
    pkhdr, pkpay = r["s_pkhdr"], r["s_pkpay"]

    # A: 16 B PIR-identical slots with string payload copied (what the reference emits).
    a = 16 * (scalar + submsg + strhdr + strpay + pkhdr + pkpay)

    # B: 16 B slots with strings passed by (wire_offset, len) reference.
    b = 16 * (scalar + submsg + strhdr + pkhdr + pkpay)

    # C: 8 B compact slots where the value fits 32 bits, else 16 B; strings by reference; packed pairs stay 16 B.
    fit32 = r["fit32"]
    wide = scalar - fit32
    c = 8 * fit32 + 16 * wide + 8 * submsg + 16 * strhdr + 8 * pkhdr + 16 * pkpay

    # D: zero-copy strings plus width-aware packed lanes (packed elements at natural width, the biggest numeric win).
    w1, w4, w8 = r["pkw1"], r["pkw4"], r["pkw8"]
    pk_bytes = 16 * ((w1 + 15) // 16 + (w4 + 3) // 4 + (w8 + 1) // 2) if (w1 or w4 or w8) else 0
    d = 16 * (scalar + submsg + strhdr + pkhdr) + pk_bytes

    # E: strings copied into PDIR plus width-aware packed lanes; the format the topology forces, since wire lives in HBM the host cannot reference.
    e = 16 * (scalar + submsg + strhdr + strpay + pkhdr) + pk_bytes

    return {"A": a, "B": b, "C": c, "D": d, "E": e}


def fmt_bytes(n):
    for unit in ("B", "KB", "MB", "GB"):
        if n < 1024 or unit == "GB":
            return f"{n:,.0f}{unit}" if unit == "B" else f"{n:,.1f}{unit}"
        n /= 1024


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("stats")
    args = ap.parse_args()

    rows = parse(args.stats)
    if not rows:
        sys.exit("no stats rows")

    by_suite = defaultdict(list)
    for r in rows:
        by_suite[r["suite"]].append(r)

    print("=" * 100)
    print("PDIR EXPANSION BY BENCHMARK SUITE  (PDIR bytes per wire byte)")
    print("=" * 100)
    print(f"{'suite':<15}{'wire':>11}{'fields/KB':>11}{'str%':>7}"
          f"{'A copy':>9}{'D zerocp+w':>12}{'E copy+w':>10}{'depth':>7}")
    print("-" * 100)

    tot = defaultdict(int)
    for suite in sorted(by_suite):
        rs = by_suite[suite]
        wire = sum(r["wire"] for r in rs)
        strb = sum(r["string_bytes"] for r in rs)
        flds = sum(r["fields"] for r in rs)
        depth = max(r["max_depth"] for r in rs)
        p = defaultdict(int)
        for r in rs:
            for k, v in price(r).items():
                p[k] += v
        for k in "ABCDE":
            tot[k] += p[k]
        tot["wire"] += wire
        tot["str"] += strb
        tot["fields"] += flds
        print(f"{suite:<15}{fmt_bytes(wire):>11}{flds / (wire / 1024):>11.1f}"
              f"{100 * strb / wire:>6.1f}%"
              f"{p['A'] / wire:>9.2f}{p['D'] / wire:>12.3f}"
              f"{p['E'] / wire:>10.3f}{depth:>7}")

    print("-" * 100)
    w = tot["wire"]
    print(f"{'TOTAL':<15}{fmt_bytes(w):>11}{tot['fields'] / (w / 1024):>11.1f}"
          f"{100 * tot['str'] / w:>6.1f}%"
          f"{tot['A'] / w:>9.2f}{tot['D'] / w:>12.3f}{tot['E'] / w:>10.3f}")

    # The worst case is what sizes the link, not the average.
    print()
    print("=" * 100)
    print("WORST-CASE MESSAGES  (highest expansion -- these size the link)")
    print("=" * 100)
    ranked = sorted(rows, key=lambda r: -price(r)["E"] / max(r["wire"], 1))
    print(f"{'suite':<15}{'message':<10}{'wire':>9}{'fields':>8}"
          f"{'A copy':>9}{'E copy+w':>10}")
    print("-" * 100)
    for r in ranked[:8]:
        p = price(r)
        print(f"{r['suite']:<15}{r['root']:<10}{r['wire']:>9}{r['fields']:>8}"
              f"{p['A'] / r['wire']:>9.2f}{p['E'] / r['wire']:>10.2f}")

    # Varint width -- the tag scanner's real workload.
    print()
    print("=" * 100)
    print("VARINT WIDTH DISTRIBUTION  (drives tag_scanner sizing)")
    print("=" * 100)
    hist = [0] * 10
    for r in rows:
        for i, v in enumerate(r["vhist"]):
            hist[i] += v
    total_v = sum(hist)
    for i, n in enumerate(hist):
        if n:
            bar = "#" * int(60 * n / total_v)
            print(f"  {i + 1:2d} byte{'s' if i else ' '}: {n:>9,} ({100 * n / total_v:>5.1f}%) {bar}")
    cum12 = 100 * (hist[0] + hist[1]) / total_v
    print(f"\n  {cum12:.1f}% of varints are 1-2 bytes -- the serial selection chain "
          f"after boundary detection stays short.")

    # Link budget.
    print()
    print("=" * 100)
    print("HOST-LINK BUDGET  (wire in from HBM, PDIR out to host RAM)")
    print("=" * 100)
    print(f"  Kernel clock {KERNEL_MHZ:.0f} MHz, one 16B wire lane per cycle per PE")
    lane_gbps = KERNEL_MHZ * 1e6 * 16 / 1e9
    print(f"  Per-PE wire ingest: {lane_gbps:.1f} GB/s, served from HBM (~460 GB/s")
    print(f"  aggregate on U55C), so ingest does NOT compete for the host link.")
    print(f"  Only PDIR egress crosses to host RAM.")
    print()
    print(f"{'format':<14}{'expansion':>11}{'out GB/s/PE':>14}"
          f"{'PEs @16GB/s':>14}{'PEs @13GB/s':>14}")
    print("-" * 100)
    for k, label in [("A", "A copy"), ("E", "E copy+width"), ("D", "D zerocopy*")]:
        exp = tot[k] / w
        out = lane_gbps * exp
        print(f"{label:<14}{exp:>11.3f}{out:>14.1f}"
              f"{LINK_GBPS_NOMINAL / out:>14.2f}{LINK_GBPS_SUSTAINED / out:>14.2f}")

    print()
    print("  * D is listed only as a lower bound. It assumes the host can")
    print("    dereference a wire offset, which it cannot when the wire buffer")
    print("    lives in FPGA HBM. Treat E as the achievable format.")
    print()
    print("  These are ceilings: a PE sustains 1 lane/cycle only when fields are")
    print("  dense, so treat them as upper bounds on PE count, not targets.")


if __name__ == "__main__":
    main()
