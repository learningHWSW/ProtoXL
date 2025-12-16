import re
import random
import string

# Configuration
proto_file = "product.proto"
output_header = "benchmark_data.h"

# 1. C++ Type Mapping
TYPE_MAP = {
    "int32": "int32_t", "sint32": "int32_t", "sfixed32": "int32_t",
    "int64": "int64_t", "sint64": "int64_t", "sfixed64": "int64_t",
    "uint32": "uint32_t", "fixed32": "uint32_t",
    "uint64": "uint64_t", "fixed64": "uint64_t",
    "bool": "bool",
    "float": "float",
    "double": "double",
    "string": "std::string",
    "bytes": "std::string"
}

# 2. Value Range Configuration (Add types here to control ranges)
type_ranges = {
    # Signed 32-bit
    "int32":    (-2**31, 2**31 - 1),
    "sint32":   (-2**31, 2**31 - 1),
    "sfixed32": (-2**31, 2**31 - 1),

    # Unsigned 32-bit
    "uint32":   (0, 2**32 - 1),
    "fixed32":  (0, 2**32 - 1),

    # Signed 64-bit
    "int64":    (-2**31, 2**31 - 1), 
    "sint64":   (-2**31, 2**31 - 1),
    "sfixed64": (-2**31, 2**31 - 1),

    # Unsigned 64-bit
    "uint64":   (0, 2**48), 
    "fixed64":  (0, 2**48),

    # Floating Point
    "float":    (0.0, 1000.0),
    "double":   (0.0, 100000.0),

    # Boolean
    "bool":     (0, 1)
}

def generate():
    # 1. Parse Proto file
    try:
        with open(proto_file, "r") as f:
            content = f.read()
    except FileNotFoundError:
        print(f"Error: {proto_file} not found.")
        return

    msg_match = re.search(r"message\s+(\w+)", content)
    msg_name = msg_match.group(1) if msg_match else "Product"
    
    fields = re.findall(r"(optional|required|repeated)\s+(\w+)\s+(\w+)\s*=\s*(\d+);", content)

    # 2. Generate C++ Header
    lines = []
    lines.append("#pragma once")
    lines.append("#include <string>")
    lines.append("#include <vector>")
    lines.append("#include <cstdint>")
    lines.append("#include <iostream>")
    lines.append("")

    # ---------------------------------------------------------
    # 2-1. Raw Data Structure Definition
    # ---------------------------------------------------------
    lines.append(f"struct RawData_{msg_name} {{")
    for _, ftype, fname, _ in fields:
        cpp_type = TYPE_MAP.get(ftype, "int64_t")
        lines.append(f"    {cpp_type} {fname};")
    lines.append("};")
    lines.append("")

    # ---------------------------------------------------------
    # 2-2. Data Generation Function
    # ---------------------------------------------------------
    lines.append(f"inline RawData_{msg_name} prepare_benchmark_data() {{")
    lines.append(f"    RawData_{msg_name} data;")
    lines.append("")

    for _, ftype, fname, _ in fields:
        # A. Strings
        if ftype in ["string", "bytes"]:
            length = random.randint(10, 50) 
            s = ''.join(random.choices(string.ascii_letters + string.digits, k=length))
            s_escaped = s.replace('\\', '\\\\').replace('"', '\\"')
            lines.append(f'    data.{fname} = "{s_escaped}";')

        # B. Numeric Types
        elif ftype in type_ranges:
            low, high = type_ranges[ftype]

            # B-1. Floating Point
            if ftype == "float":
                val = random.uniform(low, high)
                lines.append(f"    data.{fname} = {val:.4f};") # Removed 'f' suffix
            elif ftype == "double":
                val = random.uniform(low, high)
                lines.append(f"    data.{fname} = {val:.8f};")

            # B-2. Boolean
            elif ftype == "bool":
                val = random.choice([True, False])
                str_val = "true" if val else "false"
                lines.append(f"    data.{fname} = {str_val};")

            # B-3. Integers (No Suffixes)
            else:
                val = random.randint(int(low), int(high))
                # Simply append the value without suffix logic
                lines.append(f"    data.{fname} = {val};")

        # Fallback
        else:
            lines.append(f"    // Warning: Type '{ftype}' not in type_ranges, set to 0")
            lines.append(f"    data.{fname} = 0;")

    lines.append("")
    lines.append("    return data;")
    lines.append("}")
    
    with open(output_header, "w") as f:
        f.write("\n".join(lines))
    print(f"Generated {output_header} without C++ suffixes")

if __name__ == "__main__":
    generate()