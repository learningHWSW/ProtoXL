import random

"""
varint_types = [
    "int32", "int64",
    "uint32", "uint64",
    "sint32", "sint64",
    "bool", "Enum"
]
"""
varint_types = [
    "int32", "int64",
    "uint32", "uint64",
    "bool"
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
            # 19000~19999는 건너뜀
            if 19000 <= fi <= 19999:
                fi = 20000
                continue

            ftype = random.choice(varint_types)
            proto.append(f"  optional {ftype} f{fi} = {fi};\n")

            fi += 1
            field_count += 1

        proto.append("}\n\n")

    return "".join(proto)


if __name__ == "__main__":
    result = generate_proto(num_messages=1, num_fields=64000, package="example")
    with open("product.proto", "w") as f:
        f.write(result)
    print("generate .proto files (skip 19000~19999)")

