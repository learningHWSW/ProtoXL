import re
import random
import string

# numeric type value ranges
type_ranges = {
    "uint64": (0, 2**30 - 1),
    "int64": (-2**30, 2**30 - 1),
    "uint32": (0, 2**30 - 1),
    "int32": (-2**30, 2**30 - 1),
    "bool": (0, 1),
}

proto_file = "product.proto"

with open(proto_file, "r") as f:
    content = f.read()

msg_match = re.search(r"message\s+(\w+)", content)
msg_name = msg_match.group(1) if msg_match else "Product"

# capture type, name, number
field_pattern = re.compile(r"optional\s+(\w+)\s+(\w+)\s*=\s*(\d+);")
fields = field_pattern.findall(content)

print('#include "fpga_wrappers.h"')
print(f"void init_product(FPGA_Friendly_{msg_name} &product) {{")

for ftype, fname, fnum in fields:
    if ftype in type_ranges:
        lo, hi = type_ranges[ftype]
        value = random.randint(lo, hi)
        print(f"    product.set_{fname}({value});")

    elif ftype == "string" or ftype == "bytes":
        length = random.randint(1, 100000)
        s = ''.join(random.choices(string.ascii_letters, k=length))
        # C++ string literal escaping
        s_escaped = s.replace('"', '\\"')
        print(f'    product.set_{fname}("{s_escaped}");')

    else:
        # fallback for unsupported types
        print(f"    // Unsupported type {ftype}, skipping {fname}")

print("}")
