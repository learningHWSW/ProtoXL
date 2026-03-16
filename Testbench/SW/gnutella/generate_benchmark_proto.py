import os
import argparse

def generate_proto_file(syntax):
    output_filename = 'benchmark.proto'
    num_messages = 32  # M1 ~ M32

    print(f"Generating {output_filename} with syntax {syntax}...")

    with open(output_filename, 'w', encoding='utf-8') as out:
        out.write(f'syntax = "{syntax}";\n\n')
        out.write('package Gnutellabench;\n\n')

        for i in range(1, num_messages + 1):
            out.write(f'message M{i} {{\n')
            out.write(f'  repeated uint32 FromNodeId = 1;\n')
            out.write(f'  repeated uint32 ToNodeId   = 2;\n')
            out.write('}\n\n')

    print(f"Done! '{output_filename}' has been created with M1 to M{num_messages}.")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Generate benchmark.proto")
    parser.add_argument('--syntax', type=str, choices=['proto2', 'proto3'], default='proto2',
                        help='Choose protobuf syntax version')
    args = parser.parse_args()
    
    generate_proto_file(args.syntax)