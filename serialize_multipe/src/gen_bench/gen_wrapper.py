#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import re
import sys
from textwrap import dedent

# -----------------------------------------------------------------------------
# Type Mapping Configuration
# -----------------------------------------------------------------------------
TYPE_MAP = {
    "int32":  ("int32_t", 2), "int64":  ("int64_t", 3),
    "uint32": ("uint32_t", 0), "uint64": ("uint64_t", 1),
    "sint32": ("int32_t", 4), "sint64": ("int64_t", 5),
    "bool":   ("bool", 6),
    "string": ("std::string", 0), "bytes":  ("std::string", 0),
    "double": ("double", 0), "float": ("float", 0),
    "fixed64": ("uint64_t", 0), "sfixed64": ("int64_t", 0),
    "fixed32": ("uint32_t", 0), "sfixed32": ("int32_t", 0),
}

def get_type_size(cpp_type):
    if "64" in cpp_type or cpp_type == "double": return "8"
    elif "32" in cpp_type or cpp_type == "float": return "4"
    elif cpp_type == "bool": return "1"
    else: return f"sizeof({cpp_type})"

def parse_proto(proto_path):
    messages = {}
    msg_stack = []

    with open(proto_path, 'r', encoding='utf-8') as f:
        for line in f:
            line = line.split('//')[0].strip()
            if not line: continue

            m_start = re.match(r"message\s+(\w+)\s*\{", line)
            if m_start:
                msg_name = m_start.group(1)
                messages[msg_name] = []
                msg_stack.append(msg_name)
                continue

            m_enum = re.match(r"enum\s+(\w+)\s*\{", line)
            if m_enum:
                msg_stack.append("ENUM_BLOCK")
                continue
            
            if line == "}":
                if msg_stack: msg_stack.pop()
                continue

            if msg_stack and msg_stack[-1] != "ENUM_BLOCK":
                m_field = re.match(r"(optional|required|repeated)\s+([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)
                if m_field:
                    _qual, typ, name, num = m_field.groups()
                    typ = typ.split('.')[-1] 
                    messages[msg_stack[-1]].append((_qual, typ, name, int(num)))

    return messages

def gen_header_preamble():
    return dedent(r'''
    #pragma once
    #include <cstdint>
    #include <vector>
    #include <cstring>
    #include <string>
    #include <iostream>
    #include <cstdlib>
    #include <algorithm>

    #if defined(__GNUC__) || defined(__clang__)
        #define LIKELY(x)   __builtin_expect(!!(x), 1)
        #define UNLIKELY(x) __builtin_expect(!!(x), 0)
        #define FORCE_INLINE __attribute__((always_inline)) inline
    #else
        #define LIKELY(x)   (x)
        #define UNLIKELY(x) (x)
        #define FORCE_INLINE inline
    #endif

    struct DynBuf {
        uint8_t* data;
        size_t capacity;
        size_t offset; 
        size_t growth_factor;

        DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), offset(0), growth_factor(gf) {
            data = (uint8_t*)std::malloc(capacity);
            if (!data) exit(1);
        }
        ~DynBuf() { if(data) std::free(data); }

        void reserve(size_t required_size) {
            if (capacity < required_size) grow(required_size);
        }

        void grow(size_t required_size) {
            size_t new_cap = capacity ? capacity : 1024;
            while (new_cap < required_size) {
                new_cap *= growth_factor;
                if (new_cap < capacity) { new_cap = required_size; break; } 
            }
            uint8_t* new_data = (uint8_t*)std::realloc(data, new_cap);
            if (!new_data) exit(1);
            data = new_data;
            capacity = new_cap;
        }

        FORCE_INLINE uint8_t* alloc(size_t size) {
            if (UNLIKELY(offset + size > capacity)) grow(offset + size);
            uint8_t* ptr = data + offset;
            offset += size;
            return ptr;
        }
    };
    ''')

def gen_wrapper_class(msg_name, fields, known_messages):
    cls = []
    
    processed_fields = []
    for qual, typ, name, fnum in fields:
        is_submsg = (typ in known_messages)
        cpp_type = "int32_t"
        varint_type = 0
        if is_submsg: pass 
        elif typ in TYPE_MAP: cpp_type, varint_type = TYPE_MAP[typ]
        else: cpp_type, varint_type = ("int32_t", 0) 
        processed_fields.append((qual, typ, name, fnum, is_submsg, cpp_type, varint_type))

    est_size = 100000 
    for _, _, _, _, is_submsg, cpp_type, _ in processed_fields:
        if is_submsg: est_size += 100000
        elif cpp_type == "std::string": est_size += 100000
        else: est_size += 16 
        
    cls.append(f'class FPGA_Friendly_{msg_name} {{')
    cls.append('public:')
    cls.append(f'    static constexpr size_t BLOCK_SIZE = 16;')
    cls.append(f'    static constexpr size_t INITIAL_ALLOC_SIZE = {est_size};')
    
    for _, typ, name, fnum, is_submsg, cpp_type, v_type in processed_fields:
        header_ftype = 0
        if is_submsg or typ in ["string", "bytes"]: header_ftype = 2 
        elif typ in ["fixed64", "sfixed64", "double"]: header_ftype = 1 
        elif typ in ["fixed32", "sfixed32", "float"]: header_ftype = 5 
        else: header_ftype = 0 
        
        # ---------------------------------------------------------------------
        # [NEW LAYOUT HEADER] 32-bit Compressed
        # Bit 0: Present (1)
        # Bit 1-3: Ftype
        # Bit 4-7: VarintType
        # Bit 8-23: FieldNum (16 bits)
        # Bit 24: Start Flag (Reserved for submsg)
        # Bit 25: End Flag (Reserved for submsg)
        # ---------------------------------------------------------------------
        
        header_raw = (1) | (header_ftype << 1) | (v_type << 4) | ((fnum & 0xFFFF) << 8)
        
        cls.append(f'    static constexpr uint32_t header_for_{name} = {header_raw}U;')
        
        if is_submsg:
            # Start: Bit 24 = 1
            start_val = header_raw | (1 << 24)
            # End: Bit 25 = 1
            end_val   = header_raw | (1 << 25)
            cls.append(f'    static constexpr uint32_t header_start_{name} = {start_val}U;')
            cls.append(f'    static constexpr uint32_t header_end_{name}   = {end_val}U;')

    cls.append('    DynBuf* buf = nullptr; bool is_owner = false;')
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(size_t gf = 2) {{ buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }}')
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(DynBuf* shared_buf) {{ buf = shared_buf; is_owner = false; }}')
    cls.append(f'    ~FPGA_Friendly_{msg_name}() {{ if (is_owner && buf) delete buf; }}')
    cls.append('    DynBuf* get_buffer() { return buf; }')
    cls.append('')

    for qual, typ, name, _, is_submsg, cpp_type, _ in processed_fields:
        is_repeated = (qual == "repeated")
        
        if is_submsg:
            # [Sub-message]
            # Offset 0: 4B Header
            # Offset 4: 4B Length (Must be 0)
            # Offset 8: 8B Data (Must be 0)
            cls.append(f'    void start_{name}() {{')
            cls.append(f'        memset(buf->data + buf->offset, 0, 16);') # Clean all 16 bytes
            cls.append(f'        memcpy(buf->data + buf->offset, &header_start_{name}, 4);') 
            cls.append(f'        buf->offset += 16;')
            cls.append(f'    }}')
            cls.append(f'    void end_{name}()   {{')
            cls.append(f'        memset(buf->data + buf->offset, 0, 16);')
            cls.append(f'        memcpy(buf->data + buf->offset, &header_end_{name}, 4);')
            cls.append(f'        buf->offset += 16;')
            cls.append(f'    }}')
        else:
            if is_repeated:
                if cpp_type == "std::string":
                    cls.append(f'    void set_{name}(const std::vector<{cpp_type}>& vals) {{ for(const auto& v : vals) set_{name}_single(v); }}')
                    
                    cls.append(f'    void set_{name}_single(const std::string& s) {{')
                    cls.append(f'        size_t len = s.size();')
                    cls.append(f'        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;')
                    cls.append(f'        uint8_t* p = buf->alloc(16 + data_aligned);') 
                    
                    # [NEW Layout]
                    cls.append(f'        memcpy(p, &header_for_{name}, 4);')       # 4B Header
                    cls.append(f'        uint32_t len32 = (uint32_t)len;')
                    cls.append(f'        memcpy(p + 4, &len32, 4);')               # 4B Length
                    cls.append(f'        memset(p + 8, 0, 8);')                    # 8B Data (Clear)
                    
                    cls.append(f'        if (len > 0) memcpy(p+16, s.data(), len);') 
                    cls.append(f'    }}')
                else:
                    # [Primitive Repeated]
                    cls.append(f'    void set_{name}(const std::vector<{cpp_type}>& vals) {{')
                    cls.append(f'        size_t count = vals.size();')
                    cls.append(f'        if (count == 0) return;')
                    cls.append(f'        size_t required = count * 16;')
                    cls.append(f'        if (UNLIKELY(buf->offset + required > buf->capacity)) buf->grow(buf->offset + required);')
                    cls.append(f'        uint8_t* p = buf->data + buf->offset;')
                    cls.append(f'        for(size_t i = 0; i < count; ++i) {{')
                    cls.append(f'            memset(p, 0, 16);')                           # Clean Init
                    cls.append(f'            memcpy(p, &header_for_{name}, 4);')           # 4B Header
                    # Length at p+4 is already 0 by memset (Correct for Primitives)
                    if cpp_type == "bool":
                        cls.append(f'            bool v = vals[i];') 
                        cls.append(f'            memcpy(p + 8, &v, 1);')                   # 8B Data
                    else:
                        cls.append(f'            memcpy(p + 8, &vals[i], {get_type_size(cpp_type)});')      
                    cls.append(f'            p += 16;')
                    cls.append(f'        }}')
                    cls.append(f'        buf->offset += required;')
                    cls.append(f'    }}')
                    
                    # Single setter
                    cls.append(f'    void set_{name}_single({cpp_type} v) {{')
                    cls.append(f'        if (UNLIKELY(buf->offset + 16 > buf->capacity)) buf->grow(buf->offset + 16);')
                    cls.append(f'        memset(buf->data + buf->offset, 0, 16);')         # Clean Init
                    cls.append(f'        memcpy(buf->data + buf->offset, &header_for_{name}, 4);') # 4B Header
                    cls.append(f'        memcpy(buf->data + buf->offset + 8, &v, {get_type_size(cpp_type)});') # 8B Data
                    cls.append(f'        buf->offset += 16;')
                    cls.append(f'    }}')
            else: 
                # [Singular String]
                if cpp_type == "std::string":
                    cls.append(f'    void set_{name}(const std::string& s) {{')
                    cls.append(f'        size_t len = s.size();')
                    cls.append(f'        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;')
                    cls.append(f'        uint8_t* p = buf->alloc(16 + data_aligned);')
                    
                    cls.append(f'        memcpy(p, &header_for_{name}, 4);')       # 4B Header
                    cls.append(f'        uint32_t len32 = (uint32_t)len;')
                    cls.append(f'        memcpy(p + 4, &len32, 4);')               # 4B Length
                    cls.append(f'        memset(p + 8, 0, 8);')                    # 8B Data (Clear)
                    
                    cls.append(f'        if (len > 0) memcpy(p+16, s.data(), len);')
                    cls.append(f'    }}')
                else:
                    # [Singular Primitive]
                    cls.append(f'    void set_{name}({cpp_type} v) {{')
                    cls.append(f'        memset(buf->data + buf->offset, 0, 16);')         # Clean Init
                    cls.append(f'        memcpy(buf->data + buf->offset, &header_for_{name}, 4);') # 4B Header
                    cls.append(f'        memcpy(buf->data + buf->offset + 8, &v, {get_type_size(cpp_type)});') # 8B Data
                    cls.append(f'        buf->offset += 16;')
                    cls.append(f'    }}')
    
    cls.append('    const uint8_t* data() const { return buf->data; }')
    cls.append('    size_t size() const { return buf->offset; }')
    cls.append('};')
    return "\n".join(cls)

def generate(proto_file):
    msgs = parse_proto(proto_file)
    known = set(msgs.keys())
    out = [gen_header_preamble()]
    
    for name, fields in msgs.items():
        out.append(gen_wrapper_class(name, fields, known))
    return '\n'.join(out)

if __name__ == '__main__':
    if len(sys.argv) < 2:
        print("Usage: python gen_wrapper.py benchmark.proto")
    else:
        print(generate(sys.argv[1]))