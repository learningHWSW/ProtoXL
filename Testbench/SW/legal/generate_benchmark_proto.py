import os

def generate_benchmark_proto():
    filename = "benchmark.proto"
    
    # 1. Define the header with English comments
    header = """syntax = "proto3";

package GOOG_message_1_bench;

message LegalCase {
  optional int64 case_id = 1;
  optional string case_outcome = 2;
  optional string case_title = 3;
  optional string case_text = 4;
}


"""

    with open(filename, "w") as f:
        f.write(header)
        
        # 2. Generate M1 ~ M32 messages
        # Structure: message M1 { repeated MessageRow rows = 1; }
        for i in range(1, 33):
            f.write(f"\nmessage M{i} {{\n")
            f.write(f"  repeated LegalCase rows = 1;\n")
            f.write(f"}}\n")

    print(f"Successfully generated '{filename}'.")

if __name__ == "__main__":
    generate_benchmark_proto()
