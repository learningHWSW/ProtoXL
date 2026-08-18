import re
import os

def generate_timed_openmp_benchmark_with_flush(input_content):
    # Directory name (bench0, bench1, ...)
    current_dir = os.path.basename(os.getcwd())
    match = re.search(r'bench(\d+)', current_dir)
    bench_prefix = f"bench{match.group(1)}" if match else "bench0"
    
    # Top-level message types (M1, M3, ...)
    matches = re.findall(r'int (M\d+)_Create_F1', input_content)
    message_types = sorted(list(set(matches)), key=lambda x: int(x[1:]))

    # Replicate each top message to grow the workload without new .proto types.
    # Copies share the M#_*_F1 builders but get their own storage, arena and
    # output file (M#_c0, M#_c1, ...).
    REPLICATION = 3
    instances = [(m, c) for m in message_types for c in range(REPLICATION)]

    has_reserve = bool(re.search(r'int M\d+_Reserve_F1', input_content))
    
    # Header
    signature_regex = r"inline\s+int\s+BenchmarkIteration\s*\(\s*(int|uint32_t)\s+working_set_size,\s*google::protobuf::Arena\*\s+arena\s*\)\s*\{"
    match = re.search(signature_regex, input_content)
    
    if not match:
        return "Error: Could not find BenchmarkIteration function signature in benchmark.inc."
        
    split_marker = match.group(0)
    header_part = input_content.split(split_marker)[0]
    
    # Extra includes
    additional_headers = [
        "",
        "// Added for OpenMP and timing",
        "#include <functional>",
        "#include <vector>",
        "#include <omp.h>",
        "#include <chrono>",
        "#include <iostream>",
        "#include <fstream>",
        "#include <string>",
        "#include <cstdint>",
        "#include <cstdlib>",
        "#include <memory>",
        "#include <sys/stat.h>",
        "#include <sys/types.h>",
        "",
        "using namespace hyperprotobench;",
        "",
    ]
    header_part += "\n".join(additional_headers)

    # Run-lifetime storage for the Set target only, so Set is allocation-free
    # after the first iteration. Other stages keep their per-iteration storage.
    storage_lines = [
        "",
        "// Arena block size per message instance, PROTOXL_ARENA_BLOCK_KB overrides it.",
        "// The arena still grows on its own if a workload needs more.",
        "static size_t ArenaBlockBytes() {",
        "  static const size_t bytes = []() {",
        "    const char* env = std::getenv(\"PROTOXL_ARENA_BLOCK_KB\");",
        "    size_t kb = (env != nullptr) ? std::strtoul(env, nullptr, 10) : 0;",
        "    if (kb == 0) kb = 1024;  // 1 MiB",
        "    return kb * 1024;",
        "  }();",
        "  return bytes;",
        "}",
        "",
        "// Set target for one top-level message type, allocated once and reused.",
        "// `block` must be declared before `arena`, which borrows it.",
        "template <typename T>",
        "struct MsgStore {",
        "  // new char[] instead of std::vector<char>: the block is oversized, so",
        "  // leaving it uninitialized avoids zero-filling pages nobody touches.",
        "  std::unique_ptr<char[]> block;",
        "  google::protobuf::Arena arena;",
        "  std::vector<T*> messages;",
        "",
        "  explicit MsgStore(uint32_t n)",
        "      : block(new char[ArenaBlockBytes()]),",
        "        arena(block.get(), ArenaBlockBytes()),",
        "        messages(n, nullptr) {}",
        "",
        "  // Created on the first call, Clear()ed after. Clear() keeps the memory",
        "  // protobuf already allocated, so the next Set re-fills it in place.",
        "  void Recycle(uint32_t n) {",
        "    for (uint32_t i = 0; i < n; ++i) {",
        "      if (messages[i] == nullptr) {",
        "        messages[i] = google::protobuf::Arena::Create<T>(&arena);",
        "      } else {",
        "        messages[i]->Clear();",
        "      }",
        "    }",
        "  }",
        "};",
        "",
    ]
    header_part += "\n" + "\n".join(storage_lines)

    # Per-stage accumulators. PrintAverageTimes() reports the averages once,
    # after all iterations.
    stage_defs = [("Create", "create")]
    if has_reserve:
        stage_defs.append(("Reserve", "reserve"))
    stage_defs += [("Set", "set"), ("Serialization", "ser"),
                   ("Deserialization", "des"), ("Get", "get"), ("Destroy", "destroy")]

    accum_lines = ["", "// Per-stage time accumulators, summed across iterations."]
    for _sname, dn in stage_defs:
        accum_lines.append(f"static double g_time_{dn} = 0.0;")
    accum_lines.append("")
    header_part += "\n" + "\n".join(accum_lines)

    # New BenchmarkIteration body
    new_body = []
    
    new_body.append("inline int BenchmarkIteration(uint32_t working_set_size, google::protobuf::Arena* /*global_arena*/) {")
    new_body.append("  mkdir(\"results\", 0777);")
    new_body.append("")

    # The Set targets are function-local statics, so the lambdas below can use
    # them without capturing. Everything else is rebuilt per iteration.
    new_body.append("  // Set targets, built on the first call and reused after")
    new_body.append("  static const uint32_t ws = working_set_size;")
    for m_type, c in instances:
        lower_m = f"{m_type}_c{c}".lower()
        new_body.append(f"  static MsgStore<{m_type}> {lower_m}_store(ws);")
    new_body.append("")

    new_body.append("  // Per-iteration storage: deserialize targets on a fresh arena,")
    new_body.append("  // and fresh destination strings for serialization.")
    for m_type, c in instances:
        lower_m = f"{m_type}_c{c}".lower()
        new_body.append(f"  std::vector<{m_type}*> {lower_m}_other_messages(working_set_size);")
        # bench0 uses std::string
        new_body.append(f"  std::vector<std::string> {lower_m}_strings(working_set_size);")
        new_body.append(f"  google::protobuf::Arena {lower_m}_arena;")
    new_body.append("")

    # --- Task Grouping by Message Type ---
    new_body.append("  // Tasks grouped by top-level message")
    new_body.append("  std::vector<std::function<void()>> create_funcs;")
    if has_reserve:
        new_body.append("  std::vector<std::function<void()>> reserve_funcs;")
    new_body.append("  std::vector<std::function<void()>> set_funcs;")
    new_body.append("  std::vector<std::function<void()>> serialize_funcs;")
    new_body.append("  std::vector<std::function<void()>> deserialize_funcs;")
    new_body.append("  std::vector<std::function<void()>> get_funcs;")
    new_body.append("  std::vector<std::function<void()>> destroy_funcs;")
    new_body.append("")

    # uint32_t counters, not int, to avoid -Wsign-compare
    for m_type, c in instances:
        lower_m = f"{m_type}_c{c}".lower()
        args = (f"{lower_m}_store.messages[i], {lower_m}_other_messages[i], "
                f"&{lower_m}_strings[i]")

        # Create: Set target is recycled, deserialize target is fresh
        new_body.append("  create_funcs.emplace_back([&]() {")
        new_body.append(f"    {lower_m}_store.Recycle(working_set_size);")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        # Arena::CreateMessage is deprecated
        new_body.append(f"      {lower_m}_other_messages[i] = google::protobuf::Arena::Create<{m_type}>(&{lower_m}_arena);")
        new_body.append(f"      {m_type}_Create_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Reserve, only if the input defines it
        if has_reserve:
            new_body.append("  reserve_funcs.emplace_back([&]() {")
            new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
            new_body.append(f"      {m_type}_Reserve_F1({args});")
            new_body.append("    }")
            new_body.append("  });")

        # Set
        new_body.append("  set_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Set_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Serialize
        new_body.append("  serialize_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Serialize_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Deserialize
        new_body.append("  deserialize_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Deserialize_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Get
        new_body.append("  get_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Get_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Destroy
        new_body.append("  destroy_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Destroy_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

    new_body.append("")

    # Timed execution block
    def generate_exec_block(stage_name, funcs_vector_name, diff_name):
        block = []
        block.append(f"  // {stage_name}, parallel over message types")
        block.append(f"  auto start_{diff_name} = std::chrono::high_resolution_clock::now();")
        block.append("  #pragma omp parallel for schedule(static)")
        block.append(f"  for(size_t m = 0; m < {funcs_vector_name}.size(); ++m) {{")
        block.append(f"    {funcs_vector_name}[m]();")
        block.append("  }")
        block.append(f"  auto end_{diff_name} = std::chrono::high_resolution_clock::now();")
        block.append(f"  std::chrono::duration<double> diff_{diff_name} = end_{diff_name} - start_{diff_name};")
        block.append(f"  g_time_{diff_name} += diff_{diff_name}.count();")
        block.append("")
        return block

    # Execute all stages
    new_body.extend(generate_exec_block("Create", "create_funcs", "create"))
    if has_reserve:
        new_body.extend(generate_exec_block("Reserve", "reserve_funcs", "reserve"))
    new_body.extend(generate_exec_block("Set", "set_funcs", "set"))
    new_body.extend(generate_exec_block("Serialization", "serialize_funcs", "ser"))
    
    new_body.append("  // Save serialized data, outside the timed section")
    for m_type, c in instances:
        inst = f"{m_type}_c{c}"
        lower_m = inst.lower()
        new_body.append(f"  for(uint32_t i = 0; i < working_set_size; i++) {{")
        new_body.append(f"    std::string filename = \"results/{bench_prefix}_{inst}_\" + std::to_string(i) + \".bin\";")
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

    # Drops the warm-up iteration's timings
    new_body.append("")
    new_body.append("inline void ResetTimers() {")
    for _stage_name, dn in stage_defs:
        new_body.append(f"  g_time_{dn} = 0.0;")
    new_body.append("}")

    # Prints each stage's average once, after the harness loop
    new_body.append("")
    new_body.append("inline void PrintAverageTimes(int iters) {")
    new_body.append("  if (iters <= 0) iters = 1;")
    for stage_name, dn in stage_defs:
        new_body.append(f"  std::cout << \"{stage_name} Time: \" << (g_time_{dn} / iters * 1e3) << \" ms\" << std::endl;")
    new_body.append("}")

    return header_part + "\n".join(new_body)

if __name__ == "__main__":
    try:
        with open('benchmark.inc', 'r') as f:
            content = f.read()
        
        new_content = generate_timed_openmp_benchmark_with_flush(content)
        
        output_filename = 'benchmark_omp.inc'
        with open(output_filename, 'w') as f:
            f.write(new_content)
            
        print(f"Generated '{output_filename}'.")
        
    except FileNotFoundError:
        print("Error: 'benchmark.inc' file not found.")
