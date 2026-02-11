import os

def generate_proto_file():
    output_filename = 'benchmark.proto'
    num_messages = 32  # M1 ~ M32

    print(f"Generating {output_filename}...")

    with open(output_filename, 'w', encoding='utf-8') as out:
        out.write('syntax = "proto2";\n\n')
        out.write('package Gnutellabench;\n\n')

        for i in range(1, num_messages + 1):
            out.write(f'message M{i} {{\n')
            out.write(f'  repeated uint32 FromNodeId = 1;\n')
            out.write(f'  repeated uint32 ToNodeId   = 2;\n')
            out.write('}\n\n')

    print(f"Done! '{output_filename}' has been created with M1 to M{num_messages}.")

if __name__ == "__main__":
    generate_proto_file()
