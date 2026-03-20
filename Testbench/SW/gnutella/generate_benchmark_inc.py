import math
import os

def generate_benchmark_inc():
    # ---------------------------------------------------------
    # Configuration
    # ---------------------------------------------------------
    input_filename = 'p2p-Gnutella08.txt'
    output_filename = 'benchmark.inc'
    benchmark_name = 'gnutella'
    num_messages = 32
    
    # ---------------------------------------------------------
    # Data Parsing
    # ---------------------------------------------------------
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

    # ---------------------------------------------------------
    # Code Generation
    # ---------------------------------------------------------
    with open(output_filename, 'w', encoding='utf-8') as out:
        
        # [Essential] Add headers
        out.write("#include <omp.h>\n")
        out.write("#include <vector>\n")
        out.write("#include <memory>\n")
        out.write("#include <iostream>\n")
        out.write("#include <fstream>\n")
        out.write("#include <string>\n")
        out.write("#include <iomanip>\n\n")

        # ==========================================
        # Part 1: Helper Functions (M1 ... M32)
        # ==========================================
        for i in range(1, num_messages + 1):
            msg_num = i
            start_idx = (i - 1) * chunk_size
            end_idx = min(i * chunk_size, total_edges)
            chunk = edges[start_idx:end_idx]

            # Create (Dummy)
            out.write(f"int M{msg_num}_Create_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{ return 0; }}\n\n")

            chunk_len = len(chunk)

            # Reserve (Pre-allocate memory)
            out.write(f"int M{msg_num}_Reserve_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{\n")
            chunk_len = len(chunk)
            if chunk_len > 0:
                out.write(f"  message->mutable_fromnodeid()->Reserve({chunk_len});\n")
                out.write(f"  message->mutable_tonodeid()->Reserve({chunk_len});\n")
            out.write(f"  return 0;\n}}\n\n")

            # Set (Populate Data only)
            out.write(f"int M{msg_num}_Set_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{\n")
            #for u, v in chunk:
            #    out.write(f"  message->add_fromnodeid({u});\n")
            #    out.write(f"  message->add_tonodeid({v});\n")
            if chunk_len > 0:
                # Embed the raw data as static arrays 
                out.write(f"  static const uint32_t from_nodes[{chunk_len}] = {{\n    ")
                for idx, (u, v) in enumerate(chunk):
                    out.write(f"{u},")
                    if idx % 20 == 19: out.write("\n    ") # 20 elements per line 
                out.write("\n  };\n")

                out.write(f"  static const uint32_t to_nodes[{chunk_len}] = {{\n    ")
                for idx, (u, v) in enumerate(chunk):
                    out.write(f"{v},")
                    if idx % 20 == 19: out.write("\n    ")
                out.write("\n  };\n\n")

                # Get pointers to repeated fields
                out.write(f"  auto* from_field = message->mutable_fromnodeid();\n")
                out.write(f"  auto* to_field = message->mutable_tonodeid();\n\n")

                # Resize the arrays 
                #out.write(f"  from_field->Resize({chunk_len}, 0);\n")
                #out.write(f"  to_field->Resize({chunk_len}, 0);\n\n")

                # Bulk memory copy
                out.write(f"  std::memcpy(from_field->mutable_data(), from_nodes, {chunk_len} * sizeof(uint32_t));\n")
                out.write(f"  std::memcpy(to_field->mutable_data(), to_nodes, {chunk_len} * sizeof(uint32_t));\n")
            out.write(f"  return 0;\n}}\n\n")

            # Serialize (Use SerializeToString)
            out.write(f"int M{msg_num}_Serialize_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{\n")
            out.write(f"  message->SerializeToString(serialized); return 0;\n}}\n\n")

            # Deserialize (Use ParseFromString)
            out.write(f"int M{msg_num}_Deserialize_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{\n")
            out.write(f"  other_message->ParseFromString(*serialized); return 0;\n}}\n\n")

            # Get (Dummy)
            out.write(f"int M{msg_num}_Get_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{ return 0; }}\n\n")
            
            # Destroy (Dummy)
            out.write(f"int M{msg_num}_Destroy_F1(M{msg_num}* message, M{msg_num}* other_message, std::string* serialized) {{ return 0; }}\n\n")

        # ==========================================
        # Part 2: BenchmarkIteration Function (Original Stub)
        # ==========================================
        out.write("inline int BenchmarkIteration(uint32_t working_set_size, google::protobuf::Arena* arena) {\n")
        out.write("  return 0;\n")
        out.write("}\n")

    print(f"Done! Created '{output_filename}' with separate Reserve and Set functions.")

if __name__ == "__main__":
    generate_benchmark_inc()
