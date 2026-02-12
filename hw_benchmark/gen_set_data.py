#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import re
import sys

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

def generate():
    proto_file = "benchmark.proto" 
    if len(sys.argv) > 1: proto_file = sys.argv[1]
    try:
        with open(proto_file, "r") as f: content = f.read()
    except:
        print(f"Error: {proto_file} not found")
        return

    msgs = parse_proto_messages(content)
    known_msgs = set(msgs.keys())

    lines = []
    lines.append("#pragma once")
    lines.append('#include "fpga_wrappers.h"')
    lines.append('#include "benchmark_data.h"') 
    lines.append("")
    
    # Forward Declarations
    for m in msgs:
        lines.append(f"void run_layout_{m}(FPGA_Friendly_{m}& wrapper, const RawData_{m}& raw);")
        lines.append(f"void run_fill_{m}(FPGA_Friendly_{m}& wrapper, const RawData_{m}& raw);")
    lines.append("")

    # --- 1. LAYOUT Generation (Header Setup) ---
    for m_name, fields in msgs.items():
        lines.append(f"inline void run_layout_{m_name}(FPGA_Friendly_{m_name}& wrapper, const RawData_{m_name}& raw) {{")
        for qual, ftype, fname, _ in fields:
            is_repeated = (qual == "repeated")
            
            if ftype in known_msgs:
                # Nested Message
                nested_var = f"nested_{fname}"
                if is_repeated:
                    lines.append(f"    for (const auto& item : raw.{fname}) {{")
                    lines.append(f"        wrapper.layout_start_{fname}();")
                    lines.append(f"        FPGA_Friendly_{ftype} {nested_var}(wrapper.get_curr_ptr(), 0);")
                    lines.append(f"        run_layout_{ftype}({nested_var}, item);")
                    lines.append(f"        wrapper.layout_end_{fname}();")
                    lines.append(f"    }}")
                else:
                    lines.append(f"    wrapper.layout_start_{fname}();")
                    lines.append(f"    FPGA_Friendly_{ftype} {nested_var}(wrapper.get_curr_ptr(), 0);")
                    lines.append(f"    run_layout_{ftype}({nested_var}, raw.{fname});")
                    lines.append(f"    wrapper.layout_end_{fname}();")
            else:
                # [FIXED LOGIC HERE]
                if is_repeated:
                    if ftype == "string" or ftype == "bytes":
                         # Repeated String: Needs vector to calculate total size
                         lines.append(f"    wrapper.layout_{fname}(raw.{fname});")
                    else:
                         # Repeated Primitive: Just needs count
                         lines.append(f"    wrapper.layout_{fname}(raw.{fname}.size());")
                else:
                    # Singular
                    if ftype == "string" or ftype == "bytes":
                        # Singular String: Needs value for length
                        lines.append(f"    wrapper.layout_{fname}(raw.{fname});")
                    else:
                        # Singular Primitive: NO ARGUMENTS needed (Fixed 16 bytes)
                        lines.append(f"    wrapper.layout_{fname}();") 

        lines.append("}")
        lines.append("")

    # --- 2. FILL Generation (Data Write Only) ---
    for m_name, fields in msgs.items():
        lines.append(f"inline void run_fill_{m_name}(FPGA_Friendly_{m_name}& wrapper, const RawData_{m_name}& raw) {{")
        for qual, ftype, fname, _ in fields:
            is_repeated = (qual == "repeated")
            if ftype in known_msgs:
                nested_var = f"nested_{fname}"
                if is_repeated:
                    lines.append(f"    for (const auto& item : raw.{fname}) {{")
                    lines.append(f"        wrapper.fill_start_{fname}();")
                    lines.append(f"        FPGA_Friendly_{ftype} {nested_var}(wrapper.get_curr_ptr(), 0);")
                    lines.append(f"        run_fill_{ftype}({nested_var}, item);")
                    lines.append(f"        wrapper.fill_end_{fname}();")
                    lines.append(f"    }}")
                else:
                    lines.append(f"    wrapper.fill_start_{fname}();")
                    lines.append(f"    FPGA_Friendly_{ftype} {nested_var}(wrapper.get_curr_ptr(), 0);")
                    lines.append(f"    run_fill_{ftype}({nested_var}, raw.{fname});")
                    lines.append(f"    wrapper.fill_end_{fname}();")
            else:
                lines.append(f"    wrapper.fill_{fname}(raw.{fname});")
        lines.append("}")
        lines.append("")

    print("\n".join(lines))

if __name__ == "__main__":
    generate()