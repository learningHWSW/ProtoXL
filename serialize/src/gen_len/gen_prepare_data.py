import re
import random
import string

# Configuration
proto_file = "product.proto"
output_header = "benchmark_data.h"

# 1. C++ Type Mapping (Basic)
TYPE_MAP = {
    "int32": "int32_t", "sint32": "int32_t", "sfixed32": "int32_t",
    "int64": "int64_t", "sint64": "int64_t", "sfixed64": "int64_t",
    "uint32": "uint32_t", "fixed32": "uint32_t",
    "uint64": "uint64_t", "fixed64": "uint64_t",
    "bool": "bool",
    "float": "float",
    "double": "double",
    "string": "std::string",
    "bytes": "std::string",
    "Enum": "int32_t" # Enum mapped to int32
}

# 2. Value Range
type_ranges = {
    "int32":    (-2**31, 2**31 - 1),
    "sint32":   (-2**31, 2**31 - 1),
    "sfixed32": (-2**31, 2**31 - 1),
    "uint32":   (0, 2**32 - 1),
    "fixed32":  (0, 2**32 - 1),
    "int64":    (-2**31, 2**31 - 1), 
    "sint64":   (-2**31, 2**31 - 1),
    "sfixed64": (-2**31, 2**31 - 1),
    "uint64":   (0, 2**48), 
    "fixed64":  (0, 2**48),
    "float":    (0.0, 1000.0),
    "double":   (0.0, 100000.0),
    "bool":     (0, 1) # Example Enum range
}



def parse_proto_messages(content):
    """
    Parses 'message Name { ... }' blocks. 
    Returns dict: {msg_name: [(qual, type, name, num), ...]}
    Also finds Enums (ignored here, assumed int).
    """
    msgs = {}
    current_msg = None
    
    lines = content.split('\n')
    for line in lines:
        line = line.strip()
        # Start Message
        m_start = re.match(r"message\s+(\w+)\s*\{", line)
        if m_start:
            current_msg = m_start.group(1)
            msgs[current_msg] = []
            continue
        
        # End Message
        if line == "}" and current_msg:
            current_msg = None
            continue
            
        # Field
        m_field = re.match(r"(optional|required|repeated)\s+(\w+)\s+(\w+)\s*=\s*(\d+);", line)
        if m_field and current_msg:
            msgs[current_msg].append(m_field.groups())
            
    return msgs

def generate_value_assignment(ftype, fname, is_vector, known_msgs):
    """Generates assignment code line(s)."""
    
    # 1. SubMessage (Nested)
    if ftype in known_msgs:
        # Recursive call logic handled by caller, here we just assign struct
        if is_vector:
            return f"    data.{fname}.push_back(prepare_{ftype}_data());"
        else:
            return f"    data.{fname} = prepare_{ftype}_data();"

    # 2. Basic Types
    val_str = "0"
    if ftype in ["string", "bytes"]:
        length = random.randint(5, 20)
        s = ''.join(random.choices(string.ascii_letters, k=length))
        val_str = f'"{s}"'
    elif ftype in type_ranges:
        low, high = type_ranges[ftype]
        if ftype == "float" or ftype == "double":
            val_str = f"{random.uniform(low, high):.4f}"
        elif ftype == "bool":
            val_str = "true" if random.choice([True,False]) else "false"
        else:
            val_str = f"{random.randint(int(low), int(high))}"
    
    if is_vector:
        return f"    data.{fname}.push_back({val_str});"
    else:
        return f"    data.{fname} = {val_str};"

def generate():
    try:
        with open(proto_file, "r") as f:
            content = f.read()
    except FileNotFoundError:
        print(f"Error: {proto_file} not found.")
        return

    msgs = parse_proto_messages(content)
    known_msgs = set(msgs.keys())
    
    lines = []
    lines.append("#pragma once")
    lines.append("#include <string>")
    lines.append("#include <vector>")
    lines.append("#include <cstdint>")
    lines.append("#include <iostream>")
    lines.append("")

    # Forward Declarations
    for m in msgs:
        lines.append(f"struct RawData_{m};")
    lines.append("")

    # Struct Definitions
    for m_name, fields in msgs.items():
        lines.append(f"struct RawData_{m_name} {{")
        for qual, ftype, fname, _ in fields:
            # Map Type
            if ftype in known_msgs:
                cpp_type = f"RawData_{ftype}"
            else:
                cpp_type = TYPE_MAP.get(ftype, "int32_t") # Fallback for Enum -> int32_t

            if qual == "repeated":
                lines.append(f"    std::vector<{cpp_type}> {fname};")
            else:
                lines.append(f"    {cpp_type} {fname};")
        lines.append("};")
        lines.append("")

    # Preparation Functions (Forward Decl)
    for m in msgs:
        lines.append(f"RawData_{m} prepare_{m}_data();")
    lines.append("")

    # Preparation Functions (Impl)
    for m_name, fields in msgs.items():
        lines.append(f"inline RawData_{m_name} prepare_{m_name}_data() {{")
        lines.append(f"    RawData_{m_name} data;")
        
        for qual, ftype, fname, _ in fields:
            count = 1
            if qual == "repeated":
                count = random.randint(2, 5) # Small count for nested test
            
            lines.append(f"    // Field: {fname} ({ftype})")
            for _ in range(count):
                lines.append(generate_value_assignment(ftype, fname, (qual=="repeated"), known_msgs))
        
        lines.append("    return data;")
        lines.append("}")
        lines.append("")

    with open(output_header, "w") as f:
        f.write("\n".join(lines))
    print(f"Generated {output_header} with Nested Structs")

if __name__ == "__main__":
    generate()