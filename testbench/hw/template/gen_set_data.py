#!/usr/bin/env python3
"""
ProtoXL Framework: FPGA-Accelerated Protobuf Serialization for CXL Type-2
Department of Electrical and Computer Engineering, Inha University

Author: JinSuk Lee
Description: Generates inline filler functions to populate FPGA-friendly shadow 
             structures from raw benchmark data, managing memory cursor advancement.
"""
import argparse
import logging
import re
import sys

def parse_proto_messages(content):
    msgs = {}
    msg_stack = []
    
    for line in content.split('\n'):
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
            m_field = re.match(r"^(?:(optional|required|repeated)\s+)?([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)
            if m_field:
                qual, typ, name, num = m_field.groups()
                typ = typ.split('.')[-1]
                msgs[msg_stack[-1]].append((qual, typ, name.lower(), num))
    return msgs

def generate(args):
    try:
        with open(args.input, "r", encoding='utf-8') as f: 
            content = f.read()
    except FileNotFoundError:
        logging.error(f"Input file not found: {args.input}")
        sys.exit(1)

    msgs = parse_proto_messages(content)
    known_msgs = set(msgs.keys())

    lines = ['#include "benchmark_data.h"', ""]
    
    for m in msgs:
        lines.append(f"void run_fill_{m}(Cursor& c, FPGA_Friendly_{m}& wrapper, const RawData_{m}& raw);")
    lines.append("")
    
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
                    if ftype not in ["string", "bytes"]:
                        lines.append(f"    wrapper.fill_packed_{fname}(c, raw.{fname});")
                    else:
                        lines.append(f"    for(size_t i = 0; i < raw.{fname}.size(); ++i) wrapper.fill_{fname}(c, raw.{fname}[i], i);")
                else:
                    lines.append(f"    wrapper.fill_{fname}(c, raw.{fname});")

        lines.append("}\n")

    print("\n".join(lines))

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Generate data filler logic for FPGA shadow structures.")
    parser.add_argument("-i", "--input", default="benchmark.proto", help="Input protobuf file")
    args = parser.parse_args()
    
    logging.basicConfig(level=logging.INFO, format='[%(levelname)s] %(message)s')
    generate(args)