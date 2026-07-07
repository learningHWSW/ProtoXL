#!/usr/bin/env python3
import argparse
import logging
import re
import sys
from textwrap import dedent

TYPE_MAP = {
    "int32":  ("int32_t", "FT_INT32"), "int64":  ("int64_t", "FT_INT64"),
    "uint32": ("uint32_t", "FT_UINT32"), "uint64": ("uint64_t", "FT_UINT64"),
    "sint32": ("int32_t", "FT_SINT32"), "sint64": ("int64_t", "FT_SINT64"),
    "bool":   ("bool", "FT_BOOL"),
    "string": ("std::string", "FT_STRING"), "bytes":  ("std::string", "FT_BYTES"),
    "double": ("double", "FT_DOUBLE"), "float": ("float", "FT_FLOAT"),
    "fixed64": ("uint64_t", "FT_FIXED64"), "sfixed64": ("int64_t", "FT_SFIXED64"),
    "fixed32": ("uint32_t", "FT_FIXED32"), "sfixed32": ("int32_t", "FT_SFIXED32"),
}

# Maps proto primitive type -> packed FT type for repeated fields
PACKED_TYPE_MAP = {
    "int32":   "FT_INT32_PACKED",   "int64":   "FT_INT64_PACKED",
    "uint32":  "FT_UINT32_PACKED",  "uint64":  "FT_UINT64_PACKED",
    "sint32":  "FT_SINT32_PACKED",  "sint64":  "FT_SINT64_PACKED",
    "bool":    "FT_BOOL_PACKED",
    "double":  "FT_DOUBLE_PACKED",  "float":   "FT_FLOAT_PACKED",
    "fixed64": "FT_FIXED64_PACKED", "sfixed64":"FT_SFIXED64_PACKED",
    "fixed32": "FT_FIXED32_PACKED", "sfixed32":"FT_SFIXED32_PACKED",
}

def parse_proto(proto_path, syntax):
    messages = {}
    enums = {}  # key: constant_name (short), value: int
    enums_qualified = {}  # key: "MsgName::ConstName" or "OuterMsg::InnerMsg::ConstName", value: int
    msg_stack = []
    enum_name_stack = []  # track enum block name per nesting level
    
    try:
        with open(proto_path, 'r', encoding='utf-8') as f:
            for line in f:
                line = line.split('//')[0].strip()
                if not line: continue
                
                m_start = re.match(r"message\s+(\w+)\s*\{", line)
                if m_start:
                    msg_name = m_start.group(1)
                    messages[msg_name] = []
                    msg_stack.append(msg_name)
                    enum_name_stack.append(None)  # placeholder for non-enum block
                    continue
                
                m_enum = re.match(r"enum\s+(\w+)\s*\{", line)
                if m_enum:
                    enum_name = m_enum.group(1)
                    msg_stack.append("ENUM_BLOCK")
                    enum_name_stack.append(enum_name)
                    continue
                    
                if line == "}":
                    if msg_stack: 
                        msg_stack.pop()
                        enum_name_stack.pop()
                    continue
                
                if msg_stack and msg_stack[-1] == "ENUM_BLOCK":
                    m_val = re.match(r"(\w+)\s*=\s*(-?\d+);", line)
                    if m_val:
                        const_name = m_val.group(1)
                        const_val  = int(m_val.group(2))
                        # Store by short name (may collide across messages)
                        enums[const_name] = const_val
                        # Build all qualified paths: innermost to outermost message
                        # e.g. stack=["M25","M26",ENUM_BLOCK], enum_name="E1"
                        # → "E1_CONST_4" → 110
                        # → "M26::E1_CONST_4" → 110
                        # → "M25::M26::E1_CONST_4" → 110
                        enums_qualified[const_name] = const_val
                        # Collect enclosing message names (skip ENUM_BLOCK entries)
                        msg_context = [s for s in msg_stack if s != "ENUM_BLOCK"]
                        for i in range(len(msg_context)):
                            prefix = "::".join(msg_context[i:]) + "::"
                            enums_qualified[prefix + const_name] = const_val
                    continue
                
                if msg_stack and msg_stack[-1] != "ENUM_BLOCK":
                    if syntax == "proto2":
                        m_field = re.match(r"^(optional|required|repeated)\s+([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)
                    else:
                        m_field = re.match(r"^(?:(optional|required|repeated)\s+)?([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)

                    if m_field:
                        _qual, typ, name, num = m_field.groups()
                        typ = typ.split('.')[-1]
                        messages[msg_stack[-1]].append((_qual, typ, name.lower(), int(num)))
        return messages, enums_qualified
    except FileNotFoundError:
        logging.error(f"Failed to read proto file: {proto_path}")
        sys.exit(1)

def gen_header_preamble():
    return dedent(r'''
    #pragma once
    #include <vector>
    #include <unordered_map>
    #include <string>
    #include "workload.h"
    // Signal to runtime_inc_parser.h that resolve_enum() is available here
    #define RESOLVE_ENUM_AVAILABLE 1
    ''')

def generate(proto_file, syntax):
    msgs, enums = parse_proto(proto_file, syntax)
    known = set(msgs.keys())
    
    dependency_graph = {m: set() for m in known}
    for m_name, fields in msgs.items():
        for _, ftype, _, _ in fields:
            if ftype in known:
                dependency_graph[m_name].add(ftype)

    sorted_msg_names = []
    visited = set()
    visiting = set()

    def visit(n):
        if n in visited: return
        if n in visiting: return
        visiting.add(n)
        for dep in dependency_graph[n]: visit(dep)
        visiting.remove(n)
        visited.add(n)
        sorted_msg_names.append(n)

    for m in known: visit(m)

    out = [gen_header_preamble()]
    
    # Forward declarations
    for name in sorted_msg_names:
        out.append(f"void build_table_{name}(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = \"\");")
    out.append("")
    
    # Enum Resolver - uses fully-qualified names for correct disambiguation
    out.append("inline std::string resolve_enum(const std::string& val_str) {")
    out.append("    static const std::unordered_map<std::string, std::string> enum_map = {")
    for e_name, e_val in enums.items():
        # escape backslashes not needed, but escape quotes
        escaped = e_name.replace('"', '\\"')
        out.append(f"        {{\"{escaped}\", \"{e_val}\"}},")
    out.append("    };")
    # 1) Try exact full match (e.g. "M25::M26::E1_CONST_4")
    out.append("    auto it = enum_map.find(val_str);")
    out.append("    if (it != enum_map.end()) return it->second;")
    # 2) Try stripping outermost scope one level at a time
    out.append("    std::string key = val_str;")
    out.append("    while (true) {")
    out.append("        size_t pos = key.find(\"::\");")
    out.append("        if (pos == std::string::npos) break;")
    out.append("        key = key.substr(pos + 2);")
    out.append("        auto it2 = enum_map.find(key);")
    out.append("        if (it2 != enum_map.end()) return it2->second;")
    out.append("    }")
    out.append("    return val_str;  // not an enum constant, return as-is")
    out.append("}\n")

    for msg_name in sorted_msg_names:
        out.append(f"inline void build_table_{msg_name}(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {{")
        fields = msgs[msg_name]
        for qual, typ, name, fnum in fields:
            is_submsg = (typ in known)
            is_rep = (qual == "repeated")
            
            if is_submsg:
                if is_rep:
                    pass # Not supported yet
                else:
                    out.append(f"    table.push_back({{0, FPGA_Friendly_{msg_name}::header_start_{name}, FT_SUBMSG_START, 1, prefix + \"{name}\"}});")
                    out.append(f"    build_table_{typ}(table, base_offset + OFFSET_OF(RawData_{msg_name}, {name}), prefix + \"{name}.\");")
                    out.append(f"    table.push_back({{0, FPGA_Friendly_{msg_name}::header_end_{name}, FT_SUBMSG_END, 1, prefix + \"{name}\"}});")
            else:
                cpp_type, ft_type = ("int32_t", "FT_INT32")
                if typ in TYPE_MAP: cpp_type, ft_type = TYPE_MAP[typ]
                elif typ.startswith("E"): cpp_type, ft_type = (f"RawData_{msg_name}::{typ}", "FT_INT32") # Enum
                else: ft_type = "FT_INT32" # Fallback
                
                if is_rep:
                    if typ in ["string", "bytes"]:
                        rep_ft = "FT_REPEATED_STRING" if typ == "string" else "FT_REPEATED_BYTES"
                        out.append(f"    table.push_back({{base_offset + OFFSET_OF(RawData_{msg_name}, {name}), FPGA_Friendly_{msg_name}::header_for_{name}, {rep_ft}, 1, prefix + \"{name}\"}});")
                    elif typ in PACKED_TYPE_MAP:
                        # repeated primitive → packed encoding
                        # header_packed_start carries the packed wire-type flag (bit26)
                        # count field is 0 → runtime_populate reads vector size dynamically
                        packed_ft = PACKED_TYPE_MAP[typ]
                        out.append(f"    table.push_back({{base_offset + OFFSET_OF(RawData_{msg_name}, {name}), FPGA_Friendly_{msg_name}::header_packed_start_{name}, {packed_ft}, 0, prefix + \"{name}\"}});")
                    elif typ.startswith("E") or typ not in known:
                        # repeated enum → packed varint (same wire format as repeated int32)
                        out.append(f"    table.push_back({{base_offset + OFFSET_OF(RawData_{msg_name}, {name}), FPGA_Friendly_{msg_name}::header_packed_start_{name}, FT_ENUM_PACKED, 0, prefix + \"{name}\"}});")
                    else:
                        out.append(f"    // repeated submsg type '{typ}' not yet supported in table")

                else:
                    out.append(f"    table.push_back({{base_offset + OFFSET_OF(RawData_{msg_name}, {name}), FPGA_Friendly_{msg_name}::header_for_{name}, {ft_type}, 1, prefix + \"{name}\"}});")
        out.append("}")
        out.append("")
    out.append("")
    out.append("template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);")
    out.append("")
    for msg_name in sorted_msg_names:
        out.append(f"template <> inline void build_table_generic<RawData_{msg_name}>(std::vector<FieldEntry>& table) {{")
        out.append(f"    build_table_{msg_name}(table, 0, \"\");")
        out.append("}")
        out.append("")
    
    return '\n'.join(out)

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument("-i", "--input", required=True)
    parser.add_argument("--syntax", choices=["proto2", "proto3"], default="proto3")
    args = parser.parse_args()
    print(generate(args.input, args.syntax))
