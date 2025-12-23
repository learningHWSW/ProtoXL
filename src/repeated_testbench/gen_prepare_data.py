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

# 2. Value Range Configuration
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
    "bool":     (0, 1)
}

def generate_value_code(ftype, fname, is_vector=False):
    """Generates a single value assignment string."""
    val_str = ""
    
    # A. Strings
    if ftype in ["string", "bytes"]:
        length = random.randint(5, 20)  # Short strings for benchmark
        s = ''.join(random.choices(string.ascii_letters + string.digits, k=length))
        val_str = f'"{s}"'

    # B. Numeric Types
    elif ftype in type_ranges:
        low, high = type_ranges[ftype]
        if ftype == "float":
            val = random.uniform(low, high)
            val_str = f"{val:.4f}"
        elif ftype == "double":
            val = random.uniform(low, high)
            val_str = f"{val:.8f}"
        elif ftype == "bool":
            val = random.choice([True, False])
            val_str = "true" if val else "false"
        else:
            val = random.randint(int(low), int(high))
            val_str = f"{val}"
    else:
        val_str = "0"

    # Assign to vector or scalar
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

    msg_match = re.search(r"message\s+(\w+)", content)
    msg_name = msg_match.group(1) if msg_match else "Product"
    
    # Regex Update: Capture qualifier (repeated/optional/required)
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
    for qual, ftype, fname, _ in fields:
        cpp_type = TYPE_MAP.get(ftype, "int64_t")
        if qual == "repeated":
            lines.append(f"    std::vector<{cpp_type}> {fname};")
        else:
            lines.append(f"    {cpp_type} {fname};")
    lines.append("};")
    lines.append("")

    # ---------------------------------------------------------
    # 2-2. Data Generation Function
    # ---------------------------------------------------------
    lines.append(f"inline RawData_{msg_name} prepare_benchmark_data() {{")
    lines.append(f"    RawData_{msg_name} data;")
    lines.append("")

    for qual, ftype, fname, _ in fields:
        if qual == "repeated":
            # Generate 1 to 5 items for repeated fields
            count = random.randint(1, 5)
            lines.append(f"    // Repeated {fname} ({count} items)")
            for _ in range(count):
                lines.append(generate_value_code(ftype, fname, is_vector=True))
            lines.append("")
        else:
            lines.append(generate_value_code(ftype, fname, is_vector=False))

    lines.append("")
    lines.append("    return data;")
    lines.append("}")
    
    with open(output_header, "w") as f:
        f.write("\n".join(lines))
    print(f"Generated {output_header} with repeated support")

if __name__ == "__main__":
    generate()