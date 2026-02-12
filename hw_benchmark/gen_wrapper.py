#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import re
import sys
from textwrap import dedent

# -----------------------------------------------------------------------------
# Type Configuration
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
            if m_enum: msg_stack.append("ENUM_BLOCK"); continue
            if line == "}":
                if msg_stack: msg_stack.pop()
                continue
            if msg_stack and msg_stack[-1] != "ENUM_BLOCK":
                m_field = re.match(r"(optional|required|repeated)\s+([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)
                if m_field:
                    _qual, typ, name, num = m_field.groups()
                    typ = typ.split('.')[-1]
                    messages[msg_stack[-1]].append((_qual, typ, name.lower(), int(num)))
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
        size_t offset;       // Allocation Cursor (used in Layout)
        size_t fill_offset;  // Write Cursor (used in Fill)
        size_t growth_factor;

        DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), offset(0), fill_offset(0), growth_factor(gf) {
            data = (uint8_t*)std::malloc(capacity);
            if (!data) exit(1);
        }
        ~DynBuf() { if(data) std::free(data); }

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

        // --- Layout Phase: Allocate and Advance ---
        FORCE_INLINE uint8_t* alloc_layout(size_t size) {
            if (UNLIKELY(offset + size > capacity)) grow(offset + size);
            uint8_t* ptr = data + offset;
            offset += size;
            return ptr;
        }
        
        // --- Fill Phase: Just Advance ---
        FORCE_INLINE uint8_t* get_fill_ptr(size_t size) {
            // No bounds check needed if Layout was correct
            uint8_t* ptr = data + fill_offset;
            fill_offset += size;
            return ptr;
        }
    };
    ''')

def gen_wrapper_class(msg_name, fields, known_messages):
    cls = []
    processed_fields = []
    
    # Estimate Size
    est_size = 1024
    for qual, typ, name, fnum in fields:
        is_submsg = (typ in known_messages)
        cpp_type, varint_type = ("int32_t", 0)
        if not is_submsg and typ in TYPE_MAP: cpp_type, varint_type = TYPE_MAP[typ]
        processed_fields.append((qual, typ, name, fnum, is_submsg, cpp_type, varint_type))
        if qual == "repeated" or is_submsg or cpp_type == "std::string": est_size += 100000 
        else: est_size += 16

    cls.append(f'class FPGA_Friendly_{msg_name} {{')
    cls.append('public:')
    cls.append(f'    static constexpr size_t INITIAL_ALLOC_SIZE = {est_size};')
    
    # Define Header Constants
    for _, typ, name, fnum, is_submsg, _, v_type in processed_fields:
        header_ftype = 0
        if is_submsg or typ in ["string", "bytes"]: header_ftype = 2
        elif typ in ["fixed64", "sfixed64", "double"]: header_ftype = 1
        elif typ in ["fixed32", "sfixed32", "float"]: header_ftype = 5
        
        header_raw = (1) | (header_ftype << 1) | (v_type << 4) | ((fnum & 0xFFFF) << 8)
        cls.append(f'    static constexpr uint32_t header_for_{name} = {header_raw}U;')
        if is_submsg:
            cls.append(f'    static constexpr uint32_t header_start_{name} = {header_raw | (1 << 24)}U;')
            cls.append(f'    static constexpr uint32_t header_end_{name}   = {header_raw | (1 << 25)}U;')

    cls.append('    DynBuf* buf = nullptr; bool is_owner = false;')
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(size_t gf = 2) {{ buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }}')
    cls.append(f'    explicit FPGA_Friendly_{msg_name}(DynBuf* shared_buf, int dummy = 0) {{ buf = shared_buf; is_owner = false; (void)dummy; }}')
    cls.append(f'    ~FPGA_Friendly_{msg_name}() {{ if (is_owner && buf) delete buf; }}')
    cls.append('    DynBuf* get_curr_ptr() { return buf; }') 
    
    # [FIX] Reset Cursor for Fill Pass
    cls.append('    void reset_cursor() { if(buf) buf->fill_offset = 0; }')
    
    cls.append('    const uint8_t* data() const { return buf->data; }')
    cls.append('    size_t size() const { return buf->offset; }')
    cls.append('')

    for qual, typ, name, _, is_submsg, cpp_type, _ in processed_fields:
        is_rep = (qual == "repeated")
        
        if is_submsg:
            # -----------------------------------------------------------------
            # Nested Message
            # -----------------------------------------------------------------
            # Layout: Alloc 16B -> Write Header Start/End
            cls.append(f'    void layout_start_{name}() {{')
            cls.append(f'        uint8_t* p = buf->alloc_layout(16);')
            cls.append(f'        memset(p, 0, 16); memcpy(p, &header_start_{name}, 4);')
            cls.append(f'    }}')
            cls.append(f'    void layout_end_{name}() {{')
            cls.append(f'        uint8_t* p = buf->alloc_layout(16);')
            cls.append(f'        memset(p, 0, 16); memcpy(p, &header_end_{name}, 4);')
            cls.append(f'    }}')
            # Fill: Skip 16B (Header already written)
            cls.append(f'    void fill_start_{name}() {{ buf->get_fill_ptr(16); }}')
            cls.append(f'    void fill_end_{name}()   {{ buf->get_fill_ptr(16); }}')
        
        else:
            if cpp_type == "std::string":
                # -----------------------------------------------------------------
                # String / Bytes
                # -----------------------------------------------------------------
                # Layout: Alloc aligned size -> Write Header + Length
                if is_rep:
                    cls.append(f'    void layout_{name}(const std::vector<std::string>& vals) {{ for(const auto& s : vals) layout_{name}(s); }}')
                
                cls.append(f'    void layout_{name}(const std::string& s) {{')
                cls.append(f'        size_t len = s.size();')
                cls.append(f'        size_t align = (len==0)?0:((len+15)/16)*16;')
                cls.append(f'        uint8_t* p = buf->alloc_layout(16 + align);')
                cls.append(f'        memset(p, 0, 16);')
                cls.append(f'        memcpy(p, &header_for_{name}, 4);')       # Header Constant
                cls.append(f'        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);') # Length
                cls.append(f'    }}')

                # Fill: Get ptr -> Write Data Only (Header/Len already there)
                if is_rep:
                    cls.append(f'    void fill_{name}(const std::vector<std::string>& vals) {{ for(const auto& s : vals) fill_{name}(s); }}')

                cls.append(f'    void fill_{name}(const std::string& s) {{')
                cls.append(f'        size_t len = s.size();')
                cls.append(f'        size_t align = (len==0)?0:((len+15)/16)*16;')
                cls.append(f'        uint8_t* p = buf->get_fill_ptr(16 + align);')
                cls.append(f'        if (len > 0) memcpy(p+16, s.data(), len);') # Data Copy
                cls.append(f'    }}')

            else:
                # -----------------------------------------------------------------
                # Primitive (Fixed 16 Bytes)
                # -----------------------------------------------------------------
                type_size = get_type_size(cpp_type)
                
                # Layout: Alloc -> Write Header
                if is_rep:
                    cls.append(f'    void layout_{name}(size_t count) {{')
                    cls.append(f'         if(count == 0) return;')
                    cls.append(f'         uint8_t* p = buf->alloc_layout(count * 16);')
                    cls.append(f'         for(size_t i=0; i<count; ++i) {{')
                    cls.append(f'             memset(p + (i*16), 0, 16);')
                    cls.append(f'             memcpy(p + (i*16), &header_for_{name}, 4);') # Header Constant
                    cls.append(f'         }}')
                    cls.append(f'    }}')
                else:
                    cls.append(f'    void layout_{name}() {{')
                    cls.append(f'         uint8_t* p = buf->alloc_layout(16);')
                    cls.append(f'         memset(p, 0, 16); memcpy(p, &header_for_{name}, 4);') # Header Constant
                    cls.append(f'    }}')

                # Fill: Get ptr -> Write Value Only
                if is_rep:
                    #Use template for int32_t to accept std::vector<Enum> types
                    if cpp_type == "int32_t":
                         cls.append(f'    template <typename T>')
                         cls.append(f'    void fill_{name}(const std::vector<T>& vals) {{')
                    else:
                         cls.append(f'    void fill_{name}(const std::vector<{cpp_type}>& vals) {{')

                    cls.append(f'        size_t count = vals.size(); if(count == 0) return;')
                    cls.append(f'        uint8_t* p = buf->get_fill_ptr(count * 16);')
                    cls.append(f'        for(size_t i=0; i<count; ++i) {{')
                    if cpp_type == "bool":
                        cls.append(f'            bool v = vals[i]; memcpy(p + (i*16) + 8, &v, 1);')
                    else:
                        cls.append(f'            memcpy(p + (i*16) + 8, &vals[i], {type_size});')
                    cls.append(f'        }}')
                    cls.append(f'    }}')
                else:
                    cls.append(f'    void fill_{name}({cpp_type} v) {{')
                    cls.append(f'        uint8_t* p = buf->get_fill_ptr(16);')
                    if cpp_type == "bool":
                         cls.append(f'        memcpy(p + 8, &v, 1);')
                    else:
                         cls.append(f'        memcpy(p + 8, &v, {type_size});')
                    cls.append(f'    }}')

    cls.append('};')
    return "\n".join(cls)

def generate(proto_file):
    msgs = parse_proto(proto_file)
    known = set(msgs.keys())
    out = [gen_header_preamble()]
    for name, fields in msgs.items(): out.append(gen_wrapper_class(name, fields, known))
    return '\n'.join(out)

if __name__ == '__main__':
    if len(sys.argv) < 2: print("Usage: python gen_wrapper.py benchmark.proto")
    else: print(generate(sys.argv[1]))
