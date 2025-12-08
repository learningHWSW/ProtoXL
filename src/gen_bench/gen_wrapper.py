#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_wrapper.py (FPGA wrapper generator, string/bytes friendly)
- Generates FPGA-friendly C++ flat buffer wrappers from proto files
- Supports int/bool/uint types (8B) and string/bytes types
- Both string and bytes are handled as std::string
"""

import re
import sys
from textwrap import dedent

# Map proto type -> (C++ type, varint type)
TYPE_MAP = {
    "int32":  ("int32_t", 2),
    "int64":  ("int64_t", 3),
    "uint32": ("uint32_t", 0),
    "uint64": ("uint64_t", 1),
    "sint32": ("int32_t", 4),
    "sint64": ("int64_t", 5),
    "bool":   ("bool", 6),
    "Enum":   ("int32_t", 7),
    "string": ("std::string", 8),
    "bytes":  ("std::string", 9),
}

FIELD_DECL_RE = re.compile(
    r'^(optional|required|repeated)\s+([A-Za-z0-9_]+)\s+([A-Za-z0-9_]+)\s*=\s*([0-9]+)\s*;'
)

def parse_proto(proto_path):
    """Parse proto file and extract message->fields"""
    messages = {}
    current = None
    with open(proto_path, 'r', encoding='utf-8') as f:
        for raw in f:
            line = raw.strip()
            if not line or line.startswith('//'):
                continue
            if line.startswith('message '):
                parts = line.split()
                if len(parts) >= 2:
                    current = parts[1].strip('{').strip()
                    messages[current] = []
                continue
            if current and line.startswith('}'):
                current = None
                continue
            if current:
                m = FIELD_DECL_RE.match(line)
                if m:
                    _qual, typ, name, num = m.groups()
                    if typ in TYPE_MAP:
                        messages[current].append((typ, name, int(num)))
    return messages

def gen_header_preamble():
    return dedent(r'''
    #pragma once
    #include <cstdint>
    #include <vector>
    #include <cstring>
    #include <string>
    #include <iostream>

    enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };
    ''')


def gen_wrapper(msg_name, fields):
    cls = []
    
    cls.append('#include <cstdio>')
    cls.append('#include <cstring>')
    cls.append('#include <cstdint>')
    cls.append('#include <string>')
    cls.append('')

    # ----------------------------------------------------------------------
    # DynBuf
    # ----------------------------------------------------------------------
    cls.append('class DynBuf {')
    cls.append('public:')
    cls.append('    uint8_t* data = nullptr;')
    cls.append('    size_t size = 0;')
    cls.append('    size_t capacity = 0;')
    cls.append('    size_t growth_factor = 1;')
    
    cls.append('    size_t memcpy_cnt = 0;') 
    cls.append('    size_t realloc_cnt = 0;') 
    # [추가] 총 몇 개의 단위(Unit)만큼 확장되었는지 누적하는 변수
    cls.append('    size_t total_expanded_units = 0;')
    cls.append('')
    
    cls.append('    DynBuf(size_t initial = 256, size_t gf = 1) : growth_factor(gf) {')
    cls.append('        if (growth_factor < 1) growth_factor = 1;')
    cls.append('        size_t unit = 1024 * growth_factor;')
    cls.append('        capacity = ((initial + unit - 1) / unit) * unit;')
    cls.append('        data = new uint8_t[capacity];')
    cls.append('    }')
    cls.append('')
    cls.append('    ~DynBuf() { delete[] data; }')
    cls.append('')
    
    cls.append('    void reserve(size_t n) {')
    cls.append('        if (n <= capacity) return;')
    cls.append('')
    cls.append('        realloc_cnt++;')
    cls.append('')
    cls.append('        size_t unit = 1024 * growth_factor;')
    cls.append('        size_t new_cap = ((n + unit - 1) / unit) * unit;')
    cls.append('')
  
    cls.append('        if (new_cap > capacity) {')
    cls.append('            size_t diff = new_cap - capacity;')
    cls.append('            total_expanded_units += (diff / unit);')
    cls.append('        }')
    cls.append('')
    cls.append('        uint8_t* newbuf = new uint8_t[new_cap];')
    cls.append('')
    cls.append('        if (size > 0) {')
    cls.append('            memcpy_cnt++;')
    cls.append('            memcpy(newbuf, data, size);')
    cls.append('        }')
    cls.append('')
    cls.append('        delete[] data;')
    cls.append('        data = newbuf;')
    cls.append('        capacity = new_cap;')
    cls.append('    }')
    cls.append('')
    cls.append('    void resize(size_t n) {')
    cls.append('        reserve(n);')
    cls.append('        size = n;')
    cls.append('    }')
    cls.append('};')
    cls.append('')
    
    # ----------------------------------------------------------------------
    # FPGA_Friendly_<msg>
    # ----------------------------------------------------------------------
    cls.append(f'class FPGA_Friendly_{msg_name} ' + '{')
    cls.append('public:')
    cls.append('    DynBuf flat_buf;')
    cls.append('    size_t memcpy_cnt = 0;')
    cls.append('')
    
    cls.append('    static constexpr size_t HDR = 32;')
    cls.append('    static constexpr size_t STR_SLOT = 1024;')
    cls.append('')
    
    cls.append('    void tracked_memcpy(void* dest, const void* src, size_t n) {')
    cls.append('        if (n > 0) {')
    cls.append('            memcpy_cnt++;')
    cls.append('            memcpy(dest, src, n);')
    cls.append('        }')
    cls.append('    }')
    cls.append('')

    for typ, name, fnum in fields:
        cls.append(f'    size_t blk_count_for_{name} = 0;')
    cls.append('')
    
    # Constructor
    string_fields = [name for typ, name, _ in fields if typ in ["string", "bytes"]]
    total_string_slots = len(string_fields) * 1024 + 32
    
    cls.append(f'    FPGA_Friendly_{msg_name}(size_t gf = 1) : flat_buf(HDR + {total_string_slots}, gf) {{}}')
    cls.append('')
    
    cls.append('    size_t tmp_off = HDR;')
    cls.append('')
    
    # ---- set_<field> methods (동일) ----
    for typ, name, fnum in fields:
        if typ in ["string", "bytes"]:
            cls.append(f'    void set_{name}(const std::string &s) {{')
            cls.append('        size_t ro = tmp_off;')
            cls.append('        size_t len = s.size();')
            cls.append('')
            cls.append('        if (len > STR_SLOT) flat_buf.reserve(ro + 32 + len);')
            cls.append('')
            cls.append('        flat_buf.data[ro + 0] = 1;')
            cls.append('        flat_buf.data[ro + 1] = 2;') 
            cls.append('')
            cls.append('        size_t first_len = (len <= 24) ? len : 24;')
            cls.append('        tracked_memcpy(&flat_buf.data[ro + 8], s.data(), first_len);')
            cls.append('        ro += 32;')
            cls.append('')
            
            cls.append('        size_t offset = 24;')
            cls.append('        size_t blocks = 1;')
            cls.append('        while (offset < len) {')
            cls.append('            size_t chunk_len = (len - offset >= 32) ? 32 : (len - offset);')
            cls.append('            tracked_memcpy(&flat_buf.data[ro], s.data() + offset, chunk_len);')
            cls.append('            offset += chunk_len;')
            cls.append('            ro += 32;')
            cls.append('            blocks++;')
            cls.append('        }')
            cls.append(f'        blk_count_for_{name} = blocks;')
            cls.append('        tmp_off = ro;')
            cls.append('        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;')
            cls.append('    }')
            cls.append('')
        
        else:
            cls.append(f'    void set_{name}(int64_t v) {{')
            cls.append('        size_t ro = tmp_off;')
            cls.append('        flat_buf.reserve(ro + 32);')
            cls.append('        uint64_t tmp = v;')
            cls.append('        for (int i=0;i<8;i++) flat_buf.data[ro + 8 + i] = (tmp >> (8*i)) & 0xFF;')
            cls.append(f'        blk_count_for_{name} = 1;')
            cls.append('        tmp_off += 32;')
            cls.append('        flat_buf.size = tmp_off;')
            cls.append('    }')
            cls.append('')

    # ----------------------------------------------------------------------
    # print_stats (상세 정보 출력)
    # ----------------------------------------------------------------------
    cls.append('    void print_stats() const {')
    cls.append(f'        printf("=== Memory Stats for {msg_name} ===\\n");')
    
    # 1. Growth Factor 설정 정보
    cls.append('        printf("  [Configuration]\\n");')
    cls.append('        printf("    - Growth Factor (GF) : %zu\\n", flat_buf.growth_factor);')
    cls.append('        printf("    - Unit Size (1024*GF): %zu bytes\\n", flat_buf.growth_factor * 1024);')
    
    # 2. 실제 확장 현황 (요청하신 부분)
    cls.append('        printf("  [Expansion History]\\n");')
    cls.append('        printf("    - Expansion Events   : %zu times (Function calls)\\n", flat_buf.realloc_cnt);')
    cls.append('        printf("    - Total Units Added  : %zu units\\n", flat_buf.total_expanded_units);')
    cls.append('        printf("      (Total Added Bytes : %zu bytes)\\n", flat_buf.total_expanded_units * (flat_buf.growth_factor * 1024));')

    # 3. 최종 상태
    cls.append('        printf("  [Final Status]\\n");')
    cls.append('        printf("    - Final Capacity     : %zu bytes\\n", flat_buf.capacity);')
    cls.append('        printf("    - Memcpy Overhead    : %zu (Internal Realloc) + %zu (Data Copy) = %zu\\n", ')
    cls.append('               flat_buf.memcpy_cnt, memcpy_cnt, flat_buf.memcpy_cnt + memcpy_cnt);')
    cls.append('        printf("========================================\\n");')
    cls.append('    }')
    cls.append('')
    
    cls.append('    const uint8_t* data() const { return flat_buf.data; }')
    cls.append('    size_t size() const { return flat_buf.size; }')
    cls.append('    size_t total_blocks() const {')
    cls.append('        size_t sum = 0;')
    for typ, name, fnum in fields:
        cls.append(f'        sum += blk_count_for_{name};')
    cls.append('        return sum;')
    cls.append('    }')
    cls.append('};')
    cls.append('')
    
    return "\n".join(cls)




def generate(proto_file):
    msgs = parse_proto(proto_file)
    out = [gen_header_preamble()]
    for name, fields in msgs.items():
        out.append(gen_wrapper(name, fields))
    return '\n'.join(out)

if __name__ == '__main__':
    if len(sys.argv) != 2:
        print('Usage: python gen_wrapper.py your_message.proto')
        sys.exit(1)
    proto = sys.argv[1]
    sys.stdout.write(generate(proto))
