import re
import os
import sys

# --- Configuration ---
INPUT_FILE = "benchmark.inc"
OUTPUT_FILE = "benchmark_omp.inc"
FILE_PREFIX = "tinystories"

def generate_omp_benchmark():
    if not os.path.exists(INPUT_FILE):
        print(f"Error: {INPUT_FILE} not found.")
        return

    with open(INPUT_FILE, "r") as f:
        content = f.read()

    # 1. Detect Message Count (N)
    matches = re.findall(r"int M(\d+)_Set_F1", content)
    if not matches:
        print("Error: Could not find any M_Set_F1 functions in input file.")
        return
    
    indices = sorted([int(m) for m in matches])
    num_messages = indices[-1]
    print(f"Detected {num_messages} message types.")

    # 2. Detect Serialization Type
    if "std::stringstream" in content:
        ser_type = "std::stringstream"
        is_stringstream = True
    else:
        ser_type = "std::string"
        is_stringstream = False
    print(f"Detected serialization type: {ser_type}")

    # 3. Extract Preamble
    split_keyword = "inline int BenchmarkIteration"
    if split_keyword in content:
        preamble = content.split(split_keyword)[0]
    else:
        preamble = content

    with open(OUTPUT_FILE, "w") as out:
        # --- Headers ---
        out.write("// Auto-generated OpenMP Benchmark Include\n")
        out.write("#include <omp.h>\n")
        out.write("#include <vector>\n")
        out.write("#include <functional>\n")
        out.write("#include <chrono>\n")
        out.write("#include <iostream>\n")
        out.write("#include <sstream>\n")
        out.write("#include <fstream>\n\n")  # <--- Added for file I/O
        
        # --- Write Existing Function Definitions ---
        out.write(preamble)
        out.write("\n")

        # --- Helper: FlushCache ---
        out.write("// Helper to flush CPU cache\n")
        out.write("inline void FlushCache() {\n")
        out.write("    const size_t size = 64 * 1024 * 1024; // 64MB\n")
        out.write("    static char* garbage = new char[size];\n")
        out.write("    for (size_t i = 0; i < size; i++) garbage[i] = i;\n")
        out.write("    asm volatile(\"\" ::: \"memory\");\n")
        out.write("}\n\n")

        # --- BenchmarkIteration Function ---
        out.write("inline int BenchmarkIteration(uint32_t working_set_size, google::protobuf::Arena* arena) {\n")
        out.write("  // [Debug] Thread Count\n")
        out.write("  // std::cout << \" -> [C++] Active OpenMP Threads: \" << omp_get_max_threads() << std::endl;\n\n")
        
        # ---------------------------------------------------------
        # [Measurement 1] Memory Arena Allocation
        # ---------------------------------------------------------
        out.write("  // [1] Measure Memory Arena Allocation Time\n")
        out.write("  FlushCache();\n")
        out.write("  auto start_alloc = std::chrono::high_resolution_clock::now();\n")
        
        # Allocation Loop
        out.write(f"  // Allocate Messages and Serialization Buffers ({ser_type})\n")
        for i in range(1, num_messages + 1):
            out.write(f"  M{i}* m{i}_msg = google::protobuf::Arena::Create<M{i}>(arena);\n")
            out.write(f"  M{i}* m{i}_other = google::protobuf::Arena::Create<M{i}>(arena);\n")
            out.write(f"  {ser_type} m{i}_ser;\n")
        
        out.write("  auto end_alloc = std::chrono::high_resolution_clock::now();\n")
        out.write("  std::chrono::duration<double, std::milli> diff_alloc = end_alloc - start_alloc;\n")
        out.write("  std::cout << \"memory arena allocation (ms): \" << diff_alloc.count() << std::endl;\n\n")


        # ---------------------------------------------------------
        # Prepare Function Vectors
        # ---------------------------------------------------------
        out.write("  // [Prepare] Function Vectors for OpenMP\n")
        
        out.write("  std::vector<std::function<void()>> set_funcs;\n")
        out.write(f"  set_funcs.reserve({num_messages});\n")
        for i in range(1, num_messages + 1):
            out.write(f"  set_funcs.emplace_back([&]() {{ M{i}_Set_F1(m{i}_msg, m{i}_other, &m{i}_ser); }});\n")

        out.write("  std::vector<std::function<void()>> serialize_funcs;\n")
        out.write(f"  serialize_funcs.reserve({num_messages});\n")
        for i in range(1, num_messages + 1):
            out.write(f"  serialize_funcs.emplace_back([&]() {{ M{i}_Serialize_F1(m{i}_msg, m{i}_other, &m{i}_ser); }});\n")

        out.write("  std::vector<std::function<void()>> deserialize_funcs;\n")
        out.write(f"  deserialize_funcs.reserve({num_messages});\n")
        for i in range(1, num_messages + 1):
            out.write(f"  deserialize_funcs.emplace_back([&]() {{ M{i}_Deserialize_F1(m{i}_msg, m{i}_other, &m{i}_ser); }});\n")
        out.write("\n")


        # ---------------------------------------------------------
        # [Measurement 2] Value Setting
        # ---------------------------------------------------------
        out.write("  // [2] Measure Value Setting Time\n")
        out.write("  FlushCache();\n")
        out.write("  auto start_set = std::chrono::high_resolution_clock::now();\n")
        out.write("  #pragma omp parallel for schedule(guided)\n")
        out.write("  for(int i = 0; i < (int)set_funcs.size(); i++) {\n")
        out.write("    set_funcs[i]();\n")
        out.write("  }\n")
        out.write("  auto end_set = std::chrono::high_resolution_clock::now();\n")
        out.write("  std::chrono::duration<double, std::milli> diff_set = end_set - start_set;\n")
        out.write("  std::cout << \"value setting (ms): \" << diff_set.count() << std::endl;\n\n")

        # ---------------------------------------------------------
        # [Measurement 3] Serialization
        # ---------------------------------------------------------
        out.write("  // [3] Measure Serialization Time\n")
        out.write("  FlushCache();\n")
        out.write("  auto start_ser = std::chrono::high_resolution_clock::now();\n")
        out.write("  #pragma omp parallel for schedule(guided)\n")
        out.write("  for(int i = 0; i < (int)serialize_funcs.size(); i++) {\n")
        out.write("    serialize_funcs[i]();\n")
        out.write("  }\n")
        out.write("  auto end_ser = std::chrono::high_resolution_clock::now();\n")
        out.write("  std::chrono::duration<double, std::milli> diff_ser = end_ser - start_ser;\n")
        out.write("  std::cout << \"serialization (ms): \" << diff_ser.count() << std::endl;\n\n")

        # ---------------------------------------------------------
        # [Measurement 4] Deserialization
        # ---------------------------------------------------------
        out.write("  // [4] Measure Deserialization Time\n")
        out.write("  FlushCache();\n")
        out.write("  auto start_des = std::chrono::high_resolution_clock::now();\n")
        out.write("  #pragma omp parallel for schedule(guided)\n")
        out.write("  for(int i = 0; i < (int)deserialize_funcs.size(); i++) {\n")
        out.write("    deserialize_funcs[i]();\n")
        out.write("  }\n")
        out.write("  auto end_des = std::chrono::high_resolution_clock::now();\n")
        out.write("  std::chrono::duration<double, std::milli> diff_des = end_des - start_des;\n")
        out.write("  std::cout << \"deserialization (ms): \" << diff_des.count() << std::endl;\n\n")

        # ---------------------------------------------------------
        # [Step 5] Export Output Files (NEW)
        # ---------------------------------------------------------
        out.write("  // [5] Export Serialized Data to Files\n")
        out.write("  std::cout << \"Exporting output files...\" << std::endl;\n")
        
        for i in range(1, num_messages + 1):
            filename = f"{FILE_PREFIX}_M{i}_0.bin"
            out.write(f"  {{\n")
            out.write(f"    std::ofstream outfile(\"{filename}\", std::ios::binary);\n")
            
            if is_stringstream:
               
                out.write(f"    outfile << m{i}_ser.str();\n")
            else:
            
                out.write(f"    outfile << m{i}_ser;\n")
                
            out.write(f"    outfile.close();\n")
            out.write(f"  }}\n")
        
        out.write("  std::cout << \"Export complete.\" << std::endl;\n")

        out.write("  return 0;\n")
        out.write("}\n")

    print(f"Successfully generated {OUTPUT_FILE}")

if __name__ == "__main__":
    generate_omp_benchmark()