import re

def generate_openmp_func_ptr_benchmark(input_content):
    # 1. Detect Message Types (M1, M3...)
    matches = re.findall(r'int (M\d+)_Create_F1', input_content)
    message_types = sorted(list(set(matches)), key=lambda x: int(x[1:]))
    
    # 2. Extract Header
    split_marker = "inline int BenchmarkIteration"
    if split_marker not in input_content:
        return "Error: Could not find BenchmarkIteration function signature."
    
    header_part = input_content.split(split_marker)[0]
    
    # [Injection] Additional headers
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
        "#include <cstdint>", # Added for uint8_t
        "",
        "using namespace GOOG_message_1_bench;", # Changed namespace for Lobster
        "",
        "// [Cache Flush] 1GB Buffer to ensure LLC (Last Level Cache) is cleared",
        "std::vector<char> g_flush_buffer(1024 * 1024 * 1024, 1);", 
        "void FlushCache() {",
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
    # Ignore the global_arena parameter and use independent Arenas for each message type.
    new_body.append("inline int BenchmarkIteration(int working_set_size, google::protobuf::Arena* /*global_arena*/) {")
    new_body.append("")
    
    new_body.append("  // [Setup] Initialize Vectors and Independent Arenas per Message Type")
    for m_type in message_types:
        lower_m = m_type.lower()
        new_body.append(f"  std::vector<{m_type}*> {lower_m}_messages(working_set_size);")
        new_body.append(f"  std::vector<{m_type}*> {lower_m}_other_messages(working_set_size);")
        # [CRITICAL FIX] Changed std::string to std::vector<uint8_t> for Lobster
        new_body.append(f"  std::vector<std::vector<uint8_t>> {lower_m}_buffers(working_set_size);")
        # [Core] Create completely independent Arenas per message type to fundamentally block thread contention
        new_body.append(f"  google::protobuf::Arena {lower_m}_arena;") 
    new_body.append("")

    # --- Task Grouping by Message Type ---
    new_body.append("  // [Preparation] Group tasks by Top Message (1 Thread handles 1 Message Type entirely)")
    new_body.append("  std::vector<std::function<void()>> create_funcs;")
    new_body.append("  std::vector<std::function<void()>> reserve_funcs;")
    new_body.append("  std::vector<std::function<void()>> set_funcs;")
    new_body.append("  std::vector<std::function<void()>> serialize_funcs;")
    new_body.append("  std::vector<std::function<void()>> deserialize_funcs;")
    new_body.append("  std::vector<std::function<void()>> get_funcs;")
    new_body.append("  std::vector<std::function<void()>> destroy_funcs;")
    new_body.append("")

    for m_type in message_types:
        lower_m = m_type.lower()
        
        # Create Lambda (Group iterations of working_set_size into a single lambda chunk)
        new_body.append("  create_funcs.emplace_back([&]() {")
        new_body.append(f"    for (int i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {lower_m}_messages[i] = google::protobuf::Arena::Create<{m_type}>(&{lower_m}_arena);")
        new_body.append(f"      {lower_m}_other_messages[i] = google::protobuf::Arena::Create<{m_type}>(&{lower_m}_arena);")
        # [CRITICAL FIX] Pass the address of the uint8_t vector
        new_body.append(f"      {m_type}_Create_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_buffers[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Reserve Lambda
        new_body.append("  reserve_funcs.emplace_back([&]() {")
        new_body.append(f"    for (int i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Reserve_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_buffers[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Set Lambda
        new_body.append("  set_funcs.emplace_back([&]() {")
        new_body.append(f"    for (int i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Set_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_buffers[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Serialize Lambda
        new_body.append("  serialize_funcs.emplace_back([&]() {")
        new_body.append(f"    for (int i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Serialize_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_buffers[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Deserialize Lambda
        new_body.append("  deserialize_funcs.emplace_back([&]() {")
        new_body.append(f"    for (int i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Deserialize_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_buffers[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Get Lambda
        new_body.append("  get_funcs.emplace_back([&]() {")
        new_body.append(f"    for (int i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Get_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_buffers[i]);")
        new_body.append("    }")
        new_body.append("  });")

        # Destroy Lambda
        new_body.append("  destroy_funcs.emplace_back([&]() {")
        new_body.append(f"    for (int i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Destroy_F1({lower_m}_messages[i], {lower_m}_other_messages[i], &{lower_m}_buffers[i]);")
        new_body.append("    }")
        new_body.append("  });")

    new_body.append("")

    # --- Execution Blocks ---
    # Helper function to generate clean parallel execution blocks
    def generate_exec_block(stage_name, funcs_vector_name, diff_name):
        block = []
        block.append(f"  // [Execute] {stage_name} (Parallelized by Message Type)")
        block.append("  FlushCache();")
        block.append(f"  auto start_{diff_name} = std::chrono::high_resolution_clock::now();")
        block.append("  #pragma omp parallel for schedule(guided)")
        block.append(f"  for(size_t m = 0; m < {funcs_vector_name}.size(); ++m) {{")
        block.append(f"    {funcs_vector_name}[m]();")
        block.append("  }")
        block.append(f"  auto end_{diff_name} = std::chrono::high_resolution_clock::now();")
        block.append(f"  std::chrono::duration<double> diff_{diff_name} = end_{diff_name} - start_{diff_name};")
        block.append(f"  std::cout << \"{stage_name} Time: \" << diff_{diff_name}.count() << \" s\" << std::endl;")
        block.append("")
        return block

    # Create (Parallel processing - Includes Arena allocation)
    new_body.extend(generate_exec_block("Create", "create_funcs", "create"))
    # Reserve
    new_body.extend(generate_exec_block("Reserve", "reserve_funcs", "reserve"))
    # Set
    new_body.extend(generate_exec_block("Set", "set_funcs", "set"))
    # Serialize
    new_body.extend(generate_exec_block("Serialization", "serialize_funcs", "ser"))
    
    # [File I/O] 
    new_body.append("  // [File I/O] Save serialized values")
    for m_type in message_types:
        lower_m = m_type.lower()
        file_name = f"lobster_{m_type}_0.bin"
        
        new_body.append(f"  {{")
        new_body.append(f"    std::ofstream out_file(\"{file_name}\", std::ios::binary);")
        new_body.append(f"    if (out_file.is_open()) {{")
        new_body.append(f"      for(int i = 0; i < working_set_size; ++i) {{")
        # [CRITICAL FIX] Logic changed to correctly write vector<uint8_t> data
        new_body.append(f"        uint32_t len = {lower_m}_buffers[i].size();")
        new_body.append(f"        out_file.write(reinterpret_cast<const char*>(&len), sizeof(len));")
        new_body.append(f"        out_file.write(reinterpret_cast<const char*>({lower_m}_buffers[i].data()), len);")
        new_body.append(f"      }}")
        new_body.append(f"      out_file.close();")
        new_body.append(f"    }}")
        new_body.append(f"  }}")
    new_body.append("")

    # Deserialize
    new_body.extend(generate_exec_block("Deserialization", "deserialize_funcs", "des"))

    # Cleanup (Parallel processing)
    new_body.extend(generate_exec_block("Get", "get_funcs", "get"))
    new_body.extend(generate_exec_block("Destroy", "destroy_funcs", "destroy"))

    new_body.append("  return 0;")
    new_body.append("}")

    return header_part + "\n".join(new_body)

if __name__ == "__main__":
    try:
        input_file = 'benchmark.inc'
        output_file = 'benchmark_omp.inc'
        
        with open(input_file, 'r') as f:
            content = f.read()
        
        new_content = generate_openmp_func_ptr_benchmark(content)
        
        with open(output_file, 'w') as f:
            f.write(new_content)
            
        print(f"Success! Generated '{output_file}' with 'One Thread per Top Message' architecture.")
        print(" - Changed internal buffer type to std::vector<uint8_t> for Lobster benchmark compatibility.")
        
    except FileNotFoundError:
        print(f"Error: '{input_file}' not found.")
