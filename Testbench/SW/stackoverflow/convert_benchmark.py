import re
import os
import sys

# --- Configuration ---
INPUT_FILE = "benchmark.inc"
OUTPUT_FILE = "benchmark_omp.inc"
NAMESPACE = "GOOG_message_1_bench" # Lobster Namespace
FLUSH_SIZE_MB = 128

def generate_fair_comparison_benchmark():
    if not os.path.exists(INPUT_FILE):
        print(f"Error: {INPUT_FILE} not found. Please run generate_benchmark_inc.py first.")
        return

    with open(INPUT_FILE, "r") as f:
        content = f.read()

    # Detect Message Count
    matches = re.findall(r"int M(\d+)_Set_F1", content)
    if not matches:
        print("Error: Could not find any M_Set_F1 functions.")
        return
    
    indices_found = sorted(list(set([int(m) for m in matches])))
    num_messages = indices_found[-1]
    
    # Extract Preamble
    split_keyword = "inline int BenchmarkIteration"
    if split_keyword in content:
        preamble = content.split(split_keyword)[0]
    else:
        preamble = content

    with open(OUTPUT_FILE, "w") as out:
        out.write("// Auto-generated OpenMP Benchmark Include (Lobster: Stream -> Dynamic -> Array)\n")
        out.write("#include <omp.h>\n")
        out.write("#include <vector>\n")
        out.write("#include <functional>\n")
        out.write("#include <chrono>\n")
        out.write("#include <iostream>\n")
        out.write("#include <fstream>\n")
        out.write("#include <string>\n")
        out.write("#include <cstring>\n")
        out.write("#include <sstream>\n")
        out.write("#include <cstdint>\n\n")
        
        out.write(preamble)
        out.write(f"\nusing namespace {NAMESPACE};\n\n")

        # Cache Flush Helper
        out.write(f"std::vector<char> g_flush_buffer({FLUSH_SIZE_MB} * 1024 * 1024, 1);\n\n")
        out.write("void FlushCache() {\n")
        out.write("  volatile char sink = 0;\n")
        out.write("  #pragma omp parallel for schedule(static)\n")
        out.write("  for (size_t i = 0; i < g_flush_buffer.size(); i += 64) {\n")
        out.write("    g_flush_buffer[i]++;\n")
        out.write("    sink += g_flush_buffer[i];\n")
        out.write("  }\n")
        out.write("  (void)sink;\n")
        out.write("}\n\n")

        # BenchmarkIteration
        out.write("inline int BenchmarkIteration(int working_set_size, google::protobuf::Arena* arena) {\n")
        out.write("  auto start_arena = std::chrono::high_resolution_clock::now();\n")
        
        for i in range(1, num_messages + 1):
            out.write(f"  // Setup for M{i}\n")
            out.write(f"  std::vector<M{i}*> m{i}_messages(working_set_size);\n")
            out.write(f"  std::vector<M{i}*> m{i}_other_messages(working_set_size);\n")
            
            # Dummy Buffer for Set/Create/Destroy signature compatibility
            out.write(f"  std::vector<std::vector<uint8_t>> m{i}_dummy_buffers(working_set_size);\n")
            
            # [Actual Buffers]
            # 1. Stream
            out.write(f"  std::vector<std::stringstream> m{i}_streams(working_set_size);\n")
            # 2. Dynamic (String)
            out.write(f"  std::vector<std::string> m{i}_str_buffers(working_set_size);\n")
            # 3. Array (Vector<char>)
            out.write(f"  std::vector<std::vector<char>> m{i}_arr_buffers(working_set_size);\n")
            
            out.write(f"  for (int j = 0; j < working_set_size; ++j) {{\n")
            out.write(f"    m{i}_messages[j] = google::protobuf::Arena::Create<M{i}>(arena);\n")
            out.write(f"    m{i}_other_messages[j] = google::protobuf::Arena::Create<M{i}>(arena);\n")
            out.write(f"  }}\n\n")

        out.write("  auto end_arena = std::chrono::high_resolution_clock::now();\n")
        out.write("  std::cout << \"Arena Allocation Time: \" << std::chrono::duration<double, std::milli>(end_arena - start_arena).count() << \" ms\" << std::endl;\n\n")

        # Function Vectors
        out.write("  using BenchFunc = std::function<int()>;\n")
        out.write(f"  std::vector<BenchFunc> create_funcs;  create_funcs.reserve(working_set_size * {num_messages});\n")
        out.write(f"  std::vector<BenchFunc> set_funcs;     set_funcs.reserve(working_set_size * {num_messages});\n")
        out.write(f"  std::vector<BenchFunc> prepare_funcs; prepare_funcs.reserve(working_set_size * {num_messages});\n")
        
        out.write(f"  std::vector<BenchFunc> ser_str_funcs; ser_str_funcs.reserve(working_set_size * {num_messages});\n")
        out.write(f"  std::vector<BenchFunc> ser_arr_funcs; ser_arr_funcs.reserve(working_set_size * {num_messages});\n")
        out.write(f"  std::vector<BenchFunc> ser_os_funcs;  ser_os_funcs.reserve(working_set_size * {num_messages});\n")
        
        out.write(f"  std::vector<BenchFunc> des_funcs;     des_funcs.reserve(working_set_size * {num_messages});\n")
        out.write(f"  std::vector<BenchFunc> destroy_funcs; destroy_funcs.reserve(working_set_size * {num_messages});\n")

        out.write("\n  for (int idx = 0; idx < working_set_size; ++idx) {\n")
        for i in range(1, num_messages + 1):
            # Arguments for Helper Functions (using dummy buffer to match signature)
            args_dummy = f"m{i}_messages[idx], m{i}_other_messages[idx], &m{i}_dummy_buffers[idx]"
            
            out.write(f"    create_funcs.emplace_back([&, idx]() {{ return M{i}_Create_F1({args_dummy}); }});\n")
            out.write(f"    set_funcs.emplace_back([&, idx]() {{ return M{i}_Set_F1({args_dummy}); }});\n")
            out.write(f"    destroy_funcs.emplace_back([&, idx]() {{ return M{i}_Destroy_F1({args_dummy}); }});\n")

            # [PREPARE] 
            # 1. Calc size -> 2. Reserve memory (malloc)
            # This ensures we don't pay for malloc during the timed loop, but we DO pay for size calc later.
            prep_code  = f"    prepare_funcs.emplace_back([&, idx]() {{\n"
            prep_code += f"      size_t size = m{i}_messages[idx]->ByteSizeLong();\n"
            prep_code += f"      m{i}_arr_buffers[idx].reserve(size);\n" 
            prep_code += f"      return 0;\n"
            prep_code += f"    }});\n"
            out.write(prep_code)
            
            # 1. SerializeToOstream (Stream)
            os_code  = f"    ser_os_funcs.emplace_back([&, idx]() {{\n"
            os_code += f"      auto* msg = m{i}_messages[idx];\n"
            os_code += f"      auto& ss = m{i}_streams[idx];\n"
            os_code += f"      ss.str(\"\"); ss.clear();\n" 
            os_code += f"      return msg->SerializeToOstream(&ss) ? 0 : 1;\n"
            os_code += f"    }});\n"
            out.write(os_code)

            # 2. SerializeToString (Dynamic)
            ser_str_code  = f"    ser_str_funcs.emplace_back([&, idx]() {{\n"
            ser_str_code += f"      return m{i}_messages[idx]->SerializeToString(&m{i}_str_buffers[idx]) ? 0 : 1;\n"
            ser_str_code += f"    }});\n"
            out.write(ser_str_code)

            # 3. SerializeToArray (Array + Reuse)
            # - INCLUDED: ByteSizeLong() (CPU overhead) + SerializeToArray() (Copy)
            # - EXCLUDED: malloc/reserve (Pre-allocated)
            arr_code  = f"    ser_arr_funcs.emplace_back([&, idx]() {{\n"
            arr_code += f"      auto* msg = m{i}_messages[idx];\n"
            arr_code += f"      auto& buf = m{i}_arr_buffers[idx];\n"
            arr_code += f"      size_t size = msg->ByteSizeLong();\n" # Measure Size Calc
            arr_code += f"      return msg->SerializeToArray(buf.data(), size) ? 0 : 1;\n" # Measure Copy
            arr_code += f"    }});\n"
            out.write(arr_code)

            # Deserialize (Using the string buffer for standard)
            des_code  = f"    des_funcs.emplace_back([&, idx]() {{\n"
            des_code += f"      return m{i}_other_messages[idx]->ParseFromString(m{i}_str_buffers[idx]) ? 0 : 1;\n"
            des_code += f"    }});\n"
            out.write(des_code)
            
        out.write("  }\n\n")

        # --- Execution Logic ---
        
        # Set
        out.write("  FlushCache();\n")
        out.write("  auto start_set = std::chrono::high_resolution_clock::now();\n")
        out.write("  #pragma omp parallel for schedule(guided)\n")
        out.write("  for(size_t j = 0; j < set_funcs.size(); j++) { set_funcs[j](); }\n")
        out.write("  auto end_set = std::chrono::high_resolution_clock::now();\n")
        out.write("  std::cout << \"Set Time: \" << std::chrono::duration<double, std::milli>(end_set - start_set).count() << \" ms\" << std::endl;\n")

        # Prepare (Untimed)
        out.write("  // [Pre-warm] Allocating Buffers (reserve)\n")
        out.write("  #pragma omp parallel for schedule(guided)\n")
        out.write("  for(size_t j = 0; j < prepare_funcs.size(); j++) { prepare_funcs[j](); }\n\n")

        # 1. SerializeToOstream (Stream)
        #out.write("  FlushCache();\n")
        #out.write("  auto start_os = std::chrono::high_resolution_clock::now();\n")
        #out.write("  #pragma omp parallel for schedule(guided)\n")
        #out.write("  for(size_t j = 0; j < ser_os_funcs.size(); j++) { ser_os_funcs[j](); }\n")
        #out.write("  auto end_os = std::chrono::high_resolution_clock::now();\n")
        #out.write("  std::cout << \"Serialize Time (Stream): \" << std::chrono::duration<double, std::milli>(end_os - start_os).count() << \" ms\" << std::endl;\n")

        # 2. SerializeToString (Dynamic)
        out.write("  FlushCache();\n")
        out.write("  auto start_str = std::chrono::high_resolution_clock::now();\n")
        out.write("  #pragma omp parallel for schedule(guided)\n")
        out.write("  for(size_t j = 0; j < ser_str_funcs.size(); j++) { ser_str_funcs[j](); }\n")
        out.write("  auto end_str = std::chrono::high_resolution_clock::now();\n")
        out.write("  std::cout << \"Serialize Time (Dynamic): \" << std::chrono::duration<double, std::milli>(end_str - start_str).count() << \" ms\" << std::endl;\n")

        # 3. SerializeToArray (Array + Reuse)
        #out.write("  FlushCache();\n")
        #out.write("  auto start_arr = std::chrono::high_resolution_clock::now();\n")
        #out.write("  #pragma omp parallel for schedule(guided)\n")
        #out.write("  for(size_t j = 0; j < ser_arr_funcs.size(); j++) { ser_arr_funcs[j](); }\n")
        #out.write("  auto end_arr = std::chrono::high_resolution_clock::now();\n")
        #out.write("  std::cout << \"Serialize Time (Array + Reuse): \" << std::chrono::duration<double, std::milli>(end_arr - start_arr).count() << \" ms\" << std::endl;\n")
        
        # file
        out.write("\n  // File Write (Individual Files from SerializeToString)\n")
        out.write("  std::cout << \"Writing SerializeToString data to individual files...\" << std::endl;\n\n")
        
        for i in range(1, num_messages + 1):
            fname = f"stackoverflow_M{i}_0.bin"
            out.write(f"  {{ \n")
            out.write(f"      std::ofstream outfile(\"{fname}\", std::ios::out | std::ios::binary);\n")
            out.write(f"      if (outfile.is_open()) {{\n")
            out.write(f"          for (int idx = 0; idx < working_set_size; ++idx) {{\n")
            out.write(f"              outfile.write(m{i}_str_buffers[idx].data(), m{i}_str_buffers[idx].size());\n")
            out.write(f"          }}\n")
            out.write(f"          outfile.close();\n")
            out.write(f"      }} else {{\n")
            out.write(f"          std::cerr << \"Failed to open {fname}\" << std::endl;\n")
            out.write(f"      }}\n")
            out.write(f"  }}\n")

        out.write("  std::cout << \"File writing done.\" << std::endl;\n\n")

        # Deserialize
        out.write("  FlushCache();\n")
        out.write("  auto start_des = std::chrono::high_resolution_clock::now();\n")
        out.write("  #pragma omp parallel for schedule(guided)\n")
        out.write("  for(size_t j = 0; j < des_funcs.size(); j++) { des_funcs[j](); }\n")
        out.write("  auto end_des = std::chrono::high_resolution_clock::now();\n")
        out.write("  std::cout << \"Deserialize Time: \" << std::chrono::duration<double, std::milli>(end_des - start_des).count() << \" ms\" << std::endl;\n")

        out.write("\n  return 0;\n}\n")

    print(f"Successfully generated {OUTPUT_FILE}")

if __name__ == "__main__":
    generate_fair_comparison_benchmark()
