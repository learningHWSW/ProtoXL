import os

def generate_benchmark_proto():
    filename = "benchmark.proto"
    
    # 1. Define the header with English comments
    header = """syntax = "proto3";

package GOOG_message_1_bench;

"""

    with open(filename, "w") as f:
        f.write(header)
        
        # 2. Generate M1 ~ M32 messages
        # Structure: message M1 { repeated MessageRow rows = 1; }
        for i in range(1, 33):
            f.write(f"\nmessage M{i} {{\n")
            f.write(f"  repeated uint64 time_ns = 1;\n")
            f.write(f"  repeated uint32 event_type = 2;\n")
            f.write(f"  repeated uint32 order_id = 3;\n")
            f.write(f"  repeated uint32 size = 4;\n")
            f.write(f"  repeated uint32 price = 5;\n")
            f.write(f"  repeated uint32 side = 6;\n")
            f.write(f"}}\n")

    print(f"Successfully generated '{filename}'.")

if __name__ == "__main__":
    generate_benchmark_proto()
