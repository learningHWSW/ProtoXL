import random

"""
Supported field types:
- varint types: int32, int64, uint32, uint64, bool
- length-delimited: string, bytes
"""
"""
field_types = [
    "int32", "int64",
    "uint32", "uint64",
    "bool",
    "string",
    "bytes",
    "fixed32",
    "fixed64",
]
"""

field_types = [
"string",
]



def generate_proto(num_messages=1, num_fields=10, package="example"):
    proto = []
    proto.append('syntax = "proto2";\n')
    proto.append(f'package {package};\n\n')

    proto.append("enum Enum {\n  A = 0;\n  B = 1;\n}\n\n")

    for mi in range(1, num_messages + 1):
        proto.append(f"message Product {{\n")
        field_count = 0
        fi = 1
        while field_count < num_fields:
            if 19000 <= fi <= 19999:
                fi = 20000
                continue

            ftype = random.choice(field_types)

            """proto.append(f"  optional {ftype} f{fi} = {fi};\n")"""
            proto.append(f"  repeated {ftype} f{fi} = {fi};\n")
            
            fi += 1
            field_count += 1

        proto.append("}\n\n")

    return "".join(proto)


if __name__ == "__main__":
    result = generate_proto(num_messages=1, num_fields=10, package="example")
    with open("product.proto", "w") as f:
        f.write(result)
    print("Generated product.proto (includes string/bytes, skips 19000~19999)")
