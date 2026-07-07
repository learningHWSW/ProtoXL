import os

def generate_benchmark_proto():
    filename = "benchmark.proto"
    
    # 1. Define the header with English comments
    header = """syntax = "proto3";

package Tinystorybench;


"""

    with open(filename, "w") as f:
        f.write(header)
        
        # 2. Generate M1 ~ M32 messages

        for i in range(1, 33):
            f.write(f"\nmessage M{i} {{\n")
            f.write(f"  uint32 sequence_id = 1;\n")
            f.write(f"  repeated uint32 token_ids = 2;\n")
            f.write(f"}}\n")

    print(f"Successfully generated '{filename}'.")

if __name__ == "__main__":
    generate_benchmark_proto()
