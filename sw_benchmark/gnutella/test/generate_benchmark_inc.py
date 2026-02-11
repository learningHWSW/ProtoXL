import math
import os

def generate_benchmark_inc():
    # ---------------------------------------------------------
    # Configuration
    # ---------------------------------------------------------
    input_filename = 'p2p-Gnutella08.txt'
    output_filename = 'benchmark.inc'
    benchmark_name = 'gnutella'  # [CHANGED] Set benchmark name here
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
                if not line or line.startswith('#'):
                    continue
                parts = line.split()
                if len(parts) >= 2:
                    edges.append((parts[0], parts[1]))
    else:
        print(f"Warning: '{input_filename}' not found. Generating empty data for Set functions.")

    total_edges = len(edges)
    chunk_size = math.ceil(total_edges / num_messages) if total_edges > 0 else 0
    print(f"Total edges: {total_edges}, Chunk size: {chunk_size}")

    with open(output_filename, 'w', encoding='utf-8') as out:
        
        # ==========================================
        # Part 1: Helper Functions (M1 ... M32)
        # ==========================================
        for i in range(1, num_messages + 1):
            msg_num = i
            
            # Data Slicing for Set function
            start_idx = (i - 1) * chunk_size
            end_idx = min(i * chunk_size, total_edges)
            chunk = edges[start_idx:end_idx]

            # 1. Create
            out.write(f"int M{msg_num}_Create_F1(M{msg_num}* message, M{msg_num}* other_message, std::stringstream* serialized) {{\n")
            out.write(f"  return 0;\n}}\n\n")

            # 2. Set (Populate with parsed data)
            out.write(f"int M{msg_num}_Set_F1(M{msg_num}* message, M{msg_num}* other_message, std::stringstream* serialized) {{\n")
            for u, v in chunk:
                out.write(f"    message->add_fromnodeid({u});\n")
                out.write(f"    message->add_tonodeid({v});\n")
            out.write(f"    return 0;\n}}\n\n")

            # 3. Serialize
            out.write(f"int M{msg_num}_Serialize_F1(M{msg_num}* message, M{msg_num}* other_message, std::stringstream* serialized) {{\n")
            out.write(f"  serialized->str(\"\");\n")
            out.write(f"  message->SerializeToOstream(serialized);\n")
            out.write(f"  return 0;\n}}\n\n")

            # 4. Deserialize
            out.write(f"int M{msg_num}_Deserialize_F1(M{msg_num}* message, M{msg_num}* other_message, std::stringstream* serialized) {{\n")
            out.write(f"  serialized->seekg(0);\n")
            out.write(f"  other_message->ParseFromIstream(serialized);\n")
            out.write(f"  return 0;\n}}\n\n")

            # 5. Get
            out.write(f"int M{msg_num}_Get_F1(M{msg_num}* message, M{msg_num}* other_message, std::stringstream* serialized) {{\n")
            out.write(f"  return 0;\n}}\n\n")

            # 6. Destroy
            out.write(f"int M{msg_num}_Destroy_F1(M{msg_num}* message, M{msg_num}* other_message, std::stringstream* serialized) {{\n")
            out.write(f"  return 0;\n}}\n\n")

        # ==========================================
        # Part 2: BenchmarkIteration Function
        # ==========================================
        out.write("inline int BenchmarkIteration(uint64_t working_set_size, google::protobuf::Arena* arena) {\n\n")
        
        # Time 0: Allocation
        out.write("  //time0\n")
        out.write("  std::chrono::time_point<std::chrono::steady_clock> start0, end0;\n")
        out.write("  start0 = std::chrono::steady_clock::now();\n\n")
        
        out.write("  std::vector<int> indices(working_set_size);\n")
        out.write("  for (int i = 0; i < indices.size(); ++i) { indices[i] = i; };\n\n")

        # Allocation Loop for M1..M32
        for i in range(1, num_messages + 1):
            out.write(f"  // Declare local variables for M{i} lifecycles;\n")
            out.write(f"  std::vector<M{i}*> m{i}_messages(working_set_size);\n")
            out.write(f"  for (int i = 0; i < working_set_size; ++i) {{ m{i}_messages[i] = google::protobuf::Arena::Create<M{i}>(arena); }};\n")
            out.write(f"  std::vector<M{i}*> m{i}_other_messages(working_set_size);\n")
            out.write(f"  for (int i = 0; i < working_set_size; ++i) {{ m{i}_other_messages[i] = google::protobuf::Arena::Create<M{i}>(arena); }};\n\n")

        out.write("  end0 = std::chrono::steady_clock::now();\n")
        out.write("  std::chrono::duration<double> elapsed0 = end0 - start0;\n")
        out.write("  std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed0).count()  << \" ns <- memory arena allocation time\"  << \"\\n\";\n\n")

        # Streams Allocation
        for i in range(1, num_messages + 1):
            out.write(f"  std::vector<std::stringstream> m{i}_streams(working_set_size);\n")
        out.write("\n")

        # Create Loop
        out.write("  // Create\n")
        for i in range(1, num_messages + 1):
            out.write(f"  for (const auto& i : indices) {{\n")
            out.write(f"    M{i}_Create_F1(m{i}_messages[i], m{i}_other_messages[i], &m{i}_streams[i]);\n")
            out.write(f"  }};\n")
        out.write("\n")

        # Time 1: Set
        out.write("  //time1\n")
        out.write("  std::chrono::time_point<std::chrono::steady_clock> start1, end1;\n")
        out.write("  start1 = std::chrono::steady_clock::now();\n")
        out.write("  // PRE_SET_HOOK;\n")
        
        for i in range(1, num_messages + 1):
            out.write(f"  for (const auto& i : indices) {{\n")
            out.write(f"    M{i}_Set_F1(m{i}_messages[i], m{i}_other_messages[i], &m{i}_streams[i]);\n")
            out.write(f"   }};\n")
            
        out.write("  end1 = std::chrono::steady_clock::now();\n")
        out.write("  std::chrono::duration<double> elapsed1 = end1 - start1;\n")
        out.write("  std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed1).count()  << \" ns <- value setting time\"  << \"\\n\";\n\n")

        out.write("  // PRE_SER_HOOK;\n\n")

        # Time 2: Serialize
        out.write("  //time2\n")
        out.write("  std::chrono::time_point<std::chrono::steady_clock> start2, end2;\n")
        out.write("  start2 = std::chrono::steady_clock::now();\n\n")

        for i in range(1, num_messages + 1):
            out.write(f"  for (const auto& i : indices) {{\n")
            out.write(f"    M{i}_Serialize_F1(m{i}_messages[i], m{i}_other_messages[i], &m{i}_streams[i]);\n")
            out.write(f"  }};\n")

        out.write("  end2 = std::chrono::steady_clock::now();\n")
        out.write("  std::chrono::duration<double> elapsed2 = end2 - start2;\n")
        out.write("  std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed2).count()  << \" ns <- serialization time\"  << \"\\n\";\n\n")

        # ---------------------------------------------------------
        # [CHANGED] File Write: Individual files per message type
        # Name format: {benchmark_name}_M{number}_0.bin
        # ---------------------------------------------------------
        out.write("  // File Write (Individual Files)\n")
        out.write("  std::cout << \"Writing serialized data to individual files...\" << std::endl;\n\n")
        
        for i in range(1, num_messages + 1):
            # Generate filename: e.g., gnutella_M1_0.bin
            fname = f"{benchmark_name}_M{i}_0.bin"
            
            out.write(f"  {{ // Scope for M{i} file writing\n")
            out.write(f"      std::ofstream outfile(\"{fname}\", std::ios::out | std::ios::binary);\n")
            out.write(f"      if (outfile.is_open()) {{\n")
            out.write(f"          for (const auto& idx : indices) {{\n")
            out.write(f"              outfile << m{i}_streams[idx].str();\n")
            out.write(f"          }}\n")
            out.write(f"          outfile.close();\n")
            # Debug output (can be commented out if too verbose)
            # out.write(f"          std::cout << \"Generated: {fname}\" << std::endl;\n")
            out.write(f"      }} else {{\n")
            out.write(f"          std::cerr << \"Failed to open {fname}\" << std::endl;\n")
            out.write(f"      }}\n")
            out.write(f"  }}\n")

        out.write("  std::cout << \"File writing done.\" << std::endl;\n\n")
        out.write("  // PRE_DES_HOOK;\n\n")

        # Time 3: Deserialize
        out.write("  //time3\n")
        out.write("  std::chrono::time_point<std::chrono::steady_clock> start3, end3;\n")
        out.write("  start3 = std::chrono::steady_clock::now();\n\n")
        
        out.write("  /* \n")
        for i in range(1, num_messages + 1):
            out.write(f"  for (const auto& i : indices) {{\n")
            out.write(f"    M{i}_Deserialize_F1(m{i}_messages[i], m{i}_other_messages[i], &m{i}_streams[i]);\n")
            out.write(f"  }};\n")
        out.write("  */\n")

        out.write("  end3 = std::chrono::steady_clock::now();\n")
        out.write("  std::chrono::duration<double> elapsed3 = end3 - start3;\n")
        out.write("  std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed3).count()  << \" ns <- deserialization time\"  << \"\\n\";\n\n")

        out.write("  // PRE_GET_HOOK;\n")
        
        # Get Loop
        for i in range(1, num_messages + 1):
            out.write(f"  for (const auto& i : indices) {{\n")
            out.write(f"    M{i}_Get_F1(m{i}_messages[i], m{i}_other_messages[i], &m{i}_streams[i]);\n")
            out.write(f"  }};\n")

        # Destroy Loop
        out.write("  // Destroy\n")
        for i in range(1, num_messages + 1):
            out.write(f"  for (const auto& i : indices) {{\n")
            out.write(f"    M{i}_Destroy_F1(m{i}_messages[i], m{i}_other_messages[i], &m{i}_streams[i]);\n")
            out.write(f"  }};\n")

        out.write("\n  return 0;\n}\n")

    print(f"Done! Created '{output_filename}' with code for M1 to M{num_messages}.")

if __name__ == "__main__":
    generate_benchmark_inc()