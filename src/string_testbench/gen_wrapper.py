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
    
    # ------------------------------------------------------------------
    # Includes
    # ------------------------------------------------------------------
    cls.append('#include <cstdio>')
    cls.append('#include <cstring>')
    cls.append('#include <cstdint>')
    cls.append('#include <string>')
    cls.append('#include <algorithm>')
    cls.append('')

    # ------------------------------------------------------------------
    # Class Definition
    # ------------------------------------------------------------------
    cls.append(f'class FPGA_Friendly_{msg_name} ' + '{')
    cls.append('public:')
    
    # ==================================================================
    # [CENTRALIZED CONFIGURATION]
    # Control memory layout and buffer behavior from a single location.
    # ==================================================================
    cls.append('    // --> Hardware Alignment Settings')
    cls.append('    static constexpr size_t BLOCK_SIZE      = 32;   // Data alignment unit (e.g., Flit size)')
    cls.append('    static constexpr size_t HEADER_OFFSET   = 8;    // Offset for header data within a block')
    cls.append('')
    cls.append('    // --> Memory Management Settings')
    cls.append('    static constexpr size_t INIT_CAPACITY   = 1024; // Initial buffer size in bytes')
    cls.append('    static constexpr size_t DEFAULT_GF      = 10;    // Default Geometric Growth Factor')
    cls.append('    static constexpr size_t STRING_THRESHOLD= 1024; // Optimization threshold for large strings')
    cls.append('')

    # ------------------------------------------------------------------
    # [Inner Class] DynBuf
    # Custom dynamic buffer with configurable growth strategy.
    # ------------------------------------------------------------------
    cls.append('    struct DynBuf {')
    cls.append('        uint8_t* data = nullptr;')
    cls.append('        size_t size = 0;')
    cls.append('        size_t capacity = 0;')
    cls.append('        size_t growth_factor = 2; // Controlled per instance')
    cls.append('')
    cls.append('        // Diagnostics')
    cls.append('        size_t memcpy_cnt = 0;')
    cls.append('        size_t realloc_cnt = 0;')
    cls.append('')
    
    cls.append('        // Constructor: Initialize with specific growth factor')
    cls.append('        DynBuf(size_t gf) : growth_factor(gf) {')
    cls.append('            if (growth_factor < 2) growth_factor = 2; // Enforce minimum growth rate')
    cls.append('            capacity = INIT_CAPACITY;')
    cls.append('            data = new uint8_t[capacity];')
    cls.append('        }')
    cls.append('')
    cls.append('        ~DynBuf() { delete[] data; }')
    cls.append('')
    
    cls.append('        // Reserve memory: Implements Geometric Expansion')
    cls.append('        void reserve(size_t n) {')
    cls.append('            if (n <= capacity) return;')
    cls.append('')
    cls.append('            realloc_cnt++;')
    cls.append('            size_t new_cap = capacity;')
    cls.append('            if (new_cap == 0) new_cap = INIT_CAPACITY;')
    cls.append('')
    cls.append('            // Expand capacity until it fits "n"')
    cls.append('            while (new_cap < n) {')
    cls.append('                size_t next_cap = new_cap * growth_factor;')
    cls.append('                if (next_cap < new_cap) { new_cap = n; break; } // Handle overflow')
    cls.append('                new_cap = next_cap;')
    cls.append('            }')
    cls.append('')
    cls.append('            // Reallocate and migrate data')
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
    # End of Inner Class -----------------------------------------------
    
    cls.append('')
    cls.append('    // -------------------------------------------------------------')
    cls.append('    // Member Variables')
    cls.append('    // -------------------------------------------------------------')
    cls.append('    DynBuf flat_buf;')
    cls.append('    size_t tmp_off = BLOCK_SIZE; // Current write offset (skips initial block)')
    cls.append('    size_t total_memcpy_cnt = 0;')
    cls.append('')
    
    for typ, name, fnum in fields:
        cls.append(f'    size_t blk_count_for_{name} = 0;')
    cls.append('')

    # ------------------------------------------------------------------
    # Constructor
    # Allows setting a custom growth factor (e.g., Product p(10))
    # ------------------------------------------------------------------
    string_fields = [name for typ, name, _ in fields if typ in ["string", "bytes"]]
    est_size = len(string_fields) * 100000 + 32 
    
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(size_t gf = DEFAULT_GF) : flat_buf(gf) {{')
    cls.append(f'        // Pre-reserve memory to minimize early reallocations')
    cls.append(f'        flat_buf.reserve({est_size});')
    cls.append('    }')
    cls.append('')

    cls.append('    // Helper: Wrapper for memcpy to track statistics')
    cls.append('    void tracked_memcpy(void* dest, const void* src, size_t n) {')
    cls.append('        if (n > 0) {')
    cls.append('            total_memcpy_cnt++;')
    cls.append('            memcpy(dest, src, n);')
    cls.append('        }')
    cls.append('    }')
    cls.append('')

    # ------------------------------------------------------------------
    # Field Setters
    # Handles data alignment and serialization
    # ------------------------------------------------------------------
    for typ, name, fnum in fields:
        if typ in ["string", "bytes"]:
            cls.append(f'    // Setter for String/Bytes: {name}')
            cls.append(f'    void set_{name}(const std::string &s) {{')
            cls.append('        size_t ro = tmp_off;')
            cls.append('        size_t len = s.size();')
            cls.append('')
            cls.append('        // Calculate required space with alignment')
            cls.append('        size_t needed_size = HEADER_OFFSET + len;')
            cls.append('        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;')
            cls.append('')
            cls.append('        // Optimize: Reserve in advance if string is large')
            cls.append('        if (needed_size > STRING_THRESHOLD) flat_buf.reserve(ro + aligned_size);')
            cls.append('')
            cls.append('        // Write Header (Custom Protocol)')
            cls.append('        flat_buf.data[ro + 0] = 1;')
            cls.append('        flat_buf.data[ro + 1] = 2;')
            cls.append('')
            cls.append('        // Write Payload')
            cls.append('        tracked_memcpy(&flat_buf.data[ro + HEADER_OFFSET], s.data(), len);')
            cls.append('')
            cls.append('        // Update State')
            cls.append(f'        blk_count_for_{name} = aligned_size / BLOCK_SIZE;')
            cls.append('        tmp_off += aligned_size;')
            cls.append('        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;')
            cls.append('    }')
            cls.append('')
        else:
            cls.append(f'    // Setter for Integer: {name}')
            cls.append(f'    void set_{name}(int64_t v) {{')
            cls.append('        size_t ro = tmp_off;')
            cls.append('        flat_buf.reserve(ro + BLOCK_SIZE);')
            cls.append('')
            cls.append('        // Serialize integer (Little Endian)')
            cls.append('        uint64_t tmp = v;')
            cls.append('        for (int i=0; i<8; i++) flat_buf.data[ro + HEADER_OFFSET + i] = (tmp >> (8*i)) & 0xFF;')
            cls.append('')
            cls.append(f'        blk_count_for_{name} = 1;')
            cls.append('        tmp_off += BLOCK_SIZE;')
            cls.append('        flat_buf.size = tmp_off;')
            cls.append('    }')
            cls.append('')

    # ------------------------------------------------------------------
    # Utilities: Stats & Accessors
    # ------------------------------------------------------------------
    cls.append('    void print_stats() const {')
    cls.append(f'        printf("=== Stats for {msg_name} ===\\n");')
    cls.append('        printf("    [Config] Growth Factor : x%zu\\n", flat_buf.growth_factor);')
    cls.append('        printf("    [Memory] Capacity      : %zu bytes\\n", flat_buf.capacity);')
    cls.append('        printf("    [Memory] Used Size     : %zu bytes\\n", flat_buf.size);')
    cls.append('        printf("    [Perf]   Reallocations : %zu\\n", flat_buf.realloc_cnt);')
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
