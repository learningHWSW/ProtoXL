import re
import os

def generate_timed_openmp_benchmark_with_flush(input_content):
    # 1. Detect Directory Name (bench0, bench1...)
    current_dir = os.path.basename(os.getcwd())
    match = re.search(r'bench(\d+)', current_dir)
    bench_prefix = f"bench{match.group(1)}" if match else "bench0"
    
    # 2. Detect Message Types (M1, M3...)
    matches = re.findall(r'int (M\d+)_Create_F1', input_content)
    message_types = sorted(list(set(matches)), key=lambda x: int(x[1:]))
    
    has_reserve = bool(re.search(r'int M\d+_Reserve_F1', input_content))
    
    # 3. Extract Header
    signature_regex = r"inline\s+int\s+BenchmarkIteration\s*\(\s*(int|uint32_t)\s+working_set_size,\s*google::protobuf::Arena\*\s+arena\s*\)\s*\{"
    match = re.search(signature_regex, input_content)
    
    if not match:
        return "Error: Could not find BenchmarkIteration function signature in benchmark.inc."
        
    split_marker = match.group(0)
    header_part = input_content.split(split_marker)[0]
    
    # [Injection] Add includes and FlushCache function
    additional_headers = [
        "",
        "// [Header] Added for OpenMP, Function Pointers, Memory, and Timing",
        "#include <functional>",
        "#include <vector>",
        "#include <omp.h>",
        "#include <chrono>",
        "#include <iostream>",
        "#include <fstream>",
        "#include <string>",
        "",
        "using namespace hyperprotobench;", 
        "",
        "// --- Cache Flush Helper ---",
        "// Allocate 256MB x 4 = 1GB buffer to ensure LLC is cleared",
        "std::vector<char> g_flush_buffer(256 * 1024 * 1024 * 4, 1);",
        "void FlushCache() {",
        "  // Access memory with stride 64 (typical cache line size) to evict lines",
        "  volatile char sink = 0;",
        "  #pragma omp parallel for schedule(static)",
        "  for (size_t i = 0; i < g_flush_buffer.size(); i += 64) {",
        "    g_flush_buffer[i]++;",
        "    sink += g_flush_buffer[i];",
        "  }",
        "  (void)sink; // Prevent optimization",
        "}",
        ""
    ]
    header_part += "\n".join(additional_headers)

    # 4. Construct new BenchmarkIteration body
    new_body = []
    
    # [FIX] 괄호 꼬임 에러 및 자료형 충돌 해결
    new_body.append("inline int BenchmarkIteration(uint32_t working_set_size, google::protobuf::Arena* /*global_arena*/) {")
    new_body.append("")
    
    # [Setup] Initialize Vectors and Independent Arenas per Message Type
    new_body.append("  // [Setup] Initialize Vectors and Independent Arenas")
    for m_type in message_types:
        lower_m = m_type.lower()
        new_body.append(f"  std::vector<{m_type}*> {lower_m}_messages(working_set_size);")
        new_body.append(f"  std::vector<{m_type}*> {lower_m}_other_messages(working_set_size);")
        # bench0 uses std::string
        new_body.append(f"  std::vector<std::string> {lower_m}_strings(working_set_size);")
        new_body.append(f"  google::protobuf::Arena {lower_m}_arena;") 
    new_body.append("")

    # --- Task Grouping by Message Type ---
    new_body.append("  // [Preparation] Group tasks by Top Message")
    new_body.append("  std::vector<std::function<void()>> create_funcs;")
    if has_reserve:
        new_body.append("  std::vector<std::function<void()>> reserve_funcs;")
    new_body.append("  std::vector<std::function<void()>> set_funcs;")
    new_body.append("  std::vector<std::function<void()>> serialize_funcs;")
    new_body.append("  std::vector<std::function<void()>> deserialize_funcs;")
    new_body.append("  std::vector<std::function<void()>> get_funcs;")
    new_body.append("  std::vector<std::function<void()>> destroy_funcs;")
    new_body.append("")

    # [FIX] Changed 'int i = 0' to 'uint32_t i = 0' to resolve -Wsign-compare
    for m_type in message_types:
        lower_m = m_type.lower()
        
        # Create Lambda
        new_body.append("  create_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        # [FIX] Use Arena::Create instead of deprecated Arena::CreateMessage
        new_body.append(f"      {lower_m}_messages[i] = google::protobuf::Arena::Create<{m_type}>(&{lower_m}_arena);")
        new_body.append(f"      {lower_m}_other_messages[i] = google::protobuf::Arena::Create<{m_type}>(&{lower_m}_arena);")
        new_body.append(f"      {m_type}_Create_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Reserve Lambda (Only generated if original file has it)
        if has_reserve:
            new_body.append("  reserve_funcs.emplace_back([&]() {")
            new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
            new_body.append(f"      {m_type}_Reserve_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]);")
            new_body.append("    }")
            new_body.append("  });")

        # Set Lambda
        new_body.append("  set_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Set_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Serialize Lambda
        new_body.append("  serialize_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Serialize_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Deserialize Lambda
        new_body.append("  deserialize_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Deserialize_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Get Lambda
        new_body.append("  get_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Get_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Destroy Lambda
        new_body.append("  destroy_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Destroy_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_strings[i]);")
        new_body.append("    }")
        new_body.append("  });")

    new_body.append("")

    # --- Execution Blocks Helper ---
    def generate_exec_block(stage_name, funcs_vector_name, diff_name):
        block = []
        block.append(f"  // [Execute] {stage_name} (Parallelized by Message Type)")
        block.append("  FlushCache();")
        block.append(f"  auto start_{diff_name} = std::chrono::high_resolution_clock::now();")
        block.append("  #pragma omp parallel for schedule(dynamic, 1)")
        block.append(f"  for(size_t m = 0; m < {funcs_vector_name}.size(); ++m) {{")
        block.append(f"    {funcs_vector_name}[m]();")
        block.append("  }")
        block.append(f"  auto end_{diff_name} = std::chrono::high_resolution_clock::now();")
        block.append(f"  std::chrono::duration<double> diff_{diff_name} = end_{diff_name} - start_{diff_name};")
        block.append(f"  std::cout << \"{stage_name} Time: \" << diff_{diff_name}.count() << \" s\" << std::endl;")
        block.append("")
        return block

    # Execute all stages
    new_body.extend(generate_exec_block("Create", "create_funcs", "create"))
    if has_reserve:
        new_body.extend(generate_exec_block("Reserve", "reserve_funcs", "reserve"))
    new_body.extend(generate_exec_block("Set", "set_funcs", "set"))
    new_body.extend(generate_exec_block("Serialization", "serialize_funcs", "ser"))
    
    new_body.append("  // [File Extraction] Save serialized data to disk (Outside of timing)")
    for m_type in message_types:
        lower_m = m_type.lower()
        new_body.append(f"  for(uint32_t i = 0; i < working_set_size; i++) {{")
        new_body.append(f"    std::string filename = \"{bench_prefix}_{m_type}_\" + std::to_string(i) + \".bin\";")
        new_body.append(f"    std::ofstream outfile(filename, std::ios::binary);")
        new_body.append(f"    if (outfile.is_open()) {{")
        new_body.append(f"      outfile.write({lower_m}_strings[i].data(), {lower_m}_strings[i].size());")
        new_body.append(f"    }}")
        new_body.append(f"  }}")
    new_body.append("")

    new_body.extend(generate_exec_block("Deserialization", "deserialize_funcs", "des"))
    new_body.extend(generate_exec_block("Get", "get_funcs", "get"))
    new_body.extend(generate_exec_block("Destroy", "destroy_funcs", "destroy"))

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
            
        print(f"Successfully generated '{output_filename}' with Extreme Optimization & Cache Flush logic.")
        
    except FileNotFoundError:
        print("Error: 'benchmark.inc' file not found.")
