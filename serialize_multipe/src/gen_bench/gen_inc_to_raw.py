#!/usr/bin/env python3
import re
import sys
import os
import time

def parse_benchmark_inc_fast(inc_file, output_file):
    if not os.path.exists(inc_file):
        print(f"Error: {inc_file} not found.")
        sys.exit(1)

    print(f"Reading {inc_file}...")
    with open(inc_file, 'r') as f:
        raw_lines = f.readlines() 

    out_lines = []
    out_lines.append("#pragma once")
    out_lines.append('#include "benchmark_data.h"')
    out_lines.append("")

    # -------------------------------------------------------------------------
    # Robust Regex Patterns (Allow spaces everywhere)
    # -------------------------------------------------------------------------
    # 1. Function Start
    re_func = re.compile(r'int\s+(M\d+)_(Set|Create)_F(\d+)\s*\(\s*[\w:]+\*\s+(\w+)')
    
    # 2. Mutable Pointer Assignment: var = base -> mutable_field (
    #    [FIX] Allow spaces around '->' and '=' and '('
    re_mut = re.compile(r'(\w+)\s*=\s*(\w+)\s*->\s*mutable_(\w+)\s*\(')
    
    # 3. Setter Call: base -> set_field ( val );
    #    [FIX] DOTALL + Robust spaces
    re_set = re.compile(r'(\w+)\s*->\s*set_(\w+)\s*\((.*)\)\s*;', re.DOTALL)
    
    # 4. Add (Primitive): base -> add_field ( val );
    re_add = re.compile(r'(\w+)\s*->\s*add_(\w+)\s*\((.*)\)\s*;', re.DOTALL)

    # 5. Add (Message): var = base -> add_field (
    re_add_msg = re.compile(r'(\w+)\s*=\s*(\w+)\s*->\s*add_(\w+)')

    var_map = {}
    inside_function = False
    
    # [CORE FIX] Statement Buffer for Multi-line Parsing
    statement_buffer = ""
    current_func_lines = []

    # Helper: Sort fields by ID (e.g., dst.f13.f1 -> (13, 1))
    def get_sort_key(line):
        # Extract field numbers. e.g. "dst.f13.f2" -> [13, 2]
        matches = re.findall(r'\.f(\d+)', line)
        if not matches: return ()
        return tuple(map(int, matches))

    print(f"Processing {len(raw_lines)} lines...")

    for line in raw_lines:
        # 1. Remove comments (//) and strip whitespace
        #    We split by // but keep the part before it.
        clean_line = line.split("//")[0].strip()
        if not clean_line: continue
        
        # 2. Check Function Start
        if clean_line.startswith("int M") and "(" in clean_line:
            m = re_func.search(clean_line)
            if m:
                m_type, f_kind, scen, root = m.groups()
                func_name = f"Load_{m_type}_{f_kind}_F{scen}"
                out_lines.append(f"// Generated from {m_type}_{f_kind}_F{scen}")
                out_lines.append(f"inline void {func_name}(RawData_{m_type}& dst) {{")
                var_map = {root: "dst"}
                inside_function = True
                current_func_lines = []
                statement_buffer = ""
            continue

        if not inside_function: continue

        # 3. Check Function End
        if clean_line == "}" or clean_line == "return 0;":
            if clean_line == "}":
                # Sort collected lines by Field ID before output
                current_func_lines.sort(key=get_sort_key)
                out_lines.extend(current_func_lines)
                out_lines.append("}")
                out_lines.append("")
                inside_function = False
            continue

        # 4. Accumulate Buffer (add space to safely merge lines)
        statement_buffer += clean_line + " "
        
        # Only process if statement ends with ';'
        if not clean_line.endswith(";"):
            continue

        # Process complete statement
        curr_stmt = statement_buffer.strip()
        statement_buffer = "" # Reset buffer

        # --- Parsing Logic ---

        # Setters
        if "->set_" in curr_stmt:
            m = re_set.search(curr_stmt)
            if m:
                base, field, val = m.groups()
                # Clean up value (remove C++ string concatenation quotes)
                # Handles: "Str" "ing" -> "String"
                val = val.strip()
                val = val.replace('" "', '').replace('"\n"', '').replace('"\r\n"', '')
                val = re.sub(r'(?:M\d+::)*M(\d+)::', r'RawData_M\1::', val)
                
                if base in var_map:
                    # DEBUG: Check if we are parsing M36 long string
                    if "Rpmtiq" in val:
                        print(f"[DEBUG] Found long string for {field} in {base}")

                    current_func_lines.append(f"    {var_map[base]}.{field} = {val};")
            continue

        # Add (Repeated)
        if "->add_" in curr_stmt:
            if "=" in curr_stmt:
                m = re_add_msg.search(curr_stmt)
                if m:
                    new_var, base, field = m.groups()
                    if base in var_map:
                        current_func_lines.append(f"    {var_map[base]}.{field}.emplace_back();")
                        var_map[new_var] = f"{var_map[base]}.{field}.back()"
            else:
                m = re_add.search(curr_stmt)
                if m:
                    base, field, val = m.groups()
                    val = val.strip().replace('" "', '')
                    val = re.sub(r'(?:M\d+::)*M(\d+)::', r'RawData_M\1::', val)
                    if base in var_map:
                        current_func_lines.append(f"    {var_map[base]}.{field}.push_back({val});")
            continue

        # Mutable
        if "->mutable_" in curr_stmt:
            m = re_mut.search(curr_stmt)
            if m:
                new_var, base, field = m.groups()
                if base in var_map:
                    var_map[new_var] = f"{var_map[base]}.{field}"
            continue

    print(f"Writing output to {output_file}...")
    with open(output_file, 'w') as f:
        f.write("\n".join(out_lines))
    print("Done.")

if __name__ == "__main__":
    parse_benchmark_inc_fast("benchmark.inc", "scenario_loader.h")