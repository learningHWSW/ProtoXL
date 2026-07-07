#!/usr/bin/env python3
"""
ProtoXL Framework: FPGA-Accelerated Protobuf Serialization for CXL Type-2
Department of Electrical and Computer Engineering, Inha University

Author: JinSuk Lee
Description: Generates dummy C++ data structures and populations functions
             from .proto definitions to establish baseline measurements.
"""
import argparse
import logging
import re
import sys
from collections import defaultdict, deque

BASIC_TYPES = ["int32", "int64", "uint32", "uint64", "sint32", "sint64", 
               "bool", "string", "bytes", "float", "double", 
               "fixed32", "fixed64", "sfixed32", "sfixed64"]

TYPE_CPP_MAP = {
    "int32": "int32_t", "int64": "int64_t", "uint32": "uint32_t", "uint64": "uint64_t",
    "fixed32": "uint32_t", "fixed64": "uint64_t", "bool": "bool",
    "float": "float", "double": "double",
    "string": "std::string", "bytes": "std::string"
}

def parse_proto_messages(content):
    msgs = {}
    enums = defaultdict(list) 
    msg_stack = []
    
    current_enum = None
    current_enum_vals = []
    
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
            enum_name = m_enum.group(1)
            current_enum = enum_name
            current_enum_vals = []
            msg_stack.append("ENUM_BLOCK")
            continue

        if current_enum and "ENUM_BLOCK" in msg_stack:
            m_entry = re.match(r"\s*(\w+)\s*=\s*(-?\d+);", line)
            if m_entry:
                k, v = m_entry.groups()
                current_enum_vals.append((k, v))
            if line != "}": continue

        if line == "}":
            if msg_stack and msg_stack[-1] == "ENUM_BLOCK":
                msg_stack.pop() 
                parent = msg_stack[-1] if msg_stack else "GLOBAL"
                enums[parent].append((current_enum, current_enum_vals))
                current_enum = None
            elif msg_stack: 
                msg_stack.pop()
            continue
            
        if msg_stack and msg_stack[-1] != "ENUM_BLOCK":
            m_field = re.match(r"^(?:(optional|required|repeated)\s+)?([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)
            if m_field:
                qual, typ, name, num = m_field.groups()
                typ = typ.split('.')[-1]
                msgs[msg_stack[-1]].append((qual, typ, name.lower(), num))
                
    return msgs, enums

def topological_sort(msgs):
    adj = defaultdict(set)
    in_degree = defaultdict(int)
    nodes = set(msgs.keys())
    
    for m_name, fields in msgs.items():
        for qual, ftype, _, _ in fields:
            if ftype in nodes and ftype != m_name: 
                if m_name not in adj[ftype]:
                    adj[ftype].add(m_name)
                    in_degree[m_name] += 1
    
    queue = deque([n for n in nodes if in_degree[n] == 0])
    sorted_msgs = []
    
    while queue:
        u = queue.popleft()
        sorted_msgs.append(u)
        for v in adj[u]:
            in_degree[v] -= 1
            if in_degree[v] == 0:
                queue.append(v)
                
    if len(sorted_msgs) != len(nodes):
        remaining = nodes - set(sorted_msgs)
        sorted_msgs.extend(list(remaining))
        
    return sorted_msgs

def generate(args):
    try:
        with open(args.input, "r", encoding='utf-8') as f: 
            content = f.read()
    except FileNotFoundError:
        logging.error(f"Input file not found: {args.input}")
        sys.exit(1)

    msgs, enums = parse_proto_messages(content)
    if not msgs and not enums:
        logging.error("No valid messages or enums parsed.")
        sys.exit(1)

    known_msgs = set(msgs.keys())
    known_enums = {ename for enum_list in enums.values() for ename, _ in enum_list}
    sorted_msg_names = topological_sort(msgs)
    
    lines = [
        "#pragma once", 
        "#include <vector>", 
        "#include <string>", 
        "#include <cstdint>", 
        ""
    ]
    
    for m in sorted_msg_names: lines.append(f"struct RawData_{m};")
    lines.append("")

    # Ensure global enums are visible to structs
    if "GLOBAL" in enums:
        for ename, evals in enums["GLOBAL"]:
            lines.append(f"enum {ename} {{")
            for k, v in evals:
                lines.append(f"    {k} = {v},")
            lines.append("};\n")

    for m_name in sorted_msg_names:
        fields = msgs[m_name]
        lines.append(f"struct RawData_{m_name} {{")
        
        if m_name in enums:
            for ename, evals in enums[m_name]:
                lines.append(f"    enum {ename} {{")
                for k, v in evals:
                    lines.append(f"        {k} = {v},")
                lines.append("    };")
        
        for qual, ftype, fname, _ in fields:
            cpp_type = "int32_t" 
            
            if ftype in known_msgs:
                cpp_type = f"RawData_{ftype}"
            elif ftype in known_enums:
                cpp_type = ftype 
            elif ftype in TYPE_CPP_MAP:
                cpp_type = TYPE_CPP_MAP[ftype]
            
            if qual == "repeated":
                lines.append(f"    std::vector<{cpp_type}> {fname};")
            else:
                lines.append(f"    {cpp_type} {fname};")
        lines.append("};\n")

    for m in sorted_msg_names: lines.append(f"RawData_{m} prepare_{m}_data();")
    lines.append("")

    import random # Kept local for baseline seeding
    for m_name in sorted_msg_names:
        fields = msgs[m_name]
        lines.append(f"inline RawData_{m_name} prepare_{m_name}_data() {{")
        lines.append(f"    RawData_{m_name} d;")
        for qual, ftype, fname, _ in fields:
            is_rep = (qual == "repeated")
            count = random.randint(2,4) if is_rep else 1
            
            for _ in range(count):
                val = ""
                if ftype in known_msgs:
                    val = f"prepare_{ftype}_data()"
                elif ftype in known_enums:
                     found = False
                     if "GLOBAL" in enums:
                         for ename, evals in enums["GLOBAL"]:
                             if ename == ftype and evals:
                                 val = f"{evals[0][0]}" 
                                 found = True; break
                     
                     if not found and m_name in enums:
                         for ename, evals in enums[m_name]:
                             if ename == ftype and evals:
                                 val = f"RawData_{m_name}::{evals[0][0]}"
                                 found = True; break
                     
                     if not found: val = f"({ftype})0"

                elif ftype in ["string", "bytes"]:
                    val = '"test_str"'
                elif ftype == "bool":
                    val = "true"
                elif ftype in ["float", "double"]:
                    val = "3.14"
                else: 
                    val = "1"
                
                if is_rep: lines.append(f"    d.{fname}.push_back({val});")
                else:      lines.append(f"    d.{fname} = {val};")
        lines.append("    return d;\n}")

    print("\n".join(lines))

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Generate dummy workload structs for ProtoXL.")
    parser.add_argument("-i", "--input", default="benchmark.proto", help="Input protobuf file")
    args = parser.parse_args()
    
    logging.basicConfig(level=logging.INFO, format='[%(levelname)s] %(message)s')
    generate(args)