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
    "string": ("std::string", 8),
    "bytes":  ("std::string", 9),
    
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
    
    # Categorize fields
    string_types = ["string", "bytes"]
    scalar_types = ["int32", "int64", "uint32", "uint64", "sint32", "sint64", "bool", "Enum"]
    fixed64_types = ["double", "fixed64", "sfixed64"]
    fixed32_types = ["float", "fixed32", "sfixed32"]
    
    # Calculate est_size
    # Strings: huge estimate, Others (Varint/Fixed): 32 bytes per field
    string_fields = [name for typ, name, _ in fields if typ in string_types]
    scalar_fields = [name for typ, name, _ in fields if typ not in scalar_types]
    fixed64_fields = [name for typ, name, _ in fields if typ not in fixed64_types]
    fixed32_fields = [name for typ, name, _ in fields if typ not in fixed32_types]
    
    est_size = (len(string_fields) * 1024) + (len(scalar_fields) * 32) + (len(fixed64_fields) * 32) +(len(fixed32_fields) * 32) + 32
    
    
    
    # 1. Prepare Header Variables & Constructor Logic
    member_vars = []
    ctor_inits = []
    
    for typ, name, fnum in fields:
        if typ in string_types: continue # Skip strings for optimization

        # Calculate Header Logic (Same bitwise logic)
        header_ftype = 0
        header_varint_type = 0
        if typ in fixed64_types:
            header_ftype = 1
        elif typ in fixed32_types:
            header_ftype = 5
        else: # Varint
            _, vtype = TYPE_MAP.get(typ, ("", 0))
            header_varint_type = vtype

        header_val = (1) | (header_ftype << 8) | (header_varint_type << 16) | (fnum << 24)
        
        member_vars.append(f'    uint64_t header_for_{name};')
        ctor_inits.append(f'        header_for_{name} = {header_val};')
        
        

    # ------------------------------------------------------------------
    # Class Definition
    # ------------------------------------------------------------------
    cls.append(f'class FPGA_Friendly_{msg_name} ' + '{')
    cls.append('public:')
    cls.append('    static constexpr size_t BLOCK_SIZE      = 32;')
    cls.append('    static constexpr size_t HEADER_OFFSET   = 8;')
    cls.append('')
    cls.append(f'    static constexpr size_t INITIAL_ALLOC_SIZE = {est_size};')
    cls.append('    static constexpr size_t DEFAULT_GF      = 10;')
    cls.append('')
    
    # [Added] Pre-calculated Headers
    if member_vars:
        cls.extend(member_vars)
        cls.append('')

    # ------------------------------------------------------------------
    # DynBuf
    # ------------------------------------------------------------------
    cls.append('    struct DynBuf {')
    cls.append('        uint8_t* data = nullptr;')
    cls.append('        size_t size = 0;')
    cls.append('        size_t capacity = 0;')
    cls.append('        size_t growth_factor = DEFAULT_GF;')
    cls.append('')
    cls.append('        size_t memcpy_cnt = 0;')
    cls.append('        size_t realloc_cnt = 0;')
    cls.append('')
    cls.append('        DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), growth_factor(gf) {')
    cls.append('            data = new uint8_t[capacity];')
    cls.append('        }')
    cls.append('')
    cls.append('        ~DynBuf() { delete[] data; }')
    cls.append('')
    cls.append('        void reserve(size_t n) {')
    cls.append('            if (n <= capacity) return;')
    cls.append('            realloc_cnt++;')
    cls.append('            size_t new_cap = capacity;')
    cls.append('            if (new_cap == 0) new_cap = 1024;')
    cls.append('            while (new_cap < n) {')
    cls.append('                size_t next_cap = new_cap * growth_factor;')
    cls.append('                if (next_cap < new_cap) { new_cap = n; break; }')
    cls.append('                new_cap = next_cap;')
    cls.append('            }')
    cls.append('            uint8_t* newbuf = new uint8_t[new_cap];')
    cls.append('            if (size > 0) {')
    cls.append('                memcpy_cnt++;')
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
    cls.append('    size_t total_memcpy_cnt = 0;')
    cls.append('')
    
    for typ, name, fnum in fields:
        cls.append(f'    size_t blk_count_for_{name} = 0;')
    cls.append('')

    # [Modified] Constructor with header init
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(size_t gf = DEFAULT_GF) ')
    cls.append(f'        : flat_buf(gf, INITIAL_ALLOC_SIZE) {{')
    if ctor_inits:
        cls.extend(ctor_inits)
    cls.append('    }')
    cls.append('')
    
    
    

    # ------------------------------------------------------------------
    # Field Setters
    # ------------------------------------------------------------------
    for typ, name, fnum in fields:
        if typ not in TYPE_MAP: continue
        cpp_type, varint_type = TYPE_MAP[typ]
        
        # 1. String / Bytes (Kept original logic)
        if typ in string_types:
            cls.append(f'    // [String/Bytes] Field: {name} ({typ})')
            cls.append(f'    void set_{name}(const char* s_ptr, size_t s_len) {{')
            cls.append('        size_t ro = tmp_off;')
            cls.append('        size_t needed_size = HEADER_OFFSET + s_len;')
            cls.append('        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;')
            cls.append('        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);')
            cls.append('')
            cls.append('        flat_buf.data[ro + 0] = 1; // present')
            cls.append('        flat_buf.data[ro + 1] = 2; // ftype = 2')
            cls.append('        flat_buf.data[ro + 2] = 0; // varint_type')
            cls.append(f'        uint16_t fnum = {fnum};')
            cls.append('        flat_buf.data[ro + 3] = fnum & 0xFF;')
            cls.append('        flat_buf.data[ro + 4] = (fnum >> 8) & 0xFF;')
            cls.append('        uint16_t store_len = s_len;')
            cls.append('        flat_buf.data[ro + 5] = store_len & 0xFF;')
            cls.append('        flat_buf.data[ro + 6] = (store_len >> 8) & 0xFF;')
            cls.append('')
            cls.append('        if (s_len > 0) {')
            cls.append('            total_memcpy_cnt++;')
            cls.append('            memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);')
            cls.append('        }')
            cls.append(f'        blk_count_for_{name} = aligned_size / BLOCK_SIZE;')
            cls.append('        tmp_off += aligned_size;')
            cls.append('        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;')
            cls.append('    }')
            cls.append('')
            continue

        # [Optimized] Numeric Types (Fixed64, Fixed32, Varint)
        # Unified logic for all numeric types since header is pre-calculated
        cls.append(f'    // [{typ}] Field: {name} ({typ})')
        cls.append(f'    void set_{name}({cpp_type} v) {{')
        cls.append('        size_t ro = tmp_off;')
        cls.append('        if (ro + 32 > flat_buf.capacity) flat_buf.reserve(ro + 32);')
        cls.append('')
        cls.append(f'        memcpy(&flat_buf.data[ro], &header_for_{name}, sizeof(uint64_t));')
        cls.append(f'        memcpy(&flat_buf.data[ro + 8], &v, sizeof({cpp_type}));')
        cls.append('')
        cls.append(f'        blk_count_for_{name} = 1;')
        cls.append('        tmp_off += BLOCK_SIZE;')
        cls.append('        flat_buf.size = tmp_off;')
        cls.append('    }')
        cls.append('')
        
    # Utilities
    cls.append('    void print_stats() const {')
    cls.append(f'        printf("=== Stats for {msg_name} ===\\n");')
    cls.append('        printf("    [Memory] Capacity      : %zu bytes\\n", flat_buf.capacity);')
    cls.append('        printf("    [Memory] Used Size     : %zu bytes\\n", flat_buf.size);')
    cls.append('        printf("    [Perf]   Reallocations : %zu\\n", flat_buf.realloc_cnt);')
    cls.append('        printf("    [Perf]   Memcpy Calls  : %zu\\n", flat_buf.memcpy_cnt + total_memcpy_cnt);')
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
