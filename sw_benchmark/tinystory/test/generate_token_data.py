import struct
import os
# --- 설정 ---
INPUT_FILENAME = "data.bin"
OUTPUT_FILENAME = "token_benchmark_data.cpp"
SEQUENCE_LENGTH = 1024   # 한 시퀀스 당 토큰 개수 (Transformer 입력 길이 등)
MAX_TOKENS = 102400       # 처리할 최대 토큰 개수 (약 10,000개 = 10 Sequences)

# 네임스페이스 설정 (이전 에러 방지용, 사용하시는 패키지명에 맞게 수정하세요)
NAMESPACE = "Tinystorybench" 

def generate_cpp():
    if not os.path.exists(INPUT_FILENAME):
        print(f"Error: {INPUT_FILENAME} 파일을 찾을 수 없습니다.")
        return

    # 바이너리 파일 읽기
    # uint16 (2 bytes) * MAX_TOKENS 만큼만 읽습니다.
    with open(INPUT_FILENAME, 'rb') as f:
        raw_data = f.read(MAX_TOKENS * 2) 

    # Little Endian(<) unsigned short(H)로 파싱
    # 파일 끝부분 처리를 위해 실제 읽힌 길이를 기준으로 언패킹
    actual_count = len(raw_data) // 2
    tokens = struct.unpack(f'<{actual_count}H', raw_data)
    
    print(f"읽어온 토큰 개수: {len(tokens)}")

    with open(OUTPUT_FILENAME, 'w', encoding='utf-8') as out:
        # 헤더 및 네임스페이스
        out.write('#include "benchmark.pb.h"\n\n')
        out.write(f'using namespace {NAMESPACE};\n\n')

        seq_id = 0
        token_ptr = 0
        
        # 1024개씩 끊어서 함수 생성
        while token_ptr < len(tokens):
            chunk = tokens[token_ptr : token_ptr + SEQUENCE_LENGTH]
            if not chunk: break
            
            func_name = f"load_sequence_{seq_id}"
            out.write(f"void {func_name}(MessageFile* message) {{\n")
            
            # Sequence 추가
            out.write(f"    auto* seq = message->add_sequences();\n")
            out.write(f"    seq->set_sequence_id({seq_id});\n")
            
            # 최적화: Vector reserve (데이터가 많을 때 재할당 방지)
            out.write(f"    // seq->mutable_token_ids()->Reserve({len(chunk)});\n")
            
            # Token ID 추가
            for t in chunk:
                out.write(f"    seq->add_token_ids({t});\n")
                
            out.write("}\n\n")
            
            token_ptr += SEQUENCE_LENGTH
            seq_id += 1

        # 메인 로드 함수
        out.write("// 전체 데이터를 로드하는 메인 함수\n")
        out.write("void LoadAllData(MessageFile* message) {\n")
        for i in range(seq_id):
            out.write(f"    load_sequence_{i}(message);\n")
        out.write("}\n")

    print(f"생성 완료: {OUTPUT_FILENAME}")
    print(f"생성된 시퀀스 개수: {seq_id}")

if __name__ == "__main__":
    generate_cpp()
