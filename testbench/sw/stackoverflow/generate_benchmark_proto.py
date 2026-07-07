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
            f.write(f"  repeated int64 question_id = 1;\n")
            f.write(f"  repeated string title = 2;\n")
            f.write(f"  repeated string body = 3;\n")
            f.write(f"  repeated string tags = 4;\n")
            f.write(f"  repeated string programming_language = 5;\n")
            f.write(f"  repeated string creation_date = 6;\n")
            f.write(f"  repeated int32 score = 7;\n")
            f.write(f"}}\n")

    print(f"Successfully generated '{filename}'.")

if __name__ == "__main__":
    generate_benchmark_proto()
