import re
import random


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


field_pattern = re.compile(r"optional\s+(\w+)\s+(\w+)\s*=\s*(\d+);")
fields = field_pattern.findall(content)



print('#include "fpga_wrappers.h"')
print(f"void init_product(FPGA_Friendly_{msg_name} &product) {{")




for ftype, fname, fnum in fields:
    if ftype not in type_ranges:
        ftype = "int64"  # fallback to int64
    lo, hi = type_ranges[ftype]
    value = random.randint(lo, hi)
    print(f"    product.set_{fname}({value});")



print("}")
