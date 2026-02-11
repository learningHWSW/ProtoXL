import re
import os
import math
import random

# --- Configuration ---
INPUT_FILENAME = 'token_benchmark_data.cpp'
OUTPUT_FILENAME = 'benchmark.inc'
BENCHMARK_NAME = 'tinystories' 
NUM_MESSAGES = 32
PROTO_NAMESPACE = "Tinystorybench"

# Data Generation Settings (Used when input file is missing)
MAX_TOKENS_LIMIT = 600000 
SYNTHETIC_TOKENS_PER_SEQ = 1024
SYNTHETIC_SEQUENCE_COUNT = int(MAX_TOKENS_LIMIT / SYNTHETIC_TOKENS_PER_SEQ)

def parse_cpp_data(filename):
    """
    Parses the token_benchmark_data.cpp file.
    Stops parsing if total_tokens exceeds MAX_TOKENS_LIMIT.
    """
    sequences = []
    current_seq = None
    total_token_count = 0
    stop_parsing = False
    
    # Regex patterns
    p_func_start = re.compile(r'void load_sequence_(\d+)\(')
    p_id = re.compile(r'->set_sequence_id\((\d+)\);')
    p_token = re.compile(r'->add_token_ids\((\d+)\);')

    print(f"Parsing {filename} (Limit: {MAX_TOKENS_LIMIT} tokens)...")
    
    with open(filename, 'r', encoding='utf-8') as f:
        for line in f:
            if stop_parsing: break
            
            line = line.strip()
            
            # 1. Start of sequence
            m_start = p_func_start.search(line)
            if m_start:
                if current_seq:
                    sequences.append(current_seq)
                current_seq = {'id': int(m_start.group(1)), 'tokens': []}
            
            # 2. Sequence ID
            if current_seq:
                m_id = p_id.search(line)
                if m_id:
                    current_seq['id'] = int(m_id.group(1))

                # 3. Token IDs
                m_token = p_token.search(line)
                if m_token:
                    token = int(m_token.group(1))
                    current_seq['tokens'].append(token)
                    total_token_count += 1
                    
                    if total_token_count >= MAX_TOKENS_LIMIT:
                        stop_parsing = True

    if current_seq:
        sequences.append(current_seq)
        
    print(f"Parsed {len(sequences)} sequences, {total_token_count} tokens.")
    return sequences

def generate_synthetic_data():
    """
    Generates random synthetic data if the input file is missing.
    """
    print(f"Generating synthetic data ({SYNTHETIC_SEQUENCE_COUNT} sequences, {SYNTHETIC_TOKENS_PER_SEQ} tokens each)...")
    sequences = []
    for i in range(SYNTHETIC_SEQUENCE_COUNT):
        tokens = [random.randint(1, 30000) for _ in range(SYNTHETIC_TOKENS_PER_SEQ)]
        sequences.append({'id': i, 'tokens': tokens})
    return sequences

def generate_benchmark_inc():
    # 1. Load Data (File or Synthetic)
    if os.path.exists(INPUT_FILENAME):
        all_data = parse_cpp_data(INPUT_FILENAME)
    else:
        print(f"Warning: '{INPUT_FILENAME}' not found. Using SYNTHETIC data.")
        all_data = generate_synthetic_data()

    # 2. Distribute Data to Partitions (Round Robin)
    partitions = {i: [] for i in range(1, NUM_MESSAGES + 1)}
    for idx, seq in enumerate(all_data):
        p_idx = (idx % NUM_MESSAGES) + 1
        partitions[p_idx].append(seq)

    # 3. Write benchmark.inc
    with open(OUTPUT_FILENAME, 'w') as out:

        # --- Generate Functions for M1 ~ M32 ---
        for i in range(1, NUM_MESSAGES + 1):
            out.write(f"int M{i}_Create_F1(M{i}* message, M{i}* other_message, std::stringstream* serialized) {{ return 0; }}\n\n")

            # [SET Function]
            out.write(f"int M{i}_Set_F1(M{i}* message, M{i}* other_message, std::stringstream* serialized) {{\n")
            for seq in partitions[i]:
                out.write("  {\n")
                out.write(f"    auto* s = message->add_sequences();\n")
                out.write(f"    s->set_sequence_id({seq['id']});\n")
                for token in seq['tokens']:
                    out.write(f"    s->add_token_ids({token});\n")
                out.write("  }\n")
            out.write("  return 0;\n")
            out.write("}\n\n")

            # [SERIALIZE Function]
            out.write(f"int M{i}_Serialize_F1(M{i}* message, M{i}* other_message, std::stringstream* serialized) {{\n")
            out.write(f"  serialized->str(\"\");\n")
            out.write(f"  if (!message->SerializeToOstream(serialized)) {{\n")
            out.write(f"      std::cerr << \"Failed to write message M{i}.\" << std::endl;\n")
            out.write(f"      return -1;\n")
            out.write(f"  }}\n")
            out.write(f"  return 0;\n")
            out.write(f"}}\n\n")
            
            # [DESERIALIZE Function]
            out.write(f"int M{i}_Deserialize_F1(M{i}* message, M{i}* other_message, std::stringstream* serialized) {{\n")
            out.write(f"  if (!other_message->ParseFromIstream(serialized)) {{\n")
            out.write(f"      std::cerr << \"Failed to parse message M{i}.\" << std::endl;\n")
            out.write(f"      return -1;\n")
            out.write(f"  }}\n")
            out.write(f"  return 0;\n")
            out.write(f"}}\n\n")

        # --- BenchmarkIteration Definitions ---
        # (This part is handled by convert_benchmark.py, but we provide the raw functions here)
        
        print(f"Successfully generated {OUTPUT_FILENAME}")

if __name__ == "__main__":
    generate_benchmark_inc()
