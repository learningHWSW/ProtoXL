import re
import random
import sys
from collections import defaultdict, deque

# Basic Types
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
    # Stores enums as { 'MessageName': [...], 'GLOBAL': [...] }
    enums = defaultdict(list) 
    
    msg_stack = []
    
    # Enum Parsing State
    current_enum = None
    current_enum_vals = []
    
    lines = content.split('\n')
    for line in lines:
        line = line.split('//')[0].strip()
        if not line: continue
        
        # 1. Message Start
        m_start = re.match(r"message\s+(\w+)\s*\{", line)
        if m_start:
            msg_name = m_start.group(1)
            msgs[msg_name] = []
            msg_stack.append(msg_name)
            continue
            
        # 2. Enum Start
        m_enum = re.match(r"enum\s+(\w+)\s*\{", line)
        if m_enum:
            enum_name = m_enum.group(1)
            current_enum = enum_name
            current_enum_vals = []
            msg_stack.append("ENUM_BLOCK") # Marker to track we are inside an enum
            continue

        # Enum Entry
        if current_enum and "ENUM_BLOCK" in msg_stack:
            # Matches: NAME = VALUE;
            m_entry = re.match(r"\s*(\w+)\s*=\s*(-?\d+);", line)
            if m_entry:
                k, v = m_entry.groups()
                current_enum_vals.append((k, v))
            # Continue to next line inside enum block
            if line != "}": continue

        # 3. Block End
        if line == "}":
            if msg_stack and msg_stack[-1] == "ENUM_BLOCK":
                # Finish Enum
                msg_stack.pop() # Remove ENUM_BLOCK marker
                
                # Determine parent: If stack is empty, it's GLOBAL. If not, it's a Message.
                parent = msg_stack[-1] if msg_stack else "GLOBAL"
                enums[parent].append((current_enum, current_enum_vals))
                current_enum = None
            elif msg_stack: 
                msg_stack.pop() # Finish Message
            continue
            
        # 4. Field Parsing
        if msg_stack and msg_stack[-1] != "ENUM_BLOCK":
            #m_field = re.match(r"(optional|required|repeated)\s+([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)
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

def generate():
    proto_file = "benchmark.proto"
    if len(sys.argv) > 1: proto_file = sys.argv[1]

    try:
        with open(proto_file, "r") as f: content = f.read()
    except:
        print("Error: File not found")
        return

    msgs, enums = parse_proto_messages(content)
    if not msgs and not enums:
        print("Error: No messages or enums parsed.")
        return

    known_msgs = set(msgs.keys())
    
    # Collect all known enums to map field types correctly
    known_enums = set()
    for m, enum_list in enums.items():
        for ename, _ in enum_list:
            known_enums.add(ename)

    sorted_msg_names = topological_sort(msgs)
    
    lines = ["#pragma once", "#include <vector>", "#include <string>", "#include <cstdint>", ""]
    
    # Forward Declarations
    for m in sorted_msg_names: lines.append(f"struct RawData_{m};")
    lines.append("")

    # -------------------------------------------------------------------------
    # [FIX] Generate Global Enums FIRST (so they are visible to structs)
    # -------------------------------------------------------------------------
    if "GLOBAL" in enums:
        for ename, evals in enums["GLOBAL"]:
            lines.append(f"enum {ename} {{")
            for k, v in evals:
                lines.append(f"    {k} = {v},")
            lines.append(f"}};")
            lines.append("")

    # -------------------------------------------------------------------------
    # Struct Definitions
    # -------------------------------------------------------------------------
    for m_name in sorted_msg_names:
        fields = msgs[m_name]
        lines.append(f"struct RawData_{m_name} {{")
        
        # Define Nested Enums
        if m_name in enums:
            for ename, evals in enums[m_name]:
                lines.append(f"    enum {ename} {{")
                for k, v in evals:
                    lines.append(f"        {k} = {v},")
                lines.append(f"    }};")
        
        for qual, ftype, fname, _ in fields:
            cpp_type = "int32_t" 
            
            if ftype in known_msgs:
                cpp_type = f"RawData_{ftype}"
            elif ftype in known_enums:
                cpp_type = ftype # Use enum type directly (works for both global and nested if scoped correctly)
            elif ftype in TYPE_CPP_MAP:
                cpp_type = TYPE_CPP_MAP[ftype]
            
            if qual == "repeated":
                lines.append(f"    std::vector<{cpp_type}> {fname};")
            else:
                lines.append(f"    {cpp_type} {fname};")
        lines.append("};")
        lines.append("")

    # Prepare Functions (Dummy Data)
    for m in sorted_msg_names: lines.append(f"RawData_{m} prepare_{m}_data();")
    lines.append("")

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
                     # Check Global Enums
                     found = False
                     if "GLOBAL" in enums:
                         for ename, evals in enums["GLOBAL"]:
                             if ename == ftype and evals:
                                 # Use global enum value directly (e.g., "BUY")
                                 val = f"{evals[0][0]}" 
                                 found = True; break
                     
                     # Check Nested Enums (if not found globally)
                     if not found and m_name in enums:
                         for ename, evals in enums[m_name]:
                             if ename == ftype and evals:
                                 # Use scoped value (e.g., "RawData_M::VAL")
                                 val = f"RawData_{m_name}::{evals[0][0]}"
                                 found = True; break
                     
                     if not found: val = f"({ftype})0"

                elif ftype in ["string", "bytes"]:
                    val = '"test_str"'
                elif ftype == "bool":
                    val = "true"
                elif ftype in ["float", "double"]:
                    val = "3.14"
                elif "int" in ftype or "fixed" in ftype: 
                    val = "1" 
                else: 
                    val = "1"
                
                if is_rep: lines.append(f"    d.{fname}.push_back({val});")
                else:      lines.append(f"    d.{fname} = {val};")
        lines.append("    return d;")
        lines.append("}")
        lines.append("")

    print("\n".join(lines))

if __name__ == "__main__":
    generate()
