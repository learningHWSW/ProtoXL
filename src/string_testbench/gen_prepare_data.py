import re
import random
import string

# Configuration
proto_file = "product.proto"
output_header = "benchmark_data.h"
num_records = 1  # Number of records to benchmark (usually 1)

# Value range settings for numeric types
type_ranges = {
    "uint64": (0, 2**30 - 1), "int64": (-2**30, 2**30 - 1),
    "uint32": (0, 2**30 - 1), "int32": (-2**30, 2**30 - 1),
    "bool": (0, 1),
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
    fields = re.findall(r"optional\s+(\w+)\s+(\w+)\s*=\s*(\d+);", content)

    # 2. Generate C++ Header
    lines = []
    lines.append("#pragma once")
    lines.append("#include <string>")
    lines.append("#include <vector>")
    lines.append("#include <cstdint>")
    lines.append("")

    # 2-1. Define Raw Data structure (For Host Memory)
    lines.append(f"struct RawData_{msg_name} {{")
    for ftype, fname, _ in fields:
        if ftype in ["string", "bytes"]:
            lines.append(f"    std::string {fname};")
        else:
            cpp_type = "int64_t" # Default to int64 for simplicity
            if "uint" in ftype: cpp_type = "uint64_t"
            elif "bool" in ftype: cpp_type = "bool"
            lines.append(f"    {cpp_type} {fname};")
    lines.append("};")
    lines.append("")

    # 2-2. Data generation function (Returns hardcoded data)
    lines.append(f"inline RawData_{msg_name} prepare_benchmark_data() {{")
    lines.append(f"    RawData_{msg_name} data;")
    
    # Generate random data and insert into C++ code
    for ftype, fname, _ in fields:
        if ftype in ["string", "bytes"]:
            length = random.randint(1, 10000) 
            s = ''.join(random.choices(string.ascii_letters, k=length))
            # C++ String Literal Escaping
            s_escaped = s.replace('\\', '\\\\').replace('"', '\\"')
            lines.append(f'    data.{fname} = "{s_escaped}";')
        else:
            val = 0
            if ftype in type_ranges:
                lo, hi = type_ranges[ftype]
                val = random.randint(lo, hi)
            lines.append(f"    data.{fname} = {val};")
            
    lines.append("    return data;")
    lines.append("}")
    
    with open(output_header, "w") as f:
        f.write("\n".join(lines))
    print(f"Generated {output_header} (Static Data)")

if __name__ == "__main__":
    generate()
