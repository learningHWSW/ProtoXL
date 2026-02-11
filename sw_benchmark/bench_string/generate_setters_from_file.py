import re

# -----------------------------------------------------------
# 설정
# -----------------------------------------------------------
input_file = "benchmark_data.h"    # 읽을 파일 (data.f1 = ... 코드가 들어있는 파일)
output_file = "M1_setters.cpp"     # 저장할 파일
cpp_obj_name = "message"           # 변환될 객체 이름 (message->)

# -----------------------------------------------------------
# 정규표현식 변경 사항:
# data\.(\w+)   : "data." 뒤에 오는 필드명 캡처 (그룹 1: f1, fxxxx 등)
# \s*=\s* : 등호(=) 앞뒤의 공백 무시
# (.*);         : 등호 뒤부터 세미콜론 앞까지의 값 캡처 (그룹 2: value)
# -----------------------------------------------------------
pattern = re.compile(r'data\.(\w+)\s*=\s*(.*);')

lines = []

try:
    with open(input_file, "r") as f:
        for line in f:
            # 공백 제거 후 매칭 시도
            line = line.strip()
            match = pattern.search(line)

            if match:
                field_name = match.group(1) # 예: f1, fxxxx
                value = match.group(2)      # 예: 123, "string", true

                # 변환 형식: message->set_f1(123);
                new_line = f"  {cpp_obj_name}->set_{field_name}({value});"
                lines.append(new_line)

    # -----------------------------------------------------------
    # 결과 파일 생성
    # -----------------------------------------------------------
    function_body = "\n".join(lines)

    # 요청하신 함수 시그니처와 바디 결합
    output_code = f"""int M1_Set_F1(M1* message, M1* other_message, std::stringstream* serialized) {{
{function_body}

  return 0;
}}
"""

    with open(output_file, "w") as f:
        f.write(output_code)

    print(f"SUCCESS: {output_file} generated with {len(lines)} setters.")

except FileNotFoundError:
    print(f"ERROR: '{input_file}' file not found. Please create the file with your 'data.fx = ...' code.")
