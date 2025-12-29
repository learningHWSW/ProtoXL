#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_wrapper.py (FPGA wrapper generator - Modified Header Layout)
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
                        messages[current].append((_qual, typ, name, int(num)))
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
    
    string_types = ["string", "bytes"]
    varint_types = ["int32", "int64", "uint32", "uint64", "sint32", "sint64", "bool", "Enum"]
    fixed64_types = ["double", "fixed64", "sfixed64"]
    fixed32_types = ["float", "fixed32", "sfixed32"]
    
    # Estimate size logic
    est_size = 1024
    for qual, typ, _, _ in fields:
        if qual == "repeated":
            est_size += 1024 
        elif typ in string_types:
            est_size += 100000
        else:
            est_size += 32

    # 1. Prepare Header Variables
    member_vars = []

    for qual, typ, name, fnum in fields:
        header_ftype = 0
        header_varint_type = TYPE_MAP[typ][1] if typ in TYPE_MAP else 0
        
        is_repeated = (qual == "repeated")
        
        if is_repeated:
            header_ftype = 2
        elif typ in string_types:
            header_ftype = 2
        elif typ in varint_types:
            header_ftype = 0
        elif typ in fixed64_types:
            header_ftype = 1
        elif typ in fixed32_types:
            header_ftype = 5
        
        # --- [º¯°æµÊ] Header Layout Calculation ---
        # Byte 0: Present (1)
        # Byte 1: FType
        # Byte 2: Varint Type
        # Byte 3: Field Num (Low)
        # Byte 4: Field Num (High)
        # Byte 5: Len (Low) - default 0, filled dynamically
        # Byte 6: Len (High) - default 0, filled dynamically
        # Byte 7: Reserved (0)
        
        header_val = (1) | \
                     (header_ftype << 8) | \
                     (header_varint_type << 16) | \
                     ((fnum & 0xFF) << 24) | \
                     (((fnum >> 8) & 0xFF) << 32)
        # Bytes 5,6,7 are zeroed in the static const

        member_vars.append(f'    static constexpr uint64_t header_for_{name} = {header_val}ULL;')
        
    # Class Definition
    cls.append(f'class FPGA_Friendly_{msg_name} ' + '{')
    cls.append('public:')
    cls.append('    static constexpr size_t BLOCK_SIZE      = 32;')
    cls.append('    static constexpr size_t HEADER_OFFSET   = 8;')
    cls.append(f'    static constexpr size_t INITIAL_ALLOC_SIZE = {est_size};')
    cls.append('    static constexpr size_t DEFAULT_GF      = 10;')
    cls.append('')
    
    if member_vars:
        cls.extend(member_vars)
        cls.append('')

    # [Inner Class] DynBuf
    cls.append('    struct DynBuf {')
    cls.append('        uint8_t* data = nullptr;')
    cls.append('        size_t size = 0;')
    cls.append('        size_t capacity = 0;')
    cls.append('        size_t growth_factor = DEFAULT_GF;')
    cls.append('')
    cls.append('        DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), growth_factor(gf) {')
    cls.append('            data = new uint8_t[capacity];')
    cls.append('        }')
    cls.append('        ~DynBuf() { delete[] data; }')
    cls.append('        void reserve(size_t n) {')
    cls.append('            if (n <= capacity) return;')
    cls.append('            size_t new_cap = capacity;')
    cls.append('            if (new_cap == 0) new_cap = 1024;')
    cls.append('            while (new_cap < n) {')
    cls.append('                size_t next_cap = new_cap * growth_factor;')
    cls.append('                if (next_cap < new_cap) { new_cap = n; break; }')
    cls.append('                new_cap = next_cap;')
    cls.append('            }')
    cls.append('            uint8_t* newbuf = new uint8_t[new_cap];')
    cls.append('            if (size > 0) {')
    cls.append('                memcpy(newbuf, data, size);')
    cls.append('            }')
    cls.append('            delete[] data;')
    cls.append('            data = newbuf;')
    cls.append('            capacity = new_cap;')
    cls.append('        }')
    cls.append('    };')
    
    cls.append('')
    cls.append('    DynBuf flat_buf;')
    cls.append('    size_t tmp_off = BLOCK_SIZE;')
    cls.append('    uint8_t* cursor = nullptr;')
    cls.append('')

    # Constructor
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(size_t gf = DEFAULT_GF) ')
    cls.append(f'        : flat_buf(gf, INITIAL_ALLOC_SIZE) {{')
    cls.append('        cursor = flat_buf.data + tmp_off;')
    cls.append('    }')
    cls.append('')

    # Field Setters
    for qual, typ, name, fnum in fields:
        if typ not in TYPE_MAP: continue
        cpp_type, _ = TYPE_MAP[typ]
        
        # 1. REPEATED FIELDS
        if qual == "repeated":
            if typ in string_types:
                # Repeated Strings
                cls.append(f'    // [Repeated String] Field: {name}')
                cls.append(f'    void set_{name}(const std::vector<std::string>& vals) {{')
                cls.append('        size_t total_payload_size = 0;')
                cls.append('        for(const auto& s : vals) total_payload_size += (2 + s.size());') # 2 bytes for len prefix
                cls.append('')
                cls.append('        tmp_off = cursor - flat_buf.data;')
                cls.append('        size_t ro = tmp_off;')
                cls.append('        size_t needed_size = HEADER_OFFSET + total_payload_size;')
                cls.append('        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;')
                cls.append('')
                cls.append('        if (ro + aligned_size > flat_buf.capacity) {')
                cls.append('            flat_buf.reserve(ro + aligned_size);')
                cls.append('            cursor = flat_buf.data + tmp_off;')
                cls.append('        }')
                cls.append('')
                cls.append('        // Prepare Header: Byte 5,6 gets length')
                cls.append(f'       uint64_t head = header_for_{name};')
                cls.append('        uint32_t t_len = (uint32_t)total_payload_size;')
                cls.append('        // Shift 40 bits = Byte 5 start')
                cls.append('        head |= ((uint64_t)(t_len & 0xFFFF) << 40);')
                cls.append('')
                cls.append(f'       memcpy(&flat_buf.data[ro], &head, 8);')
                cls.append('')
                cls.append('        size_t current_pos = ro + HEADER_OFFSET;')
                cls.append('        for(const auto& s : vals) {')
                cls.append('            uint16_t s_len = (uint16_t)s.size();')
                cls.append('            memcpy(&flat_buf.data[current_pos], &s_len, 2);')
                cls.append('            current_pos += 2;')
                cls.append('            if (s_len > 0) memcpy(&flat_buf.data[current_pos], s.data(), s_len);')
                cls.append('            current_pos += s_len;')
                cls.append('        }')
                cls.append('')
                cls.append('        cursor += aligned_size;')
                cls.append('    }')
            else:
                # Repeated Scalars
                cls.append(f'    // [Repeated {typ}] Field: {name}')
                cls.append(f'    void set_{name}(const std::vector<{cpp_type}>& vals) {{')
                cls.append(f'        size_t item_size = {get_type_size(cpp_type)};')
                cls.append('        size_t total_payload_size = vals.size() * item_size;')
                cls.append('')
                cls.append('        tmp_off = cursor - flat_buf.data;')
                cls.append('        size_t ro = tmp_off;')
                cls.append('        size_t needed_size = HEADER_OFFSET + total_payload_size;')
                cls.append('        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;')
                cls.append('')
                cls.append('        if (ro + aligned_size > flat_buf.capacity) {')
                cls.append('            flat_buf.reserve(ro + aligned_size);')
                cls.append('            cursor = flat_buf.data + tmp_off;')
                cls.append('        }')
                cls.append('')
                cls.append(f'       uint64_t head = header_for_{name};')
                cls.append('        uint32_t t_len = (uint32_t)total_payload_size;')
                cls.append('        // Shift 40 bits = Byte 5 start')
                cls.append('        head |= ((uint64_t)(t_len & 0xFFFF) << 40);')
                cls.append('')
                cls.append(f'       memcpy(&flat_buf.data[ro], &head, 8);')
                cls.append('')
                cls.append('        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);')
                cls.append('')
                cls.append('        cursor += aligned_size;')
                cls.append('    }')
            cls.append('')

        # 2. SCALAR FIELDS
        else:
            if typ in string_types:
                # Strings (Must preserve length in header)
                cls.append(f'    // [String] Field: {name}')
                cls.append(f'    void set_{name}(const char* s_ptr, size_t s_len) {{')
                cls.append('        tmp_off = cursor - flat_buf.data;')
                cls.append('        size_t ro = tmp_off;')
                cls.append('        size_t needed_size = HEADER_OFFSET + s_len;')
                cls.append('        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;')
                cls.append('        if (ro + aligned_size > flat_buf.capacity) {')
                cls.append('            flat_buf.reserve(ro + aligned_size);')
                cls.append('            cursor = flat_buf.data + tmp_off;')
                cls.append('        }')
                cls.append('')
                cls.append(f'       uint64_t head = header_for_{name};')
                cls.append('        // Length goes into Bytes 5 and 6 (Shift 40)')
                cls.append('        head |= ((uint64_t)(s_len & 0xFFFF) << 40);')
                cls.append('')
                cls.append(f'       memcpy(&flat_buf.data[ro], &head, 8);')
                cls.append('        memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);')
                cls.append('        cursor += aligned_size;')
                cls.append('    }')
                cls.append('')
                
            else:       
                # Single Scalars
                size_literal = get_type_size(cpp_type)
                cls.append(f'    // [{typ}] Field: {name}')
                cls.append(f'    void set_{name}({cpp_type} v) {{')
                cls.append('        // Bytes 0-7: Header (Length is 0 for scalars)')
                cls.append(f'        memcpy(cursor, &header_for_{name}, 8);')
                cls.append('        // Bytes 8+: Data (d0, d1 region)')
                cls.append(f'        memcpy(cursor + 8, &v, {size_literal});')
                cls.append('        cursor += BLOCK_SIZE;')
                cls.append('    }')
                cls.append('')
        
    # Utilities
    cls.append('    void print_stats() const {')
    cls.append(f'        printf("=== Stats for {msg_name} ===\\n");')
    cls.append('        printf("    [Memory] Capacity      : %zu bytes\\n", flat_buf.capacity);')
    cls.append('        printf("    [Memory] Used Size     : %zu bytes\\n", (size_t)(cursor - flat_buf.data));')
    cls.append('        printf("========================================\\n");')
    cls.append('    }')
    cls.append('')
    cls.append('    const uint8_t* data() const { return flat_buf.data; }')
    cls.append('    size_t size() const { return cursor - flat_buf.data; }')
    cls.append('    size_t total_blocks() const {')
    cls.append('        return ((cursor - flat_buf.data) / BLOCK_SIZE);')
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
