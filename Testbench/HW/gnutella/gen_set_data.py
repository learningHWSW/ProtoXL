#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import re
import sys

# =====================================================================
# [ON/OFF Switch] Protobuf Version Configuration
# True  : Proto3 (Ultra-fast acceleration of scalar arrays using ftype=7 Packed Array)
# False : Proto2 (Transmits scalar arrays as Unpacked with individual headers)
# =====================================================================
USE_PROTO3 = True

def parse_proto_messages(content):
    msgs = {}
    msg_stack = []
    lines = content.split('\n')
    for line in lines:
        line = line.split('//')[0].strip()
        if not line: continue
        m_start = re.match(r"message\s+(\w+)\s*\{", line)
        if m_start:
            msg_name = m_start.group(1)
            msgs[msg_name] = []
            msg_stack.append(msg_name)
            continue
        m_enum = re.match(r"enum\s+(\w+)\s*\{", line)
        if m_enum:
            msg_stack.append("ENUM_BLOCK")
            continue
        if line == "}":
            if msg_stack: msg_stack.pop()
            continue
        if msg_stack and msg_stack[-1] != "ENUM_BLOCK":
            m_field = re.match(r"(optional|required|repeated)\s+([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)
            if m_field:
                qual, typ, name, num = m_field.groups()
                typ = typ.split('.')[-1]
                msgs[msg_stack[-1]].append((qual, typ, name.lower(), num))
    return msgs

def generate(proto_file, is_proto3):
    try:
        with open(proto_file, "r") as f: content = f.read()
    except:
        print(f"Error: {proto_file} not found")
        return

    msgs = parse_proto_messages(content)
    known_msgs = set(msgs.keys())

    lines = []
    lines.append('#include "benchmark_data.h"') 
    lines.append("")
    
    # Forward Declarations
    for m in msgs:
        lines.append(f"void run_fill_{m}(Cursor& c, FPGA_Friendly_{m}& wrapper, const RawData_{m}& raw);")
    lines.append("")
    
    # --- FILL Generation ---
    for m_name, fields in msgs.items():
        lines.append(f"inline void run_fill_{m_name}(Cursor& c, FPGA_Friendly_{m_name}& wrapper, const RawData_{m_name}& raw) {{")
        for qual, ftype, fname, _ in fields:
            is_repeated = (qual == "repeated")
            is_nested = (ftype in known_msgs)

            if is_nested:
                if is_repeated:
                    lines.append(f"    for (size_t i = 0; i < raw.{fname}.size(); ++i) {{")
                    lines.append(f"        wrapper.fill_start_{fname}(c);")
                    lines.append(f"        run_fill_{ftype}(c, wrapper.shadow_{fname}[i], raw.{fname}[i]);")
                    lines.append(f"        wrapper.fill_end_{fname}(c);")
                    lines.append(f"    }}")
                else:
                    lines.append(f"    wrapper.fill_start_{fname}(c);")
                    lines.append(f"    run_fill_{ftype}(c, wrapper.shadow_{fname}, raw.{fname});")
                    lines.append(f"    wrapper.fill_end_{fname}(c);")
            else:
                if is_repeated:
                    # [ON/OFF Branch] Packed transmission if Proto3 is ON, individual loop transmission if OFF
                    if ftype not in ["string", "bytes"] and is_proto3:
                        lines.append(f"    wrapper.fill_packed_{fname}(c, raw.{fname});")
                    else:
                        # For Proto2, the host must reserve memory first, so insert before the loop
                        if ftype not in ["string", "bytes"]:
                            lines.append(f"    wrapper.reserve_{fname}(raw.{fname}.size());")
                        lines.append(f"    for(size_t i=0; i<raw.{fname}.size(); ++i) wrapper.fill_{fname}(c, raw.{fname}[i], i);")
                else:
                    lines.append(f"    wrapper.fill_{fname}(c, raw.{fname});")

        lines.append("}")
        lines.append("")

    print("\n".join(lines))

if __name__ == "__main__":
    proto_file = "benchmark.proto" 
    is_proto3 = USE_PROTO3
    
    # Support ON/OFF override via CLI parameters
    for arg in sys.argv[1:]:
        if arg == "--proto2": is_proto3 = False
        elif arg == "--proto3": is_proto3 = True
        elif not arg.startswith("--"): proto_file = arg
        
    generate(proto_file, is_proto3)
