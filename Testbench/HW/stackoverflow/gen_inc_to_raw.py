#!/usr/bin/env python3
import re
import sys
import os

# -----------------------------------------------------------------------------
# Fast String Parsing (Preserves Scopes & Fixes Returns & Ignores Raw Strings)
# -----------------------------------------------------------------------------
def parse_benchmark_inc_fast(inc_file):
    if not os.path.exists(inc_file):
        print(f"Error: {inc_file} not found.")
        sys.exit(1)

    print(f"Reading {inc_file}...")
    
    try:
        with open(inc_file, 'r', encoding='utf-8', errors='ignore') as f:
            lines = f.readlines()
    except Exception as e:
        print(f"Error reading file: {e}")
        sys.exit(1)

    out_lines = []
    
    # [Header]
    out_lines.append("#pragma once")
    out_lines.append('#include "benchmark_data.h"')
    out_lines.append('#include <vector>')
    out_lines.append('#include <string>')
    out_lines.append('#include <omp.h>')
    out_lines.append("")

    current_func = None
    found_tasks = []
    brace_depth = 0  
    in_raw_string = False
    
    re_func_start = re.compile(r'int\s+(\w+)_(Set)_F(\d+)\s*\(\s*[\w:]+\*\s+(\w+)')
    
    print("Parsing lines...")
    
    for line in lines:
        in_raw_string_before = in_raw_string
        
        # Create parse_line to ignore contents inside Raw Strings
        # Replaces raw string contents with spaces to keep string indices perfectly matched.
        parse_line_chars = []
        i = 0
        while i < len(line):
            if not in_raw_string:
                if line[i:i+10] == 'R"RAW_STR(':
                    in_raw_string = True
                    parse_line_chars.append('R"RAW_STR(')
                    i += 10
                else:
                    parse_line_chars.append(line[i])
                    i += 1
            else:
                if line[i:i+9] == ')RAW_STR"':
                    in_raw_string = False
                    parse_line_chars.append(')RAW_STR"')
                    i += 9
                else:
                    parse_line_chars.append(' ') # Keep same length for index mapping
                    i += 1
                    
        parse_line = "".join(parse_line_chars)
        
        # Count braces only after Raw String contents are blanked out
        code_part = parse_line.split("//")[0]
        open_braces = code_part.count('{')
        close_braces = code_part.count('}')
        
        if current_func:
            brace_depth += (open_braces - close_braces)
            
        # 1. Detect Function Start
        if not current_func and parse_line.lstrip().startswith("int ") and "_Set_F" in parse_line:
            m = re_func_start.search(parse_line)
            if m:
                msg_name = m.group(1) 
                func_name = f"Load_{msg_name}_Set_F{m.group(3)}"
                
                out_lines.append(f"// Generated from {msg_name}_Set_F{m.group(3)}")
                out_lines.append(f"inline void {func_name}(RawData_{msg_name}& dst) {{")
                
                current_func = func_name
                brace_depth = 1 
                
                found_tasks.append({
                    'msg_name': msg_name,
                    'func_name': func_name,
                    'instance_name': f"data_{msg_name}_Set_F{m.group(3)}"
                })
            continue

        # 2. Detect Function End
        if current_func and brace_depth <= 0:
            out_lines.append("}")
            out_lines.append("")
            current_func = None
            brace_depth = 0
            continue

        # Ignore all code outside _Set_F functions (prevents insertion of Protobuf functions)
        if not current_func: continue

        # Skip empty lines and comments (preserve inside Raw Strings)
        if not in_raw_string_before and not in_raw_string:
            line_stripped = parse_line.strip()
            if not line_stripped or line_stripped.startswith("//"): 
                continue

        # 3. Detect Mutable: auto* v = msg->mutable_field();
        idx_mut = parse_line.find("->mutable_")
        if idx_mut != -1:
            eq_idx = parse_line.find("=")
            if eq_idx != -1:
                lhs_part = parse_line[:eq_idx].strip()
                var_name = lhs_part.split()[-1].replace("*", "")
                
                start_field = idx_mut + 10 
                end_field = parse_line.find("(", start_field)
                field_name = parse_line[start_field:end_field]
                
                parent_part = parse_line[eq_idx+1:idx_mut].strip()
                parent_obj = "dst" if parent_part == "message" else parent_part
                
                out_lines.append(f"    auto& {var_name} = {parent_obj}.{field_name};")
            continue

        # 4. Detect Adder: msg->add_field(val);
        idx_add = parse_line.find("->add_")
        if idx_add != -1:
            if "auto*" in parse_line or "auto *" in parse_line or "*" in parse_line.split("=")[0]:
                eq_idx = parse_line.find("=")
                lhs = parse_line[:eq_idx].strip()
                new_var = lhs.split()[-1].replace("*", "").strip()
                
                start_field = idx_add + 6
                end_field = parse_line.find("(", start_field)
                field_name = parse_line[start_field:end_field]
                
                owner_ptr = parse_line[eq_idx+1:idx_add].strip()
                owner_obj = "dst" if owner_ptr == "message" else owner_ptr
                
                out_lines.append(f"    {owner_obj}.{field_name}.emplace_back();")
                out_lines.append(f"    auto& {new_var} = {owner_obj}.{field_name}.back();")
            else:
                end_paren = line.rfind(")") # Use original line for end parenthesis
                var_name = parse_line[:idx_add].strip()
                start_field = idx_add + 6
                end_field = parse_line.find("(", start_field)
                field_name = parse_line[start_field:end_field]
                
                # Retrieve value from original line
                val = line[end_field+1 : end_paren]
                
                if "::" in val and not val.startswith("RawData_") and "R\"RAW_STR" not in val:
                    val = re.sub(r'(?:\w+::)*(\w+)(::\w+)', r'RawData_\1\2', val)
                
                owner_obj = "dst" if var_name == "message" else var_name
                out_lines.append(f"    {owner_obj}.{field_name}.push_back({val});")
            continue

        # 5. Detect Setter: msg->set_field(val);
        idx_set = parse_line.find("->set_")
        if idx_set != -1:
            m = re.search(r'([\w]+)->set_(\w+)\(', parse_line)
            if m:
                owner = m.group(1)
                field = m.group(2)
                new_owner = "dst" if owner == "message" else owner
                
                # Replace safely into the original string
                mod_line = line[:m.start()] + f"{new_owner}.{field} = " + line[m.end():]
                
                is_single_line = not in_raw_string
                
                if is_single_line:
                    if mod_line.rstrip().endswith(");"):
                        mod_line = mod_line.rstrip()[:-2] + ";"
                    
                    val_match = re.search(r'=\s*([^;]+);', mod_line)
                    if val_match:
                        val = val_match.group(1).strip()
                        if "::" in val and not val.startswith("RawData_") and "R\"RAW_STR" not in val:
                            new_val = re.sub(r'(?:\w+::)*(\w+)(::\w+)', r'RawData_\1\2', val)
                            mod_line = mod_line.replace(val, new_val)
                            
                out_lines.append(mod_line.rstrip())
                continue

        # Handle multiline Raw strings (remove closing parenthesis on the last line)
        if in_raw_string_before and not in_raw_string:
            mod_line = line
            if mod_line.rstrip().endswith(");"):
                mod_line = mod_line.rstrip()[:-2] + ";"
            out_lines.append(mod_line.rstrip())
            continue
            
        if "return" in parse_line and not in_raw_string:
            mod_line = re.sub(r'return\s+\d+\s*;', 'return;', line)
            out_lines.append(mod_line.rstrip())
            continue

        out_lines.append(line.rstrip())

    # Safety close
    if current_func:
        out_lines.append("}")
        out_lines.append("")

    # -------------------------------------------------
    # Generate Loader Class
    # -------------------------------------------------
    out_lines.append("")
    out_lines.append("class ScenarioLoader {")
    out_lines.append("public:")
    for task in found_tasks:
        out_lines.append(f"    RawData_{task['msg_name']} {task['instance_name']};")
    out_lines.append("")
    out_lines.append("    using LoaderFunc = void (*)(void*);")
    for task in found_tasks:
        out_lines.append(f"    static void Wrapper_{task['func_name']}(void* ptr) {{")
        out_lines.append(f"        {task['func_name']}(*static_cast<RawData_{task['msg_name']}*>(ptr));")
        out_lines.append(f"    }}")

    out_lines.append("")
    out_lines.append("    void load_parallel() {")
    out_lines.append(f"        const int num_tasks = {len(found_tasks)};")
    if len(found_tasks) > 0:
        out_lines.append(f"        void* data_ptrs[{len(found_tasks)}];")
        out_lines.append(f"        LoaderFunc funcs[{len(found_tasks)}];")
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
    out_lines.append("    void* get_data_ptr(const std::string& name) {")
    for task in found_tasks:
        out_lines.append(f"        if (name == \"{task['msg_name']}\") return &{task['instance_name']};")
    out_lines.append("        return nullptr;")
    out_lines.append("    }")
    out_lines.append("};")

    with open("scenario_loader.h", 'w') as f:
        f.write("\n".join(out_lines))
    print("scenario_loader.h generated successfully.")

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python3 gen_inc_to_raw.py benchmark.inc")
    else:
        parse_benchmark_inc_fast(sys.argv[1])