import os
import struct
import random

# --- Configuration ---
INPUT_FILENAME = 'data.bin'
OUTPUT_FILENAME = 'benchmark.inc'
BENCHMARK_NAME = 'tinystories' 
NUM_MESSAGES = 32
PROTO_NAMESPACE = "Tinystorybench"

# Data Parsing Settings
MAX_TOKENS_LIMIT = 600000 
TOKENS_PER_SEQ = 1024

def parse_binary_data(filename):
    sequences = []
    if not os.path.exists(filename):
        return None

    print(f"Parsing binary file: {filename} (Limit: {MAX_TOKENS_LIMIT} tokens)...")
    with open(filename, 'rb') as f:
        file_size = os.path.getsize(filename)
        total_tokens_in_file = file_size // 2
        tokens_to_read = min(total_tokens_in_file, MAX_TOKENS_LIMIT)
        raw_data = f.read(tokens_to_read * 2)
        all_tokens = struct.unpack(f'{tokens_to_read}H', raw_data)
        
    for i in range(0, len(all_tokens), TOKENS_PER_SEQ):
        seq_tokens = list(all_tokens[i : i + TOKENS_PER_SEQ])
        sequences.append({'id': i // TOKENS_PER_SEQ, 'tokens': seq_tokens})
    return sequences

def generate_synthetic_data():
    print(f"Generating synthetic data...")
    sequences = []
    num_seqs = MAX_TOKENS_LIMIT // TOKENS_PER_SEQ
    for i in range(num_seqs):
        tokens = [random.randint(1, 30000) for _ in range(TOKENS_PER_SEQ)]
        sequences.append({'id': i, 'tokens': tokens})
    return sequences

def generate_benchmark_inc():
    all_data = parse_binary_data(INPUT_FILENAME)
    if all_data is None:
        print(f"Warning: '{INPUT_FILENAME}' not found. Using SYNTHETIC data.")
        all_data = generate_synthetic_data()

    # Distribute Data
    partitions = {i: [] for i in range(1, NUM_MESSAGES + 1)}
    for idx, seq in enumerate(all_data):
        p_idx = (idx % NUM_MESSAGES) + 1
        partitions[p_idx].append(seq)

    with open(OUTPUT_FILENAME, 'w') as out:
       
        out.write("#include <omp.h>\n")
        out.write("#include <vector>\n")
        out.write("#include <memory>\n")
        out.write("#include <iostream>\n")
        out.write("#include <fstream>\n")
        out.write("#include <string>\n")
        out.write("#include <iomanip>\n\n")

        for i in range(1, NUM_MESSAGES + 1):
            # --- 1. Basic Stubs ---
            out.write(f"int M{i}_Create_F1(M{i}* message, M{i}* other_message, std::string* buffer) {{ return 0; }}\n")
            out.write(f"int M{i}_Get_F1(M{i}* message, M{i}* other_message, std::string* buffer) {{ return 0; }}\n")
            out.write(f"int M{i}_Destroy_F1(M{i}* message, M{i}* other_message, std::string* buffer) {{ return 0; }}\n\n")

            # --- 2. Reserve Function--
            out.write(f"int M{i}_Reserve_F1(M{i}* message, M{i}* other_message, std::string* buffer) {{\n")
            chunk_len = len(partitions[i])
            if chunk_len > 0:
                # 변경됨: 파티션 내의 모든 토큰 수를 합산하여 token_ids의 메모리를 Reserve 합니다.
                total_tokens = sum(len(seq['tokens']) for seq in partitions[i])
                out.write(f"  message->mutable_token_ids()->Reserve({total_tokens});\n")
            out.write(f"  return 0;\n}}\n\n")

            # 3. Set Function---
            out.write(f"int M{i}_Set_F1(M{i}* message, M{i}* other_message, std::string* buffer) {{\n")
            for seq in partitions[i]:
                out.write("  {\n")

                tokens_str = ", ".join(str(t) for t in seq['tokens'])
                out.write(f"    static const uint32_t tokens[] = {{{tokens_str}}};\n")

                # 변경됨: add_sequences() 호출 없이 바로 M1 객체에 데이터를 세팅합니다.
                out.write(f"    message->set_sequence_id({seq['id']});\n")
                out.write(f"    message->mutable_token_ids()->Add(tokens, tokens + (sizeof(tokens) / sizeof(tokens[0])));\n")

                out.write("  }\n")
            out.write("  return 0;\n")
            out.write("}\n\n")
            
            # --- 4. SERIALIZE Function ---
            out.write(f"int M{i}_Serialize_F1(M{i}* message, M{i}* other_message, std::string* buffer) {{\n")
            out.write(f"  if (!message->SerializeToString(buffer)) return -1;\n")
            out.write(f"  return 0;\n")
            out.write("}\n\n")
            
            # --- 5. DESERIALIZE Function ---
            out.write(f"int M{i}_Deserialize_F1(M{i}* message, M{i}* other_message, std::string* buffer) {{\n")
            out.write(f"  if (!other_message->ParseFromString(*buffer)) return -1;\n")
            out.write(f"  return 0;\n")
            out.write("}\n\n")
        
        # Stub
        out.write("inline int BenchmarkIteration(uint32_t working_set_size, google::protobuf::Arena* arena) { return 0; }\n")

    print(f"Successfully generated {OUTPUT_FILENAME}")

if __name__ == "__main__":
    generate_benchmark_inc()