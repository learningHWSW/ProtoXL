#!/usr/bin/env python3
"""
ProtoXL Framework: FPGA-Accelerated Protobuf Serialization for CXL Type-2
Department of Electrical and Computer Engineering, Inha University

Author: JinSuk Lee
Description: Generates C++ memory wrappers mirroring Protobuf structures.
             Aligns data to 16B boundaries to optimize PCIe transfers, enabling 
             batched serialization over a single kernel execution.
"""
import argparse
import logging
import re
import sys
from textwrap import dedent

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

def ADVANCE_PTR(offset_str):
    return f"""
        {{
            c.ptr += {offset_str};
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {{
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.flags_ptr, c.current_block_idx++, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }}
        }}"""

def parse_proto(proto_path, syntax):
    messages = {}
    msg_stack = []
    
    try:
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
                    if syntax == "proto2":
                        m_field = re.match(r"^(optional|required|repeated)\s+([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)
                    else:
                        m_field = re.match(r"^(?:(optional|required|repeated)\s+)?([\w\.]+)\s+(\w+)\s*=\s*(\d+);", line)

                    if m_field:
                        _qual, typ, name, num = m_field.groups()
                        typ = typ.split('.')[-1]
                        messages[msg_stack[-1]].append((_qual, typ, name.lower(), int(num)))
        return messages
    except FileNotFoundError:
        logging.error(f"Failed to read proto file: {proto_path}")
        sys.exit(1)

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
    #include "workload.h"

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

def gen_wrapper_class(msg_name, fields, known_messages, syntax):
    cls = []
    processed_fields = []
    
    for qual, typ, name, fnum in fields:
        is_submsg = (typ in known_messages)
        cpp_type, varint_type = ("int32_t", 0)
        if not is_submsg and typ in TYPE_MAP: cpp_type, varint_type = TYPE_MAP[typ]
        processed_fields.append((qual, typ, name, fnum, is_submsg, cpp_type, varint_type))

    cls.extend([
        f'class FPGA_Friendly_{msg_name} {{',
        'public:'
    ])
    
    for qual, typ, name, fnum, is_submsg, _, v_type in processed_fields:
        header_ftype = 0
        if is_submsg or typ in ["string", "bytes"]: header_ftype = 2
        elif typ in ["fixed64", "sfixed64", "double"]: header_ftype = 1
        elif typ in ["fixed32", "sfixed32", "float"]: header_ftype = 5
        
        header_raw = (1) | (header_ftype << 1) | (v_type << 4) | ((fnum & 0xFFFF) << 8)
        cls.append(f'    static constexpr uint32_t header_for_{name} = {header_raw}U;')
        
        is_rep = (qual == "repeated")
        if is_submsg:
            cls.append(f'    static constexpr uint32_t header_start_{name} = {header_raw | (1 << 24)}U;')
            cls.append(f'    static constexpr uint32_t header_end_{name}   = {header_raw | (1 << 25)}U;')
        elif is_rep and typ not in ["string", "bytes"]:
            packed_header_raw = (1) | (header_ftype << 1) | (v_type << 4) | ((fnum & 0xFFFF) << 8) | (1 << 26)
            cls.append(f'    static constexpr uint32_t header_packed_start_{name} = {packed_header_raw | (1 << 24)}U;')
            cls.append(f'    static constexpr uint32_t header_end_{name}   = {packed_header_raw | (1 << 25)}U;')

    cls.append('')
    for qual, typ, name, _, is_submsg, cpp_type, _ in processed_fields:
        is_rep = (qual == "repeated")
        if is_submsg:
            if is_rep: cls.append(f'    std::vector<FPGA_Friendly_{typ}> shadow_{name};')
            else:      cls.append(f'    FPGA_Friendly_{typ} shadow_{name};')
        else:
            if is_rep: cls.append(f'    std::vector<uint64_t> header_{name};')
            else:      cls.append(f'    uint64_t header_{name} = 0;')

    cls.extend([
        '',
        f'    FPGA_Friendly_{msg_name}() {{ reserve_static_fields(); }}',
        f'    void reserve_static_fields() {{'
    ])
    for qual, typ, name, _, is_submsg, cpp_type, _ in processed_fields:
        if qual != "repeated":
            cls.append(f'        reserve_{name}();')
    cls.extend(['    }', ''])

    for qual, typ, name, _, is_submsg, cpp_type, _ in processed_fields:
        is_rep = (qual == "repeated")
        
        if is_submsg:
            if is_rep:
                cls.append(f'    void reserve_{name}(size_t count) {{ shadow_{name}.resize(count); }}')
            else:
                cls.append(f'    void reserve_{name}() {{ /* Handled automatically */ }}')
            
            cls.extend([
                f'    inline void fill_start_{name}(Cursor& c) {{',
                f'        std::memset(c.ptr, 0, 16);',
                f'        std::memcpy(c.ptr, &header_start_{name}, 4);',
                ADVANCE_PTR('16'),
                f'    }}',
                f'    inline void fill_end_{name}(Cursor& c) {{',
                f'        std::memset(c.ptr, 0, 16);',
                f'        std::memcpy(c.ptr, &header_end_{name}, 4);',
                ADVANCE_PTR('16'),
                f'    }}'
            ])
        
        else:
            if cpp_type == "std::string":
                if is_rep:
                    cls.extend([
                        f'    void reserve_{name}(size_t count) {{',
                        f'        uint64_t h = 0; uint32_t id = header_for_{name}; std::memcpy(&h, &id, 4);',
                        f'        header_{name}.assign(count, h);',
                        f'    }}',
                        f'    inline void fill_{name}(Cursor& c, const std::string& s, int idx) {{',
                        f'        uint64_t h = header_{name}[idx];'
                    ])
                else:
                    cls.extend([
                        f'    void reserve_{name}() {{',
                        f'        uint64_t h = 0; uint32_t id = header_for_{name}; std::memcpy(&h, &id, 4);',
                        f'        header_{name} = h;',
                        f'    }}',
                        f'    inline void fill_{name}(Cursor& c, const std::string& s) {{',
                        f'        uint64_t h = header_{name};'
                    ])

                cls.extend([
                    f'        size_t len = s.size();',
                    f'        std::memcpy(c.ptr, &h, 8);',
                    f'        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);',
                    ADVANCE_PTR('16'),
                    f'        if (len > 0) {{',
                    f'            copy_with_flags(c, s.data(), len);',
                    f'            size_t align = ((len+15)/16)*16;',
                    f'            size_t pad = align - len;',
                    f'            if (pad > 0) {{ c.ptr += pad; }}',
                    f'            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {{',
                    f'                size_t blk = (c.ptr - c.base_ptr) >> 14;',
                    f'                publish_flag(c.flags_ptr, c.current_block_idx++, 1);',
                    f'                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;',
                    f'            }}',
                    f'        }}',
                    f'    }}'
                ])
            
            else:
                type_size = get_type_size(cpp_type)
                if is_rep:
                    if syntax == "proto3":
                        cls.extend([
                            f'    void reserve_{name}(size_t count) {{ /* Packed by default */ }}',
                            f'    template <typename T>',
                            f'    inline void fill_packed_{name}(Cursor& c, const std::vector<T>& arr) {{',
                            f'        if (arr.empty()) return;',
                            f'        // Pack data chunks into 16B aligned blocks.',
                            f'        // Critical for combining multiple messages into a single PCIe transfer.',
                            f'        uint64_t h = 0; uint32_t id = header_packed_start_{name}; std::memcpy(&h, &id, 4);',
                            f'        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);',
                            f'        std::memcpy(c.ptr, &h, 8);',
                            ADVANCE_PTR('16'),
                            f'        size_t i = 0;',
                            f'        for (; i + 1 < arr.size(); i += 2) {{',
                            f'            uint64_t val_a = 0; uint64_t val_b = 0;',
                            f'            {cpp_type} tmp_a = static_cast<{cpp_type}>(arr[i]);',
                            f'            {cpp_type} tmp_b = static_cast<{cpp_type}>(arr[i+1]);',
                            f'            std::memcpy(&val_a, &tmp_a, sizeof({cpp_type}));',
                            f'            std::memcpy(&val_b, &tmp_b, sizeof({cpp_type}));',
                            f'            std::memcpy(c.ptr, &val_a, 8);',
                            f'            std::memcpy(c.ptr + 8, &val_b, 8);',
                            ADVANCE_PTR('16'),
                            f'        }}',
                            f'        if (i < arr.size()) {{ ',
                            f'            uint64_t val_a = 0;',
                            f'            {cpp_type} tmp_a = static_cast<{cpp_type}>(arr[i]);',
                            f'            std::memcpy(&val_a, &tmp_a, sizeof({cpp_type}));',
                            f'            std::memcpy(c.ptr, &val_a, 8);',
                            ADVANCE_PTR('16'),
                            f'        }}',
                            f'        uint64_t end_h = 0; uint32_t end_id = header_end_{name}; std::memcpy(&end_h, &end_id, 4);',
                            f'        std::memcpy(c.ptr, &end_h, 8);',
                            ADVANCE_PTR('16'),
                            f'    }}'
                        ])
                    else:
                        cls.extend([
                            f'    void reserve_{name}(size_t count) {{',
                            f'        uint64_t h = 0; uint32_t id = header_for_{name}; std::memcpy(&h, &id, 4);',
                            f'        header_{name}.assign(count, h);',
                            f'    }}',
                            f'    inline void fill_{name}(Cursor& c, {cpp_type} v, int idx) {{',
                            f'        uint64_t h = header_{name}[idx];',
                            f'        std::memcpy(c.ptr, &h, 8);'
                        ])
                        if cpp_type == "bool":
                             cls.append(f'        std::memcpy(c.ptr + 8, &v, 1);')
                        else:
                             cls.append(f'        std::memcpy(c.ptr + 8, &v, {type_size});')
                        cls.extend([ADVANCE_PTR('16'), f'    }}'])
                
                else:
                    cls.extend([
                        f'    void reserve_{name}() {{',
                        f'        uint64_t h = 0; uint32_t id = header_for_{name}; std::memcpy(&h, &id, 4);',
                        f'        header_{name} = h;',
                        f'    }}',
                        f'    inline void fill_{name}(Cursor& c, {cpp_type} v) {{',
                        f'        uint64_t h = header_{name};',
                        f'        std::memcpy(c.ptr, &h, 8);'
                    ])
                    if cpp_type == "bool":
                         cls.append(f'        std::memcpy(c.ptr + 8, &v, 1);')
                    else:
                         cls.append(f'        std::memcpy(c.ptr + 8, &v, {type_size});')
                    cls.extend([ADVANCE_PTR('16'), f'    }}'])

    cls.append('};')
    return "\n".join(cls)

def generate_all(proto_file, syntax="proto3"):
    msgs = parse_proto(proto_file, syntax)
    
    out = [
        '#pragma once',
        '#include "workload.h"',
        '#include "benchmark_data.h"',
        '#include <vector>',
        '#include <string>',
        '#include <cstring>',
        ''
    ]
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
        for dep in dependency_graph[n]: visit(dep)
        visiting.remove(n)
        visited.add(n)
        sorted_msg_names.append(n)

    for m in known: visit(m)

    out = [gen_header_preamble()]
    for name in sorted_msg_names:
        out.append(gen_wrapper_class(name, msgs[name], known, syntax))
    return '\n'.join(out)

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description="Generate C++ FPGA memory alignment wrappers.")
    parser.add_argument("-i", "--input", required=True, help="Path to the .proto file")
    parser.add_argument("--syntax", choices=["proto2", "proto3"], default="proto3", help="Protobuf syntax version")
    
    args = parser.parse_args()
    logging.basicConfig(level=logging.INFO, format='[%(levelname)s] %(message)s')
    
    print(generate_all(args.input, args.syntax))
