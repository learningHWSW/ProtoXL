import re
import os

def generate_timed_openmp_benchmark_with_flush(input_content):
    # 1. Detect Message Types (e.g., M1, M3...)
    current_dir = os.path.basename(os.getcwd())
    match = re.search(r'bench(\d+)', current_dir)
    bench_prefix = f"bench{match.group(1)}" if match else "bench0"
    
    
    # 1. Detect Message Types (e.g., M1, M3...)
    matches = re.findall(r'int (M\d+)_Create_F1', input_content)
    message_types = sorted(list(set(matches)), key=lambda x: int(x[1:]))
    
    # 2. Split header and body
    signature_regex = r"inline\s+int\s+BenchmarkIteration\s*\(\s*(int|uint32_t)\s+working_set_size,\s*google::protobuf::Arena\*\s+arena\s*\)\s*\{"
    match = re.search(signature_regex, input_content)
    
    if not match:
        return "Error: Could not find BenchmarkIteration function signature in benchmark.inc."
        
    split_marker = match.group(0)
    header_part = input_content.split(split_marker)[0]
    
    # [Modified] Header Injection: Add includes and FlushCache function
    additional_headers = [
        "",
        "// Include necessary headers",
        "#include <functional>",
        "#include <vector>",
        "#include <omp.h>",
        "#include <chrono>",
        "#include <iostream>",
        "#include <fstream>",
        "#include <string>",
        "",
        "// --- Cache Flush Helper ---",
        "// Allocate 256MB buffer (larger than typical L3 cache)",
        "std::vector<char> g_flush_buffer(256 * 1024 * 1024 * 4, 1);",
        "void FlushCache() {",
        "  // Access memory with stride 64 (typical cache line size) to evict lines",
        "  volatile char sink = 0;",
        "  for (size_t i = 0; i < g_flush_buffer.size(); i += 64) {",
        "    g_flush_buffer[i]++;",
        "    sink += g_flush_buffer[i];",
        "  }",
        "  (void)sink; // Prevent optimization",
        "}",
        ""
    ]
    header_part += "\n".join(additional_headers)

    # 3. Construct new BenchmarkIteration body
    new_body = []
    new_body.append(split_marker)
    
    new_body.append("")
    new_body.append("  std::vector<int> indices(working_set_size);")
    new_body.append("  for (int i = 0; i < indices.size(); ++i) { indices[i] = i; };")
    new_body.append("")
    
    # --- Arena Allocation (No flush needed usually, or add if strict) ---
    new_body.append("  // [Timer] Start Arena Allocation")
    new_body.append("  auto start_arena = std::chrono::high_resolution_clock::now();")
    new_body.append("")
    
    for m_type in message_types:
        new_body.append(f"  // Declare local variables for {m_type}")
        new_body.append(f"  std::vector<{m_type}*> {m_type.lower()}_messages(working_set_size);")
        new_body.append(f"  for (int i = 0; i < working_set_size; ++i) {{ {m_type.lower()}_messages[i] = google::protobuf::Arena::Create<{m_type}>(arena); }};")
        new_body.append(f"  std::vector<{m_type}*> {m_type.lower()}_other_messages(working_set_size);")
        new_body.append(f"  for (int i = 0; i < working_set_size; ++i) {{ {m_type.lower()}_other_messages[i] = google::protobuf::Arena::Create<{m_type}>(arena); }};")
        new_body.append(f"  std::vector<std::string> {m_type.lower()}_strings(working_set_size);")
        new_body.append("")

    new_body.append("  auto end_arena = std::chrono::high_resolution_clock::now();")
    new_body.append("  std::chrono::duration<double> diff_arena = end_arena - start_arena;")
    new_body.append("  std::cout << \"Arena Allocation Time: \" << diff_arena.count() << \" s\" << std::endl;")
    new_body.append("")

    # --- Prepare Function Vectors ---
    new_body.append("  using BenchFunc = std::function<int()>;")
    new_body.append(f"  size_t total_tasks = working_set_size * {len(message_types)};")
    
    stages = ["Set", "Serialize", "Deserialize", "Create", "Get", "Destroy"]
    for stage in stages:
        new_body.append(f"  std::vector<BenchFunc> {stage.lower()}_funcs;")
        new_body.append(f"  {stage.lower()}_funcs.reserve(total_tasks);")
    new_body.append("")

    # --- Populate Vectors ---
    new_body.append("  for (int i = 0; i < working_set_size; ++i) {")
    for m_type in message_types:
        lower_m = m_type.lower()
        args = f"{lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]"
        
        new_body.append(f"    create_funcs.emplace_back([&, i]() {{ return {m_type}_Create_F1({args}); }});")
        new_body.append(f"    set_funcs.emplace_back([&, i]() {{ return {m_type}_Set_F1({args}); }});")
        
        # Serialize
        ser_code = f"    serialize_funcs.emplace_back([&, i]() {{\n"
        ser_code += f"      int ret = {m_type}_Serialize_F1({args});\n"
        ser_code += f"      return ret;\n"
        ser_code += f"    }});"
        new_body.append(ser_code)

        new_body.append(f"    deserialize_funcs.emplace_back([&, i]() {{ return {m_type}_Deserialize_F1({args}); }});")
        new_body.append(f"    get_funcs.emplace_back([&, i]() {{ return {m_type}_Get_F1({args}); }});")
        new_body.append(f"    destroy_funcs.emplace_back([&, i]() {{ return {m_type}_Destroy_F1({args}); }});")
    new_body.append("  }")
    new_body.append("")

    # --- Execute: Create ---
    new_body.append("  // Execute Create")
    new_body.append("  for(size_t i = 0; i < create_funcs.size(); i++ ) create_funcs[i]();")
    new_body.append("")

    # --- Execute: Set (with Flush) ---
    new_body.append("  // [Flush] Flushing Cache before Set...")
    new_body.append("  FlushCache();")
    new_body.append("  auto start_set = std::chrono::high_resolution_clock::now();")
    new_body.append("")
    new_body.append("  #pragma omp parallel for schedule (guided)")
    new_body.append("  for(size_t i = 0; i < set_funcs.size(); i++ ){")
    new_body.append("    set_funcs[i]();")
    new_body.append("  }")
    new_body.append("")
    new_body.append("  auto end_set = std::chrono::high_resolution_clock::now();")
    new_body.append("  std::chrono::duration<double> diff_set = end_set - start_set;")
    new_body.append("  std::cout << \"Set Time (Cold Cache): \" << diff_set.count() << \" s\" << std::endl;")
    new_body.append("")

    # --- Execute: Serialize (with Flush) ---
    new_body.append("  // [Flush] Flushing Cache before Serialize...")
    new_body.append("  FlushCache();")
    new_body.append("  auto start_ser = std::chrono::high_resolution_clock::now();")
    new_body.append("")
    new_body.append("  #pragma omp parallel for schedule (guided)")
    new_body.append("  for(size_t i = 0; i < serialize_funcs.size(); i++ ){")
    new_body.append("    serialize_funcs[i]();")
    new_body.append("  }")
    new_body.append("")
    new_body.append("  auto end_ser = std::chrono::high_resolution_clock::now();")
    new_body.append("  std::chrono::duration<double> diff_ser = end_ser - start_ser;")
    new_body.append("  std::cout << \"Serialization Time (Cold Cache): \" << diff_ser.count() << \" s\" << std::endl;")
    new_body.append("")
    
    # file
    new_body.append("  // [File Extraction] Save serialized data to disk (Outside of timing)")
    for m_type in message_types:
        lower_m = m_type.lower()
        new_body.append(f"  for(size_t i = 0; i < {lower_m}_strings.size(); i++) {{")
        new_body.append(f"    std::string filename = \"{bench_prefix}_{m_type}_\" + std::to_string(i) + \".bin\";")
        new_body.append(f"    std::ofstream outfile(filename, std::ios::binary);")
        new_body.append(f"    if (outfile.is_open()) {{")
        new_body.append(f"      outfile.write({lower_m}_strings[i].data(), {lower_m}_strings[i].size());")
        new_body.append(f"    }}")
        new_body.append(f"  }}")
    new_body.append("")

    # --- Execute: Deserialize (with Flush) ---
    new_body.append("  // [Flush] Flushing Cache before Deserialize...")
    new_body.append("  FlushCache();")
    new_body.append("  auto start_des = std::chrono::high_resolution_clock::now();")
    new_body.append("")
    new_body.append("  #pragma omp parallel for schedule (guided)")
    new_body.append("  for(size_t i = 0; i < deserialize_funcs.size(); i++ ){")
    new_body.append("    deserialize_funcs[i]();")
    new_body.append("  }")
    new_body.append("")
    new_body.append("  auto end_des = std::chrono::high_resolution_clock::now();")
    new_body.append("  std::chrono::duration<double> diff_des = end_des - start_des;")
    new_body.append("  std::cout << \"Deserialization Time (Cold Cache): \" << diff_des.count() << \" s\" << std::endl;")
    new_body.append("")

    # --- Execute: Cleanup ---
    new_body.append("  for(size_t i = 0; i < get_funcs.size(); i++ ) get_funcs[i]();")
    new_body.append("  for(size_t i = 0; i < destroy_funcs.size(); i++ ) destroy_funcs[i]();")

    new_body.append("  return 0;")
    new_body.append("}")

    return header_part + "\n".join(new_body)

# --- Execution Block ---
if __name__ == "__main__":
    
    try:
        with open('benchmark.inc', 'r') as f:
            content = f.read()
        
        new_content = generate_timed_openmp_benchmark_with_flush(content)
        
        output_filename = 'benchmark_omp.inc'
        with open(output_filename, 'w') as f:
            f.write(new_content)
            
        print(f"Successfully generated '{output_filename}' with Cache Flush logic.")
        
    except FileNotFoundError:
        print("Error: 'benchmark.inc' file not found.")
