import random

"""
Supported field types:
- varint types: int32, int64, uint32, uint64, bool, enum
- length-delimited: string, bytes, submessage
"""

"""
field_types = [
    "int32", "int64", "uint32", "uint64", "bool",
    "string", "bytes",
    "fixed32", "fixed64",
    "Enum",       
    "SubMessage"  
]
"""

field_types = [
    "SubMessage"
]


def generate_proto(num_messages=1, num_fields=10, package="example"):
    proto = []
    proto.append('syntax = "proto2";\n')
    proto.append(f'package {package};\n\n')

    # 1. Define Enum
    proto.append("enum Enum {\n  A = 0;\n  B = 1;\n  C = 2;\n}\n\n")

    # 2. Define SubMessage
    proto.append("message SubMessage {\n")
    proto.append("  optional int32 sub_id = 1;\n")
    proto.append("  optional string sub_name = 2;\n")
    proto.append("}\n\n")

    for mi in range(1, num_messages + 1):
        proto.append(f"message Product {{\n")
        field_count = 0
        fi = 1
        while field_count < num_fields:
            if 19000 <= fi <= 19999:
                fi = 20000
                continue

            ftype = random.choice(field_types)
            
            # Use 'repeated' randomly or fixed
            qualifier = "repeated" # or random.choice(["optional", "repeated"])

            proto.append(f"  {qualifier} {ftype} f{fi} = {fi};\n")
            
            fi += 1
            field_count += 1

        proto.append("}\n\n")

    return "".join(proto)


if __name__ == "__main__":
    result = generate_proto(num_messages=1, num_fields=1, package="example")
    with open("product.proto", "w") as f:
        f.write(result)
    print("Generated product.proto with Enum and SubMessage support")
