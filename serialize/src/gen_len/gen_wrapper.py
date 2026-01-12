#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_wrapper3.py 
(Hybrid: Shared Buffer Structure + Extreme Performance Optimization)
Fixed for 16-Byte Aligned Input Architecture (FPGA)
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
    "string": ("std::string", 0),
    "bytes":  ("std::string", 0),
    "double":   ("double", 0),
    "fixed64":  ("uint64_t", 0),
    "sfixed64": ("int64_t", 0),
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
                    messages[current].append((_qual, typ, name, int(num)))
    return messages

def gen_header_preamble():
    # [Optimization] malloc/realloc + Inline + Branch Prediction
    return dedent(r'''
    #pragma once
    #include <cstdint>
    #include <vector>
    #include <cstring>
    #include <string>
    #include <iostream>
    #include <cstdlib>
    #include <algorithm>

    // Compiler hints for performance
    #if defined(__GNUC__) || defined(__clang__)
        #define LIKELY(x)   __builtin_expect(!!(x), 1)
        #define UNLIKELY(x) __builtin_expect(!!(x), 0)
        #define FORCE_INLINE __attribute__((always_inline)) inline
    #else
        #define LIKELY(x)   (x)
        #define UNLIKELY(x) (x)
        #define FORCE_INLINE inline
    #endif

    enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };

    // [Global Shared Buffer - Extreme Optimization Edition]
    struct DynBuf {
        uint8_t* data;
        size_t capacity;
        size_t offset; // Current write position
        size_t growth_factor;

        DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), offset(0), growth_factor(gf) {
            // Use malloc for speed (no initialization overhead)
            data = (uint8_t*)std::malloc(capacity);
            if (!data) {
                std::cerr << "DynBuf: Memory allocation failed" << std::endl;
                exit(1);
            }
        }
        
        ~DynBuf() { 
            if(data) std::free(data); 
        }

        // Slow path: separated to keep alloc small and inlinable
        void grow(size_t required_size) {
            size_t new_cap = capacity;
            if (new_cap == 0) new_cap = 1024;
            
            while (new_cap < required_size) {
                size_t next_cap = new_cap * growth_factor;
                if (next_cap < new_cap) { new_cap = required_size; break; } // Overflow check
                new_cap = next_cap;
            }

            // realloc is usually faster than new + memcpy + delete
            uint8_t* new_data = (uint8_t*)std::realloc(data, new_cap);
            if (UNLIKELY(!new_data)) {
                std::cerr << "DynBuf: Reallocation failed" << std::endl;
                exit(1);
            }
            data = new_data;
            capacity = new_cap;
        }

        void reserve(size_t n) {
             if (n > capacity) grow(n);
        }

        // [HOT PATH] Returns pointer to current write head and advances
        // This function will be pasted directly into the caller code (Inlining)
        FORCE_INLINE uint8_t* alloc(size_t size) {
            // Predict that resize is NOT needed
            if (UNLIKELY(offset + size > capacity)) {
                grow(offset + size);
            }
            uint8_t* ptr = data + offset;
            offset += size;
            return ptr;
        }

        // Returns pointer without advancing (for direct manual writes)
        FORCE_INLINE uint8_t* current() const {
            return data + offset;
        }
        
        FORCE_INLINE void advance(size_t size) {
            offset += size;
        }
    };
    ''')

def gen_wrapper(msg_name, fields, known_messages):
    cls = []
    
    string_types = ["string", "bytes"]
    
    # Estimate size logic
    est_size = 1024
    for qual, typ, _, _ in fields:
        if qual == "repeated": est_size += 2048 
        elif typ in string_types: est_size += 100000
        else: est_size += 32

    # Prepare Header Variables
    member_vars = []
    for qual, typ, name, fnum in fields:
        header_ftype = 0
        header_varint_type = 0
        
        if typ in TYPE_MAP:
            _, v_type = TYPE_MAP[typ]
            header_varint_type = v_type
            if typ in string_types: header_ftype = 2 
            elif "fixed64" in typ or "double" in typ: header_ftype = 1 
            elif "fixed32" in typ or "float" in typ: header_ftype = 5 
            else: header_ftype = 0 
        elif typ in known_messages:
            header_ftype = 2 
            header_varint_type = 0
        
        header_val = (1) | (header_ftype << 8) | (header_varint_type << 16) | \
                     ((fnum & 0xFF) << 24) | (((fnum >> 8) & 0xFF) << 32)

        member_vars.append(f'    static constexpr uint64_t header_for_{name} = {header_val}ULL;')
        
    # Class Definition
    cls.append(f'class FPGA_Friendly_{msg_name} ' + '{')
    cls.append('public:')
    # [CHANGE 1] BLOCK_SIZE reduced to 16 Bytes
    cls.append('    static constexpr size_t BLOCK_SIZE = 16;')
    cls.append('    static constexpr size_t HEADER_OFFSET = 8;')
    cls.append(f'    static constexpr size_t INITIAL_ALLOC_SIZE = {est_size};')
    
    if member_vars:
        cls.extend(member_vars)
        cls.append('')

    # Shared Buffer Pointer & Ownership Logic
    cls.append('    DynBuf* buf = nullptr;')
    cls.append('    bool is_owner = false;')
    cls.append('')

    # Constructor 1: Top-level (Creates new buffer)
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(size_t gf = 2) {{')
    cls.append(f'        buf = new DynBuf(gf, INITIAL_ALLOC_SIZE);')
    cls.append('        is_owner = true;')
    cls.append('        // Reserve initial block for safety/alignment')
    cls.append(f'        buf->reserve(BLOCK_SIZE);') 
    cls.append('    }')

    # Constructor 2: Nested (Shares existing buffer)
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(DynBuf* shared_buf) {{')
    cls.append('        buf = shared_buf;')
    cls.append('        is_owner = false;')
    cls.append('    }')

    # Destructor
    cls.append(f'    ~FPGA_Friendly_{msg_name}() {{')
    cls.append('        if (is_owner && buf) delete buf;')
    cls.append('    }')
    
    cls.append('    DynBuf* get_buffer() { return buf; }')
    cls.append('')

    # -------------------------------------------------------------------------
    # Generate Setters
    # -------------------------------------------------------------------------
    for qual, typ, name, fnum in fields:
        is_submsg = (typ in known_messages)
        is_repeated = (qual == "repeated")
        
        if is_submsg:
            # SubMessage Start
            cls.append(f'    // [SubMessage Start] Field: {name}')
            cls.append(f'    void start_{name}() {{')
            cls.append('        uint8_t* ptr = buf->alloc(BLOCK_SIZE);')
            cls.append(f'        memcpy(ptr, &header_for_{name}, 8);')
            cls.append('        ptr[7] |= 0x01; // IS_START')
            cls.append('    }')
            cls.append('')
            
            # SubMessage End
            cls.append(f'    // [SubMessage End] Field: {name}')
            cls.append(f'    void end_{name}() {{')
            cls.append('        uint8_t* ptr = buf->alloc(BLOCK_SIZE);')
            cls.append(f'        memcpy(ptr, &header_for_{name}, 8);')
            cls.append('        ptr[7] |= 0x02; // IS_END')
            cls.append('    }')
            cls.append('')
            
        elif typ in TYPE_MAP:
            cpp_type, _ = TYPE_MAP[typ]
            
            if is_repeated:
                if typ in ["string", "bytes"]:
                    cls.append(f'    void set_{name}(const std::vector<std::string>& vals) {{')
                    cls.append(f'        for(const auto& s : vals) set_{name}_single(s.data(), s.size());')
                    cls.append('    }')
                    
                    # [CHANGE 2] Correct Data Alignment for Repeated String/Bytes
                    cls.append(f'    void set_{name}_single(const char* s_ptr, size_t s_len) {{')
                    cls.append('        // Force Payload to start at next 16-byte boundary')
                    cls.append('        size_t data_aligned = ((s_len + 15) / 16) * 16;')
                    cls.append('        size_t total_size = 16 + data_aligned;')
                    cls.append('        uint8_t* ptr = buf->alloc(total_size);')
                    cls.append(f'        memcpy(ptr, &header_for_{name}, 8);')
                    cls.append('        ptr[7] = 0;')
                    cls.append('        uint16_t store_len = (uint16_t)s_len;')
                    cls.append('        memcpy(ptr + 5, &store_len, 2);')
                    cls.append('        // Data starts at offset 16 (next line)')
                    cls.append('        if (s_len > 0) memcpy(ptr + 16, s_ptr, s_len);')
                    cls.append('    }')
                else:
                    cls.append(f'    void set_{name}(const std::vector<{cpp_type}>& vals) {{')
                    cls.append(f'        for(auto v : vals) set_{name}_single(v);')
                    cls.append('    }')
                    
                    # Primitives fit inside the 16B block (Header 8B + Data 8B)
                    cls.append(f'    void set_{name}_single({cpp_type} v) {{')
                    cls.append('         uint8_t* ptr = buf->alloc(BLOCK_SIZE);')
                    cls.append(f'        memcpy(ptr, &header_for_{name}, 8);')
                    cls.append(f'        memcpy(ptr + 8, &v, {get_type_size(cpp_type)});')
                    cls.append('    }')

            else: # Single Basic
                if typ in ["string", "bytes"]:
                    # [CHANGE 3] Correct Data Alignment for Single String/Bytes
                    cls.append(f'    void set_{name}(const char* s_ptr, size_t s_len) {{')
                    cls.append('        // Force Payload to start at next 16-byte boundary')
                    cls.append('        size_t data_aligned = ((s_len + 15) / 16) * 16;')
                    cls.append('        size_t total_size = 16 + data_aligned;')
                    cls.append('        uint8_t* ptr = buf->alloc(total_size);')
                    cls.append(f'       memcpy(ptr, &header_for_{name}, 8);')
                    cls.append('        ptr[7] = 0;')
                    cls.append('        uint16_t store_len = (uint16_t)s_len;')
                    cls.append('        memcpy(ptr + 5, &store_len, 2);')
                    cls.append('        // Data starts at offset 16 (next line)')
                    cls.append('        if (s_len > 0) memcpy(ptr + 16, s_ptr, s_len);')
                    cls.append('    }')
                else:
                    # Primitives fit inside the 16B block
                    cls.append(f'    void set_{name}({cpp_type} v) {{')
                    cls.append('        uint8_t* ptr = buf->alloc(BLOCK_SIZE);')
                    cls.append(f'        memcpy(ptr, &header_for_{name}, 8);')
                    cls.append(f'        memcpy(ptr + 8, &v, {get_type_size(cpp_type)});')
                    cls.append('    }')
        cls.append('')

    # Utilities
    cls.append('    const uint8_t* data() const { return buf->data; }')
    cls.append('    size_t size() const { return buf->offset; }')
    cls.append('    size_t total_blocks() const { return buf->offset / BLOCK_SIZE; }')
    cls.append('};')
      
    return "\n".join(cls)

def generate(proto_file):
    msgs = parse_proto(proto_file)
    known_messages = set(msgs.keys())
    
    out = [gen_header_preamble()]
    for name, fields in msgs.items():
        out.append(gen_wrapper(name, fields, known_messages))
    return '\n'.join(out)

if __name__ == '__main__':
    if len(sys.argv) != 2:
        print('Usage: python gen_wrapper.py your_message.proto')
        sys.exit(1)
    proto = sys.argv[1]
    sys.stdout.write(generate(proto))
