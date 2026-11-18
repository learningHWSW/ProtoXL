#!/usr/bin/env bash
# Checks each suite's schema ROM dst_offset equals FieldEntry::offset, so decoded values cannot land in the wrong member.
set -u
R="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
TMP="${1:-/tmp/protoxl_rom}"
mkdir -p "$TMP"

SUITES="bench0 bench1 bench2 bench3 bench4 bench5 gnutella lobster tinystories stackoverflow legal web"
XRT_INC=/opt/xilinx/xrt/include
HLS_INC=/backup/opt/Xilinx/Vitis_HLS/2023.2/include

fail=0
for s in $SUITES; do
    d="$R/testbench/hw/$s"
    [ -f "$d/benchmark.proto" ] || { printf "%-15s SKIP (no proto)\n" "$s"; continue; }

    work="$TMP/$s"; mkdir -p "$work"
    if ! python3 "$R/testbench/hw/template/gen_schema_rom.py" -i "$d/benchmark.proto" \
            > "$work/schema_rom.h" 2>"$work/gen.log"; then
        printf "%-15s FAIL (generator)\n" "$s"; sed 's/^/    /' "$work/gen.log"; fail=1; continue
    fi

    # Root messages are read from the proto, independent of the generator's ROM_MSG_NAMES order.
    roots=$(grep -oP '^\s*message\s+\K\w+' "$d/benchmark.proto" | while read -r m; do printf "CHECK(%s); " "$m"; done)

    if ! g++ -O1 -std=c++17 -DROOT_CHECKS="$roots" \
            -I"$d" -I"$R/protoxl/src" -I"$work" -I"$R/common/includes/xcl2" \
            -I"$XRT_INC" -I"$HLS_INC" \
            -o "$work/validate_rom" "$R/testbench/hw/template/validate_schema_rom.cc" \
            -L/opt/xilinx/xrt/lib -lOpenCL 2>"$work/build.log"; then
        printf "%-15s FAIL (compile)\n" "$s"
        grep -E "error" "$work/build.log" | head -3 | sed 's/^/    /'
        fail=1; continue
    fi

    out=$("$work/validate_rom" 2>&1); rc=$?
    n=$(echo "$out" | grep -oP '\d+(?= fields checked)' | paste -sd+ | bc 2>/dev/null || echo 0)
    bad=$(echo "$out" | grep -oP '\d+(?= problem)' | tail -1)
    if [ "$rc" -eq 0 ]; then
        printf "%-15s OK   %5s fields, %s roots\n" "$s" "${n:-0}" "$(echo "$out" | grep -oP '\d+(?= root)')"
    else
        printf "%-15s FAIL %s problem(s)\n" "$s" "${bad:-?}"
        echo "$out" | grep -E "MISMATCH|MISSING|failed" | head -5 | sed 's/^/    /'
        fail=1
    fi
done
exit $fail
