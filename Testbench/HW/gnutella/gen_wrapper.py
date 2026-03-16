#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import re
import sys
from textwrap import dedent

# =====================================================================
# [ON/OFF Switch] Protobuf Version Configuration
# True  : Proto3 (Ultra-fast acceleration of scalar arrays using ftype=7 Packed Array)
# False : Proto2 (Transmits scalar arrays as Unpacked with individual headers)
# =====================================================================
USE_PROTO3 = True 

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
    #include "../../workload.h"

    #if defined(__GNUC__) || defined(__clang__)
        #define LIKELY(x)   __builtin_expect(!!(x), 1)
        #define UNLIKELY(x) __builtin_expect(!!(x), 0)
        #define FORCE_INLINE __attribute__((always_inline)) inline
    #else
        #define LIKELY(x)   (x)
        #define UNLIKELY(x) (x)
        #define FORCE_INLINE inline
    #endif
    ''')

def gen_wrapper_class(msg_name, fields, known_messages, is_proto3):
    cls = []
    processed_fields = []
    
    for qual, typ, name, fnum in fields:
        is_submsg = (typ in known_messages)
        cpp_type, varint_type = ("int32_t", 0)
        if not is_submsg and typ in TYPE_MAP: cpp_type, varint_type = TYPE_MAP[typ]
        processed_fields.append((qual, typ, name, fnum, is_submsg, cpp_type, varint_type))

    cls.append(f'class FPGA_Friendly_{msg_name} {{')
    cls.append('public:')
    
    for qual, typ, name, fnum, is_submsg, _, v_type in processed_fields:
        header_ftype = 0
        if is_submsg or typ in ["string", "bytes"]: header_ftype = 2
        elif typ in ["fixed64", "sfixed64", "double"]: header_ftype = 1
        elif typ in ["fixed32", "sfixed32", "float"]: header_ftype = 5
        
        header_raw = (1) | (header_ftype << 1) | (v_type << 4) | ((fnum & 0xFFFF) << 8)
        cls.append(f'    static constexpr uint32_t header_for_{name} = {header_raw}U;')
        
        if is_submsg:
            cls.append(f'    static constexpr uint32_t header_start_{name} = {header_raw | (1 << 24)}U;')
            cls.append(f'    static constexpr uint32_t header_end_{name}   = {header_raw | (1 << 25)}U;')
        elif qual == "repeated" and typ not in ["string", "bytes"]:
            if is_proto3: # Proto3: Generate Packed headers
                packed_start_raw = (1) | (7 << 1) | (v_type << 4) | ((fnum & 0xFFFF) << 8) | (1 << 24)
                end_raw = (1) | (0 << 1) | (v_type << 4) | ((fnum & 0xFFFF) << 8) | (1 << 25)
                cls.append(f'    static constexpr uint32_t header_packed_start_{name} = {packed_start_raw}U;')
                cls.append(f'    static constexpr uint32_t header_end_{name}   = {end_raw}U;')

    cls.append('')
    # Shadow structure
    for qual, typ, name, _, is_submsg, cpp_type, _ in processed_fields:
        is_rep = (qual == "repeated")
        if is_submsg:
            if is_rep: cls.append(f'    std::vector<FPGA_Friendly_{typ}> shadow_{name};')
            else:      cls.append(f'    FPGA_Friendly_{typ} shadow_{name};')
        else:
            if is_rep:
                if typ not in ["string", "bytes"] and is_proto3:
                    pass # Proto3 Packed Array does not require shadow variables
                else:
                    cls.append(f'    std::vector<uint64_t> header_{name};')
            else:      
                cls.append(f'    uint64_t header_{name} = 0;')

    cls.append('')
    cls.append(f'    FPGA_Friendly_{msg_name}() {{ reserve_static_fields(); }}')
    
    cls.append(f'    void reserve_static_fields() {{')
    for qual, typ, name, _, is_submsg, cpp_type, _ in processed_fields:
        if qual != "repeated":
            cls.append(f'        reserve_{name}();')
    cls.append(f'    }}')
    cls.append('')

    for qual, typ, name, _, is_submsg, cpp_type, _ in processed_fields:
        is_rep = (qual == "repeated")
        
        if is_submsg:
            if is_rep:
                cls.append(f'    void reserve_{name}(size_t count) {{ shadow_{name}.resize(count); }}')
            else:
                cls.append(f'    void reserve_{name}() {{ /* Handled automatically */ }}')
            
            cls.append(f'    inline void fill_start_{name}(Cursor& c) {{')
            cls.append(f'        std::memset(c.ptr, 0, 16);')
            cls.append(f'        std::memcpy(c.ptr, &header_start_{name}, 4);')
            cls.append(f'        c.ptr += 16;')
            cls.append(f'    }}')
            cls.append(f'    inline void fill_end_{name}(Cursor& c) {{')
            cls.append(f'        std::memset(c.ptr, 0, 16);')
            cls.append(f'        std::memcpy(c.ptr, &header_end_{name}, 4);')
            cls.append(f'        c.ptr += 16;')
            cls.append(f'    }}')
        
        else:
            if cpp_type == "std::string":
                if is_rep:
                    cls.append(f'    void reserve_{name}(size_t count) {{')
                    cls.append(f'        uint64_t h = 0; uint32_t id = header_for_{name}; std::memcpy(&h, &id, 4);')
                    cls.append(f'        header_{name}.assign(count, h);')
                    cls.append(f'    }}')
                    cls.append(f'    inline void fill_{name}(Cursor& c, const std::string& s, int idx) {{')
                    cls.append(f'        uint64_t h = header_{name}[idx];')
                else:
                    cls.append(f'    void reserve_{name}() {{')
                    cls.append(f'        uint64_t h = 0; uint32_t id = header_for_{name}; std::memcpy(&h, &id, 4);')
                    cls.append(f'        header_{name} = h;')
                    cls.append(f'    }}')
                    cls.append(f'    inline void fill_{name}(Cursor& c, const std::string& s) {{')
                    cls.append(f'        uint64_t h = header_{name};')

                cls.append(f'        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;')
                cls.append(f'        std::memcpy(c.ptr, &h, 8);')
                cls.append(f'        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);')
                cls.append(f'        c.ptr += 16;')
                cls.append(f'        if (len > 0) {{ std::memcpy(c.ptr, s.data(), len); c.ptr += align; }}')
                cls.append(f'    }}')
            
            else:
                type_size = get_type_size(cpp_type)
                if is_rep:
                    if is_proto3:
                        # Dummy
                        cls.append(f'    void reserve_{name}(size_t count) {{ (void)count; /* Packed */ }}')
                        
                        # template
                        cls.append(f'    template <typename T>')
                        cls.append(f'    inline void fill_packed_{name}(Cursor& c, const std::vector<T>& arr) {{')
                        cls.append(f'        if (arr.empty()) return;')
                        cls.append(f'        // 1. Packed Header (16B)')
                        cls.append(f'        uint64_t h = 0; uint32_t id = header_packed_start_{name}; std::memcpy(&h, &id, 4);')
                        cls.append(f'        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);')
                        cls.append(f'        std::memset(c.ptr, 0, 16);')
                        cls.append(f'        std::memcpy(c.ptr, &h, 8);')
                        cls.append(f'        c.ptr += 16;')
                        
                        cls.append(f'        // 2. Data Chunks [8B + 8B]')
                        cls.append(f'        size_t i = 0;')
                        cls.append(f'        for (; i + 1 < arr.size(); i += 2) {{')
                        cls.append(f'            uint64_t val_a = 0; uint64_t val_b = 0;')
                        # cast
                        cls.append(f'            {cpp_type} tmp_a = static_cast<{cpp_type}>(arr[i]);')
                        cls.append(f'            {cpp_type} tmp_b = static_cast<{cpp_type}>(arr[i+1]);')
                        cls.append(f'            std::memcpy(&val_a, &tmp_a, sizeof({cpp_type}));')
                        cls.append(f'            std::memcpy(&val_b, &tmp_b, sizeof({cpp_type}));')
                        cls.append(f'            std::memcpy(c.ptr, &val_a, 8);')
                        cls.append(f'            std::memcpy(c.ptr + 8, &val_b, 8);')
                        cls.append(f'            c.ptr += 16;')
                        cls.append(f'        }}')
                        
                        # odd
                        cls.append(f'        if (i < arr.size()) {{ ')
                        cls.append(f'            std::memset(c.ptr, 0, 16);')
                        cls.append(f'            uint64_t val_a = 0;')
                        cls.append(f'            {cpp_type} tmp_a = static_cast<{cpp_type}>(arr[i]);')
                        cls.append(f'            std::memcpy(&val_a, &tmp_a, sizeof({cpp_type}));')
                        cls.append(f'            std::memcpy(c.ptr, &val_a, 8);')
                        cls.append(f'            c.ptr += 16;')
                        cls.append(f'        }}')
                        
                        cls.append(f'        // 3. End Marker (16B)')
                        cls.append(f'        uint64_t end_h = 0; uint32_t end_id = header_end_{name}; std::memcpy(&end_h, &end_id, 4);')
                        cls.append(f'        std::memset(c.ptr, 0, 16);')
                        cls.append(f'        std::memcpy(c.ptr, &end_h, 8);')
                        cls.append(f'        c.ptr += 16;')
                        cls.append(f'    }}')
                    else:
                        # [Proto2] Generate function for individual header Unpacked loop
                        cls.append(f'    void reserve_{name}(size_t count) {{')
                        cls.append(f'        uint64_t h = 0; uint32_t id = header_for_{name}; std::memcpy(&h, &id, 4);')
                        cls.append(f'        header_{name}.assign(count, h);')
                        cls.append(f'    }}')
                        cls.append(f'    inline void fill_{name}(Cursor& c, {cpp_type} v, int idx) {{')
                        cls.append(f'        uint64_t h = header_{name}[idx];')
                        cls.append(f'        std::memcpy(c.ptr, &h, 8);')
                        if cpp_type == "bool":
                             cls.append(f'        std::memcpy(c.ptr + 8, &v, 1);')
                        else:
                             cls.append(f'        std::memcpy(c.ptr + 8, &v, {type_size});')
                        cls.append(f'        c.ptr += 16;')
                        cls.append(f'    }}')
                else:
                    cls.append(f'    void reserve_{name}() {{')
                    cls.append(f'        uint64_t h = 0; uint32_t id = header_for_{name}; std::memcpy(&h, &id, 4);')
                    cls.append(f'        header_{name} = h;')
                    cls.append(f'    }}')
                    cls.append(f'    inline void fill_{name}(Cursor& c, {cpp_type} v) {{')
                    cls.append(f'        uint64_t h = header_{name};')
                    cls.append(f'        std::memcpy(c.ptr, &h, 8);')
                    if cpp_type == "bool":
                         cls.append(f'        std::memcpy(c.ptr + 8, &v, 1);')
                    else:
                         cls.append(f'        std::memcpy(c.ptr + 8, &v, {type_size});')
                    cls.append(f'        c.ptr += 16;')
                    cls.append(f'    }}')

    cls.append('};')
    return "\n".join(cls)

def generate(proto_file, is_proto3):
    msgs = parse_proto(proto_file)
    known = set(msgs.keys())
    
    dependency_graph = {m: set() for m in known}
    for m_name, fields in msgs.items():
        for _, ftype, _, _ in fields:
            if ftype in known:
                dependency_graph[m_name].add(ftype)

    sorted_msg_names = []
    visited = set()
    visiting = set()

    def visit(n):
        if n in visited: return
        if n in visiting:
            raise ValueError(f"Cycle detected involving {n}.")
        visiting.add(n)
        for dep in dependency_graph[n]:
            visit(dep)
        visiting.remove(n)
        visited.add(n)
        sorted_msg_names.append(n)

    for m in known:
        visit(m)

    out = [gen_header_preamble()]
    for name in sorted_msg_names:
        out.append(gen_wrapper_class(name, msgs[name], known, is_proto3))
    return '\n'.join(out)

if __name__ == '__main__':
    proto_file = "benchmark.proto"
    is_proto3 = USE_PROTO3
    
    # Support ON/OFF override via CLI parameters
    for arg in sys.argv[1:]:
        if arg == "--proto2": is_proto3 = False
        elif arg == "--proto3": is_proto3 = True
        elif not arg.startswith("--"): proto_file = arg
        
    print(generate(proto_file, is_proto3))
