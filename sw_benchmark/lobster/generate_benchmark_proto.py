import os

def generate_benchmark_proto():
    filename = "benchmark.proto"
    
    # 1. Define the header with English comments
    header = """syntax = "proto2";

package GOOG_message_1_bench;

enum Side {
  SIDE_UNSPECIFIED = 0;
  BUY  = 1;   // direction =  1
  SELL = 2;   // direction = -1
}

enum EventType {
  EVENT_TYPE_UNSPECIFIED = 0;
  NEW_LIMIT_ORDER = 1;
  PARTIAL_CANCEL = 2;
  DELETE = 3;
  EXECUTION_VISIBLE = 4;
  EXECUTION_HIDDEN = 5;
  CROSS_TRADE = 6;
  TRADING_HALT = 7;
}

message MessageRow {
  optional uint64 time_ns = 1;  // Converted from float: time * 1e9
  optional EventType event_type = 2;
  optional uint32 order_id = 3;
  optional uint32 size = 4;
  optional uint32 price = 5;    // Converted from float: price * 1e4 (integer scaling)
  optional Side side = 6;
}
"""

    with open(filename, "w") as f:
        f.write(header)
        
        # 2. Generate M1 ~ M32 messages
        # Structure: message M1 { repeated MessageRow rows = 1; }
        for i in range(1, 33):
            f.write(f"\nmessage M{i} {{\n")
            f.write(f"  repeated MessageRow rows = 1;\n")
            f.write(f"}}\n")

    print(f"Successfully generated '{filename}'.")

if __name__ == "__main__":
    generate_benchmark_proto()
