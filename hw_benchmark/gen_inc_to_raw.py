#!/usr/bin/env python3
import re
import sys
import os

# -----------------------------------------------------------------------------
# Parsing Logic with Brace Counting
# -----------------------------------------------------------------------------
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
    out_lines.append('#include <vector>')
    out_lines.append('#include <string>')
    out_lines.append('#include <omp.h>')
    out_lines.append("")

    # --- Regex Patterns ---
    # 1. Start of Function
    re_func_start = re.compile(r'int\s+(M\d+)_(Set)_F(\d+)\s*\(\s*[\w:]+\*\s+(\w+)')
    
    # 2. Add Repeated Message (Returns Pointer) [기존]
    #    ex) auto* r = message->add_rows();
    re_add_msg = re.compile(r'auto\*\s+(\w+)\s*=\s*(\w+)->add_(\w+)\(\);')

    # 3. Add Repeated Primitive (Void, Takes Value) [신규 추가!]
    #    ex) s->add_token_ids(22661);
    re_add_prim = re.compile(r'(\w+)->add_(\w+)\((.*)\);')
    
    # 4. Set Value
    #    ex) r->set_time_ns(12345ULL);
    re_set = re.compile(r'(\w+)->set_(\w+)\((.*)\);')

    # 5. Mutable (Nested Message)
    #    ex) auto* h = message->mutable_header();
    re_mutable = re.compile(r'auto\*\s+(\w+)\s*=\s*(\w+)->mutable_(\w+)\(\);')

    # --- State Variables ---
    var_map = {}
    inside_function = False
    brace_depth = 0
    found_tasks = []

    print(f"Processing {len(raw_lines)} lines...")

    for line in raw_lines:
        clean_line = line.split("//")[0].strip()
        if not clean_line: continue
        
        # [State 1] Outside of Function
        if not inside_function:
            m_start = re_func_start.search(clean_line)
            if m_start:
                m_type, f_kind, scen, root_var = m_start.groups()
                
                func_name = f"Load_{m_type}_{f_kind}_F{scen}"
                arg_type = f"RawData_{m_type}"
                instance_name = f"data_{m_type}_{f_kind}_F{scen}"
                
                found_tasks.append({
                    'func_name': func_name,
                    'arg_type': arg_type,
                    'instance_name': instance_name,
                    'msg_name': m_type 
                })

                out_lines.append(f"// Generated from {m_type}_{f_kind}_F{scen}")
                out_lines.append(f"inline void {func_name}({arg_type}& dst) {{")
                
                var_map = {root_var: "dst"}
                inside_function = True
                brace_depth = 0
                
                brace_depth += clean_line.count('{')
                brace_depth -= clean_line.count('}')
            continue

        # [State 2] Inside Function
        
        # 2-1. Check "Add Message" (auto* r = ...->add_rows())
        m_add_msg = re_add_msg.search(clean_line)
        if m_add_msg:
            new_var, parent_var, field = m_add_msg.groups()
            if parent_var in var_map:
                out_lines.append(f"    {var_map[parent_var]}.{field}.emplace_back();")
                var_map[new_var] = f"{var_map[parent_var]}.{field}.back()"
            
            brace_depth += clean_line.count('{')
            brace_depth -= clean_line.count('}')
            continue

        # 2-2. Check "Add Primitive" (s->add_token_ids(123)) [신규 로직]
        m_add_prim = re_add_prim.search(clean_line)
        if m_add_prim:
            var, field, val = m_add_prim.groups()
            val = val.strip()
            # 값 보정 (Enum 범위 지정 등)
            val = re.sub(r'(?:M\d+::)*M(\d+)::', r'RawData_M\1::', val)

            if var in var_map:
                # C++: s.token_ids.push_back(123);
                out_lines.append(f"    {var_map[var]}.{field}.push_back({val});")
            
            brace_depth += clean_line.count('{')
            brace_depth -= clean_line.count('}')
            continue

        # 2-3. Check "Set"
        m_set = re_set.search(clean_line)
        if m_set:
            var, field, val = m_set.groups()
            val = val.strip()
            val = re.sub(r'(?:M\d+::)*M(\d+)::', r'RawData_M\1::', val)
            
            if var in var_map:
                out_lines.append(f"    {var_map[var]}.{field} = {val};")
                
            brace_depth += clean_line.count('{')
            brace_depth -= clean_line.count('}')
            continue

        # 2-4. Check "Mutable"
        m_mut = re_mutable.search(clean_line)
        if m_mut:
            new_var, parent_var, field = m_mut.groups()
            if parent_var in var_map:
                var_map[new_var] = f"{var_map[parent_var]}.{field}"
            
            brace_depth += clean_line.count('{')
            brace_depth -= clean_line.count('}')
            continue
            
        # 2-5. Just Braces
        brace_depth += clean_line.count('{')
        brace_depth -= clean_line.count('}')
        
        # Check Function End
        if brace_depth <= 0:
            out_lines.append("}")
            out_lines.append("")
            inside_function = False
            var_map = {}

    # -------------------------------------------------------------------------
    # Generate ScenarioLoader Class
    # -------------------------------------------------------------------------
    print("Generating OpenMP ScenarioLoader...")
    
    out_lines.append("// ========================================================")
    out_lines.append("// Parallel Scenario Loader")
    out_lines.append("// ========================================================")
    
    # 1. Static Wrappers
    for task in found_tasks:
        wrapper_name = f"Wrapper_{task['func_name']}"
        out_lines.append(f"inline void {wrapper_name}(void* ptr) {{")
        out_lines.append(f"    {task['func_name']}(*({task['arg_type']}*)ptr);")
        out_lines.append(f"}}")
    out_lines.append("")

    # 2. Class Definition
    out_lines.append("class ScenarioLoader {")
    out_lines.append("public:")
    
    # Member Variables
    for task in found_tasks:
        out_lines.append(f"    {task['arg_type']} {task['instance_name']};")
    out_lines.append("")
    
    out_lines.append("    typedef void (*LoaderFunc)(void*);")
    out_lines.append("")
    
    # load_parallel()
    out_lines.append("    void load_parallel() {")
    out_lines.append(f"        const int num_tasks = {len(found_tasks)};")
    out_lines.append(f"        void* data_ptrs[{len(found_tasks)}];")
    out_lines.append(f"        LoaderFunc funcs[{len(found_tasks)}];")
    out_lines.append("")
    
    for idx, task in enumerate(found_tasks):
        out_lines.append(f"        data_ptrs[{idx}] = &{task['instance_name']};")
        out_lines.append(f"        funcs[{idx}] = &Wrapper_{task['func_name']};")
    out_lines.append("")
    
    out_lines.append("        #pragma omp parallel for schedule(guided)")
    out_lines.append("        for (int i = 0; i < num_tasks; ++i) {")
    out_lines.append("            funcs[i](data_ptrs[i]);")
    out_lines.append("        }")
    out_lines.append("    }")
    out_lines.append("")

    # get_data_ptr()
    out_lines.append("    // Helper to get raw data pointer by Message Name")
    out_lines.append("    void* get_data_ptr(const std::string& name) {")
    for task in found_tasks:
        out_lines.append(f"        if (name == \"{task['msg_name']}\") return &{task['instance_name']};")
    out_lines.append("        return nullptr;")
    out_lines.append("    }")

    out_lines.append("};")

    print(f"Writing output to {output_file}...")
    with open(output_file, 'w') as f:
        f.write("\n".join(out_lines))
    print("Done.")

if __name__ == "__main__":
    inc = sys.argv[1] if len(sys.argv) > 1 else "benchmark.inc"
    out = "scenario_loader.h"
    parse_benchmark_inc_fast(inc, out)
