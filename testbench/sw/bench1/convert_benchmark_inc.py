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

    # [Enlarge] Replicate each top message REPLICATION times so the workload
    # grows without adding new .proto types. Each copy reuses the original
    # M#_*_F1 builder functions but gets its own storage, arena, and output
    # file (tagged M#_c0, M#_c1, ...). e.g. 10 top messages x 3 => 30 messages.
    REPLICATION = 3
    instances = [(m, c) for m in message_types for c in range(REPLICATION)]

    has_reserve = bool(re.search(r'int M\d+_Reserve_F1', input_content))
    
    # 3. Extract Header
    signature_regex = r"inline\s+int\s+BenchmarkIteration\s*\(\s*(int|uint32_t)\s+working_set_size,\s*google::protobuf::Arena\*\s+arena\s*\)\s*\{"
    match = re.search(signature_regex, input_content)
    
    if not match:
        return "Error: Could not find BenchmarkIteration function signature in benchmark.inc."
        
    split_marker = match.group(0)
    header_part = input_content.split(split_marker)[0]
    
    # [Injection] Add includes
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

    # [Reuse] Pre-allocated, run-lifetime storage for the Set target only.
    #
    # The arena sits on a block we own and keep alive for the whole run, so the
    # first fill never asks malloc for arena space and every later fill writes
    # into the exact same region. The messages themselves are created once and
    # recycled with Clear(), which keeps the submessages, repeated-field capacity
    # and string capacity protobuf has already allocated -- that is what makes
    # the Set stage allocation-free from the second iteration onwards.
    #
    # Deliberately scoped to Set: the serialize destination strings and the
    # deserialize target stay per-iteration, so every other stage allocates
    # exactly as it did before and its timings remain comparable.
    storage_lines = [
        "",
        "// [Reuse] Size of the arena block pre-allocated per message instance.",
        "// Override with PROTOXL_ARENA_BLOCK_KB; the arena still grows on its own",
        "// if a workload needs more, and that growth also happens only once.",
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
        "// [Reuse] The Set target for one top-level message type, allocated once and",
        "// handed back to every iteration. Declaration order matters: `block` must be",
        "// constructed before `arena`, which borrows it.",
        "template <typename T>",
        "struct MsgStore {",
        "  // new char[] rather than std::vector<char>: the block is deliberately",
        "  // oversized, and leaving it uninitialized keeps the untouched pages",
        "  // unmapped instead of paying a zero-fill for space no workload uses.",
        "  std::unique_ptr<char[]> block;",
        "  google::protobuf::Arena arena;",
        "  std::vector<T*> messages;",
        "",
        "  explicit MsgStore(uint32_t n)",
        "      : block(new char[ArenaBlockBytes()]),",
        "        arena(block.get(), ArenaBlockBytes()),",
        "        messages(n, nullptr) {}",
        "",
        "  // Created on the first call, recycled after. Clear() resets the contents",
        "  // without releasing anything protobuf owns (submessages, repeated-field",
        "  // capacity, string capacity), so the Set stage that follows re-fills",
        "  // memory that is already sized and already hot.",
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

    # [Timing] Per-stage accumulators. Each BenchmarkIteration() call runs the
    # full pipeline on fresh messages and adds its stage times here; the harness
    # prints the averages once (via PrintAverageTimes) after all iterations,
    # instead of every stage printing on every iteration.
    stage_defs = [("Create", "create")]
    if has_reserve:
        stage_defs.append(("Reserve", "reserve"))
    stage_defs += [("Set", "set"), ("Serialization", "ser"),
                   ("Deserialization", "des"), ("Get", "get"), ("Destroy", "destroy")]

    accum_lines = ["", "// [Timing] Per-stage time accumulators (summed across iterations)."]
    for _sname, dn in stage_defs:
        accum_lines.append(f"static double g_time_{dn} = 0.0;")
    accum_lines.append("")
    header_part += "\n" + "\n".join(accum_lines)

    # 4. Construct new BenchmarkIteration body
    new_body = []
    
    new_body.append("inline int BenchmarkIteration(uint32_t working_set_size, google::protobuf::Arena* /*global_arena*/) {")
    new_body.append("  mkdir(\"results\", 0777);")
    new_body.append("")

    # [Setup] The Set target is the only thing that survives an iteration. It is
    # a function-local static, which the lambdas below can name without
    # capturing. Everything else is rebuilt per iteration exactly as before.
    new_body.append("  // [Setup] Pre-allocated Set targets, built on the first call and reused")
    new_body.append("  // after. Only these are hoisted: the Set stage is what we are making")
    new_body.append("  // allocation-free, so every other stage keeps its original allocation")
    new_body.append("  // behaviour and stays comparable to the pre-change numbers.")
    new_body.append("  static const uint32_t ws = working_set_size;")
    for m_type, c in instances:
        lower_m = f"{m_type}_c{c}".lower()
        new_body.append(f"  static MsgStore<{m_type}> {lower_m}_store(ws);")
    new_body.append("")

    # [Setup] Per-iteration storage for the roles we deliberately do not reuse:
    # the deserialize target and the serialize destination string.
    new_body.append("  // [Setup] Per-iteration storage (unchanged): deserialize targets on a")
    new_body.append("  // fresh arena, and fresh destination strings for serialization.")
    for m_type, c in instances:
        lower_m = f"{m_type}_c{c}".lower()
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
    for m_type, c in instances:
        lower_m = f"{m_type}_c{c}".lower()
        args = (f"{lower_m}_store.messages[i], {lower_m}_other_messages[i], "
                f"&{lower_m}_strings[i]")

        # Create Lambda: the Set target is allocated on the first iteration and
        # only Clear()ed after; the deserialize target is fresh every iteration.
        new_body.append("  create_funcs.emplace_back([&]() {")
        new_body.append(f"    {lower_m}_store.Recycle(working_set_size);")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        # [FIX] Use Arena::Create instead of deprecated Arena::CreateMessage
        new_body.append(f"      {lower_m}_other_messages[i] = google::protobuf::Arena::Create<{m_type}>(&{lower_m}_arena);")
        new_body.append(f"      {m_type}_Create_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Reserve Lambda (Only generated if original file has it)
        if has_reserve:
            new_body.append("  reserve_funcs.emplace_back([&]() {")
            new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
            new_body.append(f"      {m_type}_Reserve_F1({args});")
            new_body.append("    }")
            new_body.append("  });")

        # Set Lambda
        new_body.append("  set_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Set_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Serialize Lambda
        new_body.append("  serialize_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Serialize_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Deserialize Lambda
        new_body.append("  deserialize_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Deserialize_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Get Lambda
        new_body.append("  get_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Get_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

        # Destroy Lambda
        new_body.append("  destroy_funcs.emplace_back([&]() {")
        new_body.append(f"    for (uint32_t i = 0; i < working_set_size; ++i) {{")
        new_body.append(f"      {m_type}_Destroy_F1({args});")
        new_body.append("    }")
        new_body.append("  });")

    new_body.append("")

    # --- Execution Blocks Helper ---
    def generate_exec_block(stage_name, funcs_vector_name, diff_name):
        block = []
        block.append(f"  // [Execute] {stage_name} (Parallelized by Message Type)")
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
    
    new_body.append("  // [File Extraction] Save serialized data to disk (Outside of timing)")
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

    # [Timing] Drop whatever the warm-up iteration accumulated, so the reported
    # averages describe the steady state where all storage is already allocated.
    new_body.append("")
    new_body.append("inline void ResetTimers() {")
    for _stage_name, dn in stage_defs:
        new_body.append(f"  g_time_{dn} = 0.0;")
    new_body.append("}")

    # [Timing] Print each stage's average once, after the harness loop finishes.
    new_body.append("")
    new_body.append("inline void PrintAverageTimes(int iters) {")
    new_body.append("  if (iters <= 0) iters = 1;")
    for stage_name, dn in stage_defs:
        new_body.append(f"  std::cout << \"{stage_name} Time: \" << (g_time_{dn} / iters * 1e3) << \" ms\" << std::endl;")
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
            
        print(f"Successfully generated '{output_filename}' with Extreme Optimization.")
        
    except FileNotFoundError:
        print("Error: 'benchmark.inc' file not found.")
