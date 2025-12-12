import re

proto_file = "product.proto"
output_header = "benchmark_runner.h"

def generate():
    try:
        with open(proto_file, "r") as f:
            content = f.read()
    except FileNotFoundError:
        print(f"Error: {proto_file} not found.")
        return

    msg_match = re.search(r"message\s+(\w+)", content)
    msg_name = msg_match.group(1) if msg_match else "Product"
    fields = re.findall(r"optional\s+(\w+)\s+(\w+)\s*=\s*(\d+);", content)

    lines = []
    lines.append("#pragma once")
    lines.append('#include "fpga_wrappers.h"')
    lines.append('#include "benchmark_data.h"')
    lines.append("")
    
    # Set Data Function (Fast Pass)
    # Takes Wrapper (Destination) and RawData (Source) as arguments
    lines.append(f"inline void run_setters(FPGA_Friendly_{msg_name}& wrapper, const RawData_{msg_name}& raw) {{")
    
    for ftype, fname, _ in fields:
        if ftype in ["string", "bytes"]:
            # The API from gen_wrapper.py matches: set_field(const char* ptr, size_t len)
            lines.append(f"    wrapper.set_{fname}(raw.{fname}.data(), raw.{fname}.size());")
        else:
            # Numeric types
            lines.append(f"    wrapper.set_{fname}(raw.{fname});")
            
    lines.append("}")

    with open(output_header, "w") as f:
        f.write("\n".join(lines))
    print(f"Generated {output_header} (Setter Logic)")

if __name__ == "__main__":
    generate()
