import math
import os

def generate_benchmark_inc():
    # configuration
    input_filename = 'p2p-Gnutella08.txt'
    output_filename = 'benchmark.inc'
    benchmark_name = 'gnutella'
    num_messages = 32
    
    # parse the data
    edges = []
    if os.path.exists(input_filename):
        print(f"Reading {input_filename}...")
        with open(input_filename, 'r', encoding='utf-8') as f:
            for line in f:
                line = line.strip()
                if not line or line.startswith('#'): continue
                parts = line.split()
                if len(parts) >= 2: edges.append((parts[0], parts[1]))
    else:
        print(f"Warning: '{input_filename}' not found. Generating empty data for Set functions.")

    total_edges = len(edges)
    chunk_size = math.ceil(total_edges / num_messages) if total_edges > 0 else 0
    print(f"Total edges: {total_edges}, Chunk size: {chunk_size}")

    # generate the code
    with open(output_filename, 'w', encoding='utf-8') as out:
        
        # headers
        out.write("#include <omp.h>\n")
        out.write("#include <vector>\n")
        out.write("#include <memory>\n")
        out.write("#include <iostream>\n")
        out.write("#include <fstream>\n")
        out.write("#include <string>\n")
        out.write("#include <iomanip>\n\n")

        # Part 1: helper functions M1 ... M32
        for i in range(1, num_messages + 1):
            msg_num = i
            start_idx = (i - 1) * chunk_size
            end_idx = min(i * chunk_size, total_edges)
            chunk = edges[start_idx:end_idx]

            # Create, no-op
            out.write(f"int M{msg_num}_Create_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{ return 0; }}\n\n")

            chunk_len = len(chunk)

            # Reserve
            out.write(f"int M{msg_num}_Reserve_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{\n")
            if chunk_len > 0:
                out.write(f"  message->mutable_fromnodeid()->Reserve({chunk_len});\n")
                out.write(f"  message->mutable_tonodeid()->Reserve({chunk_len});\n")
            out.write(f"  return 0;\n}}\n\n")

            # Set, from the static arrays
            out.write(f"int M{msg_num}_Set_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{\n")
            if chunk_len > 0:
                data_idx = i - 1
                from_nodes_str = ", ".join(u for u, v in chunk)
                to_nodes_str = ", ".join(v for u, v in chunk)
                
                out.write(f"    static const uint32_t fromnodeid_data_{data_idx}[] = {{\n")
                out.write(f"        {from_nodes_str}\n")
                out.write(f"    }};\n")
                out.write(f"    message->mutable_fromnodeid()->Add(fromnodeid_data_{data_idx}, fromnodeid_data_{data_idx} + (sizeof(fromnodeid_data_{data_idx})/sizeof(fromnodeid_data_{data_idx}[0])));\n")
                 
                out.write(f"    static const uint32_t tonodeid_data_{data_idx}[] = {{\n")
                out.write(f"        {to_nodes_str}\n")
                out.write(f"    }};\n")
                out.write(f"    message->mutable_tonodeid()->Add(tonodeid_data_{data_idx}, tonodeid_data_{data_idx} + (sizeof(tonodeid_data_{data_idx})/sizeof(tonodeid_data_{data_idx}[0])));\n")
                
            out.write(f"    return 0;\n}}\n\n")

            # Serialize
            out.write(f"int M{msg_num}_Serialize_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{\n")
            out.write(f"  message->SerializeToString(serialized); return 0;\n}}\n\n")

            # Deserialize
            out.write(f"int M{msg_num}_Deserialize_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{\n")
            out.write(f"  other_message->ParseFromString(*serialized); return 0;\n}}\n\n")

            # Get, no-op
            out.write(f"int M{msg_num}_Get_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{ return 0; }}\n\n")
            
            # Destroy, no-op
            out.write(f"int M{msg_num}_Destroy_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{ return 0; }}\n\n")

        # Part 2: BenchmarkIteration stub
        out.write("inline int BenchmarkIteration(uint32_t working_set_size, google::protobuf::Arena* arena) {\n")
        out.write("  return 0;\n")
        out.write("}\n")

    print(f"Done! Created '{output_filename}' with bulk array addition for Set functions.")

if __name__ == "__main__":
    generate_benchmark_inc()