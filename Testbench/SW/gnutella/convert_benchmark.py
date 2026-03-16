import re

def generate_openmp_func_ptr_benchmark(input_content):
    # 1. Detect Message Types (M1, M3...)
    # Scans for patterns like 'int M1_Create_F1' to identify available message types
    matches = re.findall(r'int (M\d+)_Create_F1', input_content)
    # Remove duplicates and sort numerically (M1, M3, M5...)
    message_types = sorted(list(set(matches)), key=lambda x: int(x[1:]))
    
    # 2. Extract Header (Keep everything before BenchmarkIteration)
    split_marker = "inline int BenchmarkIteration"
    if split_marker not in input_content:
        return "Error: Could not find BenchmarkIteration function signature."
    
    header_part = input_content.split(split_marker)[0]
    
    # [Injection] Add necessary headers, Namespace declaration, and Cache Flush helper
    additional_headers = [
        "",
        "// [Header] Added for OpenMP, Function Pointers, and Timing",
        "#include <functional>",
        "#include <vector>",
        "#include <omp.h>",
        "#include <chrono>",
        "#include <iostream>",
        "#include <fstream>",
        "#include <string>",
        "",
        "// [Critical] Use the namespace defined in proto (Required as include was moved out of namespace)",
        "using namespace Gnutellabench;", 
        "",
        "// [Cache Flush] 1GB Buffer to ensure LLC (Last Level Cache) is cleared",
        "std::vector<char> g_flush_buffer(1024 * 1024 * 1024, 1);", 
        "",
        "void FlushCache() {",
        "  // Access memory linearly to evict cache lines",
        "  volatile char sink = 0;",
        "  #pragma omp parallel for schedule(static)",
        "  for (size_t i = 0; i < g_flush_buffer.size(); i += 64) {",
        "    g_flush_buffer[i]++;",
        "    sink += g_flush_buffer[i];",
        "  }",
        "  (void)sink;",
        "}",
        ""
    ]
    header_part += "\n".join(additional_headers)

    # 3. Construct BenchmarkIteration Body
    new_body = []
    new_body.append("inline int BenchmarkIteration(int working_set_size, google::protobuf::Arena* arena) {")
    
    new_body.append("")
    new_body.append("  // [Setup] Initialize working set indices")
    new_body.append("  std::vector<int> indices(working_set_size);")
    new_body.append("  for (int i = 0; i < indices.size(); ++i) { indices[i] = i; };")
    new_body.append("")
    
    # --- Arena Allocation ---
    new_body.append("  // [Timer] Start Arena Allocation")
    new_body.append("  auto start_arena = std::chrono::high_resolution_clock::now();")
    
    for m_type in message_types:
        lower_m = m_type.lower()
        new_body.append(f"  // Allocate vectors for {m_type}")
        new_body.append(f"  std::vector<{m_type}*> {lower_m}_messages(working_set_size);")
        new_body.append(f"  for (int i = 0; i < working_set_size; ++i) {{ {lower_m}_messages[i] = google::protobuf::Arena::Create<{m_type}>(arena); }};")
        new_body.append(f"  std::vector<{m_type}*> {lower_m}_other_messages(working_set_size);")
        new_body.append(f"  for (int i = 0; i < working_set_size; ++i) {{ {lower_m}_other_messages[i] = google::protobuf::Arena::Create<{m_type}>(arena); }};")
        new_body.append(f"  std::vector<std::string> {lower_m}_strings(working_set_size);")
        new_body.append("")

    new_body.append("  auto end_arena = std::chrono::high_resolution_clock::now();")
    new_body.append("  std::chrono::duration<double> diff_arena = end_arena - start_arena;")
    new_body.append("  std::cout << \"Arena Allocation Time: \" << diff_arena.count() << \" s\" << std::endl;")
    new_body.append("")

    # --- Function Pointer Preparation ---
    new_body.append("  // [Preparation] Prepare std::function vectors for OpenMP")
    new_body.append("  using BenchFunc = std::function<int()>;")
    new_body.append(f"  size_t total_tasks = working_set_size * {len(message_types)};")
    
    stages = ["Set", "Serialize", "Deserialize", "Create", "Get", "Destroy"]
    for stage in stages:
        new_body.append(f"  std::vector<BenchFunc> {stage.lower()}_funcs;")
        new_body.append(f"  {stage.lower()}_funcs.reserve(total_tasks);")

    new_body.append("")
    new_body.append("  // [Population] Bind arguments to lambdas and fill vectors")
    new_body.append("  for (int i = 0; i < working_set_size; ++i) {")
    for m_type in message_types:
        lower_m = m_type.lower()
        args = f"{lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]"
        
        new_body.append(f"    create_funcs.emplace_back([&, i]() {{ return {m_type}_Create_F1({args}); }});")
        new_body.append(f"    set_funcs.emplace_back([&, i]() {{ return {m_type}_Set_F1({args}); }});")
        new_body.append(f"    serialize_funcs.emplace_back([&, i]() {{ return {m_type}_Serialize_F1({args}); }});")
        new_body.append(f"    deserialize_funcs.emplace_back([&, i]() {{ return {m_type}_Deserialize_F1({args}); }});")
        new_body.append(f"    get_funcs.emplace_back([&, i]() {{ return {m_type}_Get_F1({args}); }});")
        new_body.append(f"    destroy_funcs.emplace_back([&, i]() {{ return {m_type}_Destroy_F1({args}); }});")
    new_body.append("  }")
    new_body.append("")

    # --- Execution Blocks ---
    # Create
    new_body.append("  // [Execute] Create (Initialization)")
    new_body.append("  for(size_t i = 0; i < create_funcs.size(); i++ ) create_funcs[i]();")
    new_body.append("")

    # Set
    new_body.append("  // [Execute] Set")
    new_body.append("  FlushCache();")
    new_body.append("  auto start_set = std::chrono::high_resolution_clock::now();")
    new_body.append("  #pragma omp parallel for schedule(guided)")
    new_body.append("  for(size_t i = 0; i < set_funcs.size(); i++ ){ set_funcs[i](); }")
    new_body.append("  auto end_set = std::chrono::high_resolution_clock::now();")
    new_body.append("  std::chrono::duration<double> diff_set = end_set - start_set;")
    new_body.append("  std::cout << \"Set Time: \" << diff_set.count() << \" s\" << std::endl;")
    new_body.append("")

    # Serialize
    new_body.append("  // [Execute] Serialize")
    new_body.append("  FlushCache();")
    new_body.append("  auto start_ser = std::chrono::high_resolution_clock::now();")
    new_body.append("  #pragma omp parallel for schedule(guided)")
    new_body.append("  for(size_t i = 0; i < serialize_funcs.size(); i++ ){ serialize_funcs[i](); }")
    new_body.append("  auto end_ser = std::chrono::high_resolution_clock::now();")
    new_body.append("  std::chrono::duration<double> diff_ser = end_ser - start_ser;")
    new_body.append("  std::cout << \"Serialization Time: \" << diff_ser.count() << \" s\" << std::endl;")
    new_body.append("")
    
    # file
    new_body.append("  // [File I/O] Save serialized values to separate binary files")
    for m_type in message_types:
        lower_m = m_type.lower()
        file_name = f"gnutella_{m_type}_0.bin"
        
        new_body.append(f"  {{")
        new_body.append(f"    std::ofstream out_file(\"{file_name}\", std::ios::binary);")
        new_body.append(f"    if (out_file.is_open()) {{")
        new_body.append(f"      for(int i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"        uint32_t len = {lower_m}_strings[i].size();")
        new_body.append(f"        out_file.write(reinterpret_cast<const char*>(&len), sizeof(len));")
        new_body.append(f"        out_file.write({lower_m}_strings[i].data(), len);")
        new_body.append(f"      }}")
        new_body.append(f"      out_file.close();")
        new_body.append(f"    }} else {{")
        new_body.append(f"      std::cerr << \"Error: Could not open {file_name} to save data.\" << std::endl;")
        new_body.append(f"    }}")
        new_body.append(f"  }}")
    
    new_body.append("  std::cout << \"All serialized data saved to individual files (M1_serialized.bin ~ M32_serialized.bin)\" << std::endl;")
    new_body.append("")

    # Deserialize
    new_body.append("  // [Execute] Deserialize")
    new_body.append("  FlushCache();")
    new_body.append("  auto start_des = std::chrono::high_resolution_clock::now();")
    new_body.append("  #pragma omp parallel for schedule(guided)")
    new_body.append("  for(size_t i = 0; i < deserialize_funcs.size(); i++ ){ deserialize_funcs[i](); }")
    new_body.append("  auto end_des = std::chrono::high_resolution_clock::now();")
    new_body.append("  std::chrono::duration<double> diff_des = end_des - start_des;")
    new_body.append("  std::cout << \"Deserialization Time: \" << diff_des.count() << \" s\" << std::endl;")
    new_body.append("")

    # Cleanup
    new_body.append("  // [Cleanup]")
    new_body.append("  for(size_t i = 0; i < get_funcs.size(); i++ ) get_funcs[i]();")
    new_body.append("  for(size_t i = 0; i < destroy_funcs.size(); i++ ) destroy_funcs[i]();")

    new_body.append("  return 0;")
    new_body.append("}")

    return header_part + "\n".join(new_body)

# --- Execution Block ---
if __name__ == "__main__":
    try:
        input_file = 'benchmark.inc'
        output_file = 'benchmark_omp.inc'
        
        print(f"Reading {input_file}...")
        with open(input_file, 'r') as f:
            content = f.read()
        
        print("Transforming code...")
        new_content = generate_openmp_func_ptr_benchmark(content)
        
        with open(output_file, 'w') as f:
            f.write(new_content)
            
        print(f"Success! Generated '{output_file}'")
        print(" - English comments applied")
        print(" - Namespace 'Gnutellabench' applied")
        
    except FileNotFoundError:
        print(f"Error: '{input_file}' not found.")