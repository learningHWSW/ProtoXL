#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_wrapper.py (FPGA wrapper generator, string/bytes friendly)
- Modified to support 'repeated' fields with contiguous memory layout.
- Aligns header structure with provided design specifications.
"""

import re
import sys
from textwrap import dedent

# Map proto type -> (C++ type, varint type)
TYPE_MAP = {
    # --- Varint Types (ftype=0) ---
    "int32":  ("int32_t", 2),
    "int64":  ("int64_t", 3),
    "uint32": ("uint32_t", 0),
    "uint64": ("uint64_t", 1),
    "sint32": ("int32_t", 4),
    "sint64": ("int64_t", 5),
    "bool":   ("bool", 6),
    "Enum":   ("int32_t", 7),
    # --- String Types (ftype=2) ---
    "string": ("std::string", 0),
    "bytes":  ("std::string", 0),
    
    # --- Fixed64 Types (ftype=1) ---
    "double":   ("double", 0),
    "fixed64":  ("uint64_t", 0),
    "sfixed64": ("int64_t", 0),

    # --- Fixed32 Types (ftype=5) ---
    "float":    ("float", 0),
    "fixed32":  ("uint32_t", 0),
    "sfixed32": ("int32_t", 0),
}

# Regex to capture qualifier (repeated/optional/required)
FIELD_DECL_RE = re.compile(
    r'^(optional|required|repeated)\s+([A-Za-z0-9_]+)\s+([A-Za-z0-9_]+)\s*=\s*([0-9]+)\s*;'
)

def get_type_size(cpp_type):
    if "64" in cpp_type or cpp_type == "double":
        return "8"
    elif "32" in cpp_type or cpp_type == "float" or cpp_type == "Enum":
        return "4"
    elif cpp_type == "bool":
        return "1"
    else:
        return f"sizeof({cpp_type})" 
        
def parse_proto(proto_path):
    """Parse proto file and extract message->fields including qualifier"""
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
                    qual, typ, name, num = m.groups()
                    if typ in TYPE_MAP:
                        # Storing (qualifier, type, name, field_num)
                        messages[current].append((qual, typ, name, int(num)))
    return messages

def gen_header_preamble():
    return dedent(r'''
    #pragma once
    #include <cstdint>
    #include <vector>
    #include <cstring>
    #include <string>
    #include <iostream>

    // FPGA Friendly Header Layout Constants
    ''')


def gen_wrapper(msg_name, fields):
    cls = []
    
    string_types = ["string", "bytes"]
    varint_types = ["int32", "int64", "uint32", "uint64", "sint32", "sint64", "bool", "Enum"]
    fixed64_types = ["double", "fixed64", "sfixed64"]
    fixed32_types = ["float", "fixed32", "sfixed32"]
    
    # Estimate size logic
    est_size = 0
    for qual, typ, _, _ in fields:
        if qual == "repeated":
            est_size += 1024 # Buffer for repeated
        elif typ in string_types:
            est_size += 100000
        else:
            est_size += 32


    # 1. Prepare Header Variables
    member_vars = []

    for qual, typ, name, fnum in fields:
        header_ftype = 0
        header_varint_type = TYPE_MAP[typ][1] if typ in TYPE_MAP else 0
        
        if typ in varint_types: header_ftype = 0
        elif typ in fixed64_types: header_ftype = 1
        elif typ in string_types: header_ftype = 2
        elif typ in fixed32_types: header_ftype = 5

        is_repeated = 1 if qual == "repeated" else 0

        # === New Header Layout per Image 39048b ===
        # [0] present (1 bit)
        # [1..3] ftype (3 bit)
        # [4..7] varint_type (4 bit)
        # [8..23] field_num (16 bit)
        # [24] is_repeated (1 bit)
        
        header_val = (1) | \
                     (header_ftype << 1) | \
                     (header_varint_type << 4) | \
                     (fnum << 8) | \
                     (is_repeated << 24)

        member_vars.append(f'    static constexpr uint32_t header_for_{name} = {header_val};')

    # Class Definition
    cls.append(f'class FPGA_Friendly_{msg_name} ' + '{')
    cls.append('public:')
    cls.append('    static constexpr size_t BLOCK_SIZE      = 32;')
    cls.append('    static constexpr size_t HEADER_OFFSET   = 8; ')
    cls.append(f'    static constexpr size_t INITIAL_ALLOC_SIZE = {est_size};')
    cls.append('    static constexpr size_t DEFAULT_GF      = 10;')
    cls.append('')
    
    if member_vars:
        cls.extend(member_vars)
        cls.append('')

    # ------------------------------------------------------------------
    # [Inner Class] DynBuf (Same as before)
    # ------------------------------------------------------------------
    cls.append(dedent('''
    struct DynBuf {
        uint8_t* data = nullptr;
        size_t size = 0;
        size_t capacity = 0;
        size_t growth_factor = DEFAULT_GF;
        size_t memcpy_cnt = 0;
        size_t realloc_cnt = 0;

        DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), growth_factor(gf) {
            data = new uint8_t[capacity];
        }
        ~DynBuf() { delete[] data; }
        void reserve(size_t n) {
            if (n <= capacity) return;
            realloc_cnt++;
            size_t new_cap = capacity;
            if (new_cap == 0) new_cap = 1024;
            while (new_cap < n) {
                size_t next_cap = new_cap * growth_factor;
                if (next_cap < new_cap) { new_cap = n; break; }
                new_cap = next_cap;
            }
            uint8_t* newbuf = new uint8_t[new_cap];
            if (size > 0) {
                memcpy_cnt++;
                memcpy(newbuf, data, size);
            }
            delete[] data;
            data = newbuf;
            capacity = new_cap;
        }
    };
    '''))
    
    cls.append('    DynBuf flat_buf;')
    cls.append('    size_t tmp_off = BLOCK_SIZE;')
    cls.append('    uint8_t* cursor = nullptr;')
    cls.append('    size_t total_memcpy_cnt = 0;')
    cls.append('')

    # ------------------------------------------------------------------
    # Constructor
    # ------------------------------------------------------------------
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(size_t gf = DEFAULT_GF) ')
    cls.append(f'        : flat_buf(gf, INITIAL_ALLOC_SIZE) {{')
    cls.append('        cursor = flat_buf.data + tmp_off;')
    cls.append('    }')
    cls.append('')
    
    # ------------------------------------------------------------------
    # Field Setters
    # ------------------------------------------------------------------
    for qual, typ, name, fnum in fields:
        if typ not in TYPE_MAP: continue
        cpp_type, _ = TYPE_MAP[typ]
        
        # 1. REPEATED FIELDS
        if qual == "repeated":
            if typ in string_types:
                # Repeated Strings
                # Format: [Header(4B)][TotalLen(4B)] -> [Len(4B)][Data]...[Len(4B)][Data]
                cls.append(f'    // [Repeated String] Field: {name}')
                cls.append(f'    void set_{name}(const std::vector<std::string>& vals) {{')
                cls.append('        size_t total_payload_size = 0;')
                cls.append('        for(const auto& s : vals) total_payload_size += (4 + s.size());')
                cls.append('')
                cls.append('        tmp_off = cursor - flat_buf.data;')
                cls.append('        size_t ro = tmp_off;')
                cls.append('        size_t needed_size = HEADER_OFFSET + total_payload_size;')
                cls.append('        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;')
                cls.append('        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);')
                cls.append('')
                cls.append('        // 1. Write Meta (Word 0)')
                cls.append(f'        memcpy(&flat_buf.data[ro], &header_for_{name}, 4);')
                cls.append('')
                cls.append('        // 2. Write Total Length (Word 1)')
                cls.append(f'        uint32_t t_len = (uint32_t)total_payload_size;')
                cls.append('        memcpy(&flat_buf.data[ro + 4], &t_len, 4);')
                cls.append('')
                cls.append('        // 3. Write Data (Tag, len, val, len, val...)')
                cls.append('        size_t current_pos = ro + HEADER_OFFSET;')
                cls.append('')
                cls.append('        total_memcpy_cnt+=2;')
                cls.append('        for(const auto& s : vals) {')
                cls.append('            uint16_t s_len = (uint16_t)s.size();')
                cls.append('            memcpy(&flat_buf.data[current_pos], &s_len, 2);')
                cls.append('            current_pos += 2;')
                cls.append('            if (s_len > 0) memcpy(&flat_buf.data[current_pos], s.data(), s_len);')
                cls.append('            total_memcpy_cnt++;')
                cls.append('            current_pos += s_len;')
                cls.append('        }')
                cls.append('')
                cls.append('        tmp_off += aligned_size;')
                cls.append('        flat_buf.size = tmp_off;')
                cls.append('        cursor = flat_buf.data + tmp_off;')
                cls.append('    }')
            else:
                # Repeated Scalars (Varint/Fixed)
                # Format: [Header(4B)][TotalLen(4B)] -> [Value][Value][Value]...
                cls.append(f'    // [Repeated {typ}] Field: {name}')
                cls.append(f'    void set_{name}(const std::vector<{cpp_type}>& vals) {{')
                cls.append(f'        size_t item_size = {get_type_size(cpp_type)};')
                cls.append('        size_t total_payload_size = vals.size() * item_size;')
                cls.append('')
                cls.append('        tmp_off = cursor - flat_buf.data;')
                cls.append('        size_t ro = tmp_off;')
                cls.append('        size_t needed_size = HEADER_OFFSET + total_payload_size;')
                cls.append('        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;')
                cls.append('        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);')
                cls.append('')
                cls.append('        // 1. Write Meta (Word 0)')
                cls.append(f'       memcpy(&flat_buf.data[ro], &header_for_{name}, 4);')
                cls.append('')
                cls.append('        // 2. Write Total Length (Word 1)')
                cls.append(f'       uint32_t t_len = (uint32_t)total_payload_size;')
                cls.append('        memcpy(&flat_buf.data[ro + 4], &t_len, 4);')
                cls.append('')
                cls.append('        // 3. Write Data Contiguously')
                cls.append('        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);')
                cls.append('')
                cls.append('            total_memcpy_cnt+=3;')
                cls.append('')
                cls.append('        tmp_off += aligned_size;')
                cls.append('        flat_buf.size = tmp_off;')
                cls.append('        cursor = flat_buf.data + tmp_off;')
                cls.append('    }')
            cls.append('')

        # 2. SCALAR FIELDS (optional, reqired)
        else:
            if typ in string_types:
                cls.append(f'    // [String] Field: {name}')
                cls.append(f'    void set_{name}(const char* s_ptr, size_t s_len) {{')
                cls.append('        tmp_off = cursor - flat_buf.data;')
                cls.append('        size_t ro = tmp_off;')
                cls.append('        size_t needed_size = HEADER_OFFSET + s_len;')
                cls.append('        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;')
                cls.append('        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);')
                cls.append('')
                cls.append(f'        memcpy(&flat_buf.data[ro], &header_for_{name}, 4);')
                cls.append('         uint32_t store_len = s_len;')
                cls.append('         memcpy(&flat_buf.data[ro + 4], &store_len, 4);')
                cls.append('')
                cls.append('         memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);')
                cls.append('')
                cls.append('        total_memcpy_cnt+=3;')
                cls.append('        tmp_off += aligned_size;')
                cls.append('        flat_buf.size = tmp_off;')
                cls.append('        cursor = flat_buf.data + tmp_off;')
                cls.append('    }')
                cls.append('')
            else:     
                size_literal = get_type_size(cpp_type)             
                cls.append(f'    // [{typ}] Field: {name}')
                cls.append(f'    void set_{name}({cpp_type} v) {{')
                cls.append('        tmp_off = cursor - flat_buf.data;')
                cls.append('        size_t ro = tmp_off;')
                cls.append(f'        memcpy(&flat_buf.data[ro], &header_for_{name}, 4);')
                cls.append(f'        memcpy(&flat_buf.data[ro + 8], &v, {size_literal});')
                cls.append('        total_memcpy_cnt += 2;')
                cls.append('        tmp_off += BLOCK_SIZE;')
                cls.append('        flat_buf.size = tmp_off;')
                cls.append('        cursor = flat_buf.data + tmp_off;')
                cls.append('    }')
                cls.append('')
        
    # ------------------------------------------------------------------
    # Utilities
    # ------------------------------------------------------------------
    cls.append('    void print_stats() const {')
    cls.append(f'        printf("=== Stats for {msg_name} ===\\n");')
    cls.append('        printf("    [Memory] Capacity      : %zu bytes\\n", flat_buf.capacity);')
    cls.append('        printf("    [Memory] Used Size     : %zu bytes\\n", (size_t)(cursor - flat_buf.data));')
    cls.append('        printf("    [Perf]   Memcpy Calls  : %zu\\n", flat_buf.memcpy_cnt + total_memcpy_cnt);')
    cls.append('        printf("========================================\\n");')
    cls.append('    }')
    cls.append('')
    cls.append('    const uint8_t* data() const { return flat_buf.data; }')
    cls.append('    size_t size() const { return cursor - flat_buf.data; }')
    cls.append('    size_t total_blocks() const {')
    cls.append('        return ((cursor - flat_buf.data) / BLOCK_SIZE) - 1;')
    cls.append('    }')
    cls.append('};')
    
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