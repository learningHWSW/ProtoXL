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



"""

def gen_wrapper(msg_name, fields):
    cls = []
    
    # ----------------------------------------------------------------------
    # DynBuf
    # ----------------------------------------------------------------------
    cls.append('class DynBuf {')
    cls.append('public:')
    cls.append('    uint8_t* data = nullptr;')
    cls.append('    size_t size = 0;')
    cls.append('    size_t capacity = 0;')
    cls.append('    float growth = 1.5f;')
    cls.append('')
    cls.append('    DynBuf(size_t initial = 256, float g = 1.5f) : growth(g) {')
    cls.append('        capacity = initial;')
    cls.append('        data = new uint8_t[capacity];')
    cls.append('    }')
    cls.append('')
    cls.append('    ~DynBuf() { delete[] data; }')
    cls.append('')
    cls.append('    void reserve(size_t n) {')
    cls.append('        if (n <= capacity) return;')
    cls.append('        size_t new_cap = capacity;')
    cls.append('        while (new_cap < n) new_cap = static_cast<size_t>(new_cap * growth);')
    cls.append('        uint8_t* newbuf = new uint8_t[new_cap];')
    cls.append('        memcpy(newbuf, data, size);')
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
    cls.append('')
    cls.append('    static constexpr size_t HDR = 32;')
    cls.append('    static constexpr size_t STR_SLOT = 1024;')
    cls.append('')

    # per-field block count
    for typ, name, fnum in fields:
        cls.append(f'    size_t blk_count_for_{name} = 0;')
    cls.append('')

    # Constructor allocates enough for all string slots
    string_fields = [name for typ, name, _ in fields if typ in ["string", "bytes"]]
    total_string_slots = len(string_fields) * 1024 + 32

    cls.append(f'    FPGA_Friendly_{msg_name}() : flat_buf(HDR + {total_string_slots} , 10) {{}}')
    cls.append('')

    # offset pointer
    cls.append('    size_t tmp_off = HDR;')
    cls.append('')

    # ---- set_<field> methods ----
    for typ, name, fnum in fields:
        cpp_type, varint_type = TYPE_MAP[typ]

        # ------------------------------------------------------------
        # STRING FIELD
        # ------------------------------------------------------------
        if typ in ["string", "bytes"]:
            cls.append(f'    void set_{name}(const std::string &s) {{')
            cls.append('        size_t ro = tmp_off;')
            #cls.append('        flat_buf.reserve(ro + 1024);')
            cls.append('        flat_buf.data[ro + 0] = 1;         // present flag')
            cls.append('        flat_buf.data[ro + 1] = 2;         // length-delimited')
            cls.append('        flat_buf.data[ro + 2] = 0;         // varint_type unused')
            cls.append('')
            # ---- fnum manual byte store ----
            cls.append(f'        uint16_t fnum = {fnum};')
            cls.append('        flat_buf.data[ro + 3] = fnum & 0xFF;')
            cls.append('        flat_buf.data[ro + 4] = (fnum >> 8) & 0xFF;')
            cls.append('')
            # ---- len manual byte store ----
            cls.append('        uint16_t len = static_cast<uint16_t>(s.size());')
            cls.append('        flat_buf.data[ro + 5] = len & 0xFF;')
            cls.append('        flat_buf.data[ro + 6] = (len >> 8) & 0xFF;')
            cls.append('')
            cls.append('        // ---- first 24 bytes ----')
            cls.append('        size_t first_len = (len <= 24) ? len : 24;')
            cls.append('        flat_buf.reserve(ro + 8 + first_len);')
            cls.append('        memcpy(&flat_buf.data[ro + 8], s.data(), first_len);')
            cls.append('        if (first_len < 24)')
            cls.append('            memset(&flat_buf.data[ro + 8 + first_len], 0, 24 - first_len);')
            cls.append('        ro += 32;')
            cls.append('        size_t blocks = 1;')
            cls.append('')
            cls.append('        // ---- remaining 32B chunks ----')
            cls.append('        size_t offset = 24;')
            cls.append('        while (offset < len) {')
            cls.append('            size_t chunk_len = (len - offset >= 32) ? 32 : (len - offset);')
            cls.append('            flat_buf.reserve(ro + chunk_len);')
            cls.append('            memcpy(&flat_buf.data[ro], s.data() + offset, chunk_len);')
            cls.append('            if (chunk_len < 32) memset(&flat_buf.data[ro + chunk_len], 0, 32 - chunk_len);')
            cls.append('            offset += chunk_len;')
            cls.append('            ro += 32;')
            cls.append('            blocks++;')
            cls.append('        }')
            cls.append(f'        blk_count_for_{name} = blocks;')
            cls.append('        tmp_off = ro;')
            cls.append('        flat_buf.size = tmp_off;')
            cls.append('    }')
            cls.append('')
        # ------------------------------------------------------------
        # VARINT FIELD (non-string)
        # ------------------------------------------------------------
        else:
            cls.append(f'    void set_{name}(int64_t v) {{');
            cls.append('        size_t ro = tmp_off;');
            cls.append('        flat_buf.reserve(ro + 32);');
            cls.append('        flat_buf.data[ro + 0] = 1;  // present');
            cls.append('        flat_buf.data[ro + 1] = 0;  // varint field');
            cls.append(f'        flat_buf.data[ro + 2] = {varint_type};');
            cls.append('')
            cls.append(f'        uint16_t fnum = {fnum};');
            cls.append('        flat_buf.data[ro + 3] = fnum & 0xFF;');
            cls.append('        flat_buf.data[ro + 4] = (fnum >> 8) & 0xFF;');
            cls.append('')
            cls.append('        uint64_t tmp = v;');
            cls.append('        for (int i = 0; i < 8; ++i) {');
            cls.append('            flat_buf.data[ro + 8 + i] = (tmp >> (8 * i) & 0xFF);');
            cls.append('        }');
            cls.append('')
            cls.append('        memset(&flat_buf.data[ro + 16], 0, 16);');
            cls.append(f'        blk_count_for_{name} = 1;');
            cls.append('        tmp_off += 32;');
            cls.append('        flat_buf.size = tmp_off;');
            cls.append('    }');
            cls.append('');

    # ----------------------------------------------------------------------
    # total_blocks()
    # ----------------------------------------------------------------------
    cls.append('    size_t total_blocks() const {')
    cls.append('        size_t sum = 0;')
    for typ, name, fnum in fields:
        cls.append(f'        sum += blk_count_for_{name};')
    cls.append('        return sum;')
    cls.append('    }')
    cls.append('')



    cls.append('    const uint8_t* data() const { return flat_buf.data; }')
    cls.append('    size_t size() const { return flat_buf.size; }')
    cls.append('};')
    cls.append('')

    return "\n".join(cls)

"""

def gen_wrapper(msg_name, fields):
    cls = []
    
    
    # ----------------------------------------------------------------------  
    # DynBuf  
    # ----------------------------------------------------------------------  
    cls.append('class DynBuf {')  
    cls.append('public:')  
    cls.append('    uint8_t* data = nullptr;')  
    cls.append('    size_t size = 0;')  
    cls.append('    size_t capacity = 0;')  
    cls.append('    float growth = 1.5f;')  
    cls.append('')  
    cls.append('    DynBuf(size_t initial = 256, float g = 1.5f) : growth(g) {')  
    cls.append('        capacity = initial;')  
    cls.append('        data = new uint8_t[capacity];')  
    cls.append('    }')  
    cls.append('')  
    cls.append('    ~DynBuf() { delete[] data; }')  
    cls.append('')  
    cls.append('    void reserve(size_t n) {')  
    cls.append('        if (n <= capacity) return;')  
    cls.append('        size_t new_cap = capacity;')  
    cls.append('        while (new_cap < n) new_cap = static_cast<size_t>(new_cap * growth);')  
    cls.append('        uint8_t* newbuf = new uint8_t[new_cap];')  
    cls.append('        memcpy(newbuf, data, size);')  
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
    cls.append('')  
    cls.append('    static constexpr size_t HDR = 32;')  
    cls.append('    static constexpr size_t STR_SLOT = 1024;')  
    cls.append('')  
    
    # per-field block count  
    for typ, name, fnum in fields:  
        cls.append(f'    size_t blk_count_for_{name} = 0;')  
    cls.append('')  
    
    # Constructor  
    string_fields = [name for typ, name, _ in fields if typ in ["string", "bytes"]]  
    total_string_slots = len(string_fields) * 1024 + 32  
    cls.append(f'    FPGA_Friendly_{msg_name}() : flat_buf(HDR + {total_string_slots}, 10) {{}}')  
    cls.append('')  
    
    cls.append('    size_t tmp_off = HDR;')  
    cls.append('')  
    
    # ---- set_<field> methods ----  
    for typ, name, fnum in fields:  
        cpp_type, varint_type = TYPE_MAP[typ]  
    
        # STRING FIELD  
        if typ in ["string", "bytes"]:  
            cls.append(f'    void set_{name}(const std::string &s) {{')  
            cls.append('        size_t ro = tmp_off;')  
            cls.append('        size_t len = s.size();')  
            cls.append('')  
            #cls.append('        // ---- reserve only if string length exceeds STR_SLOT ----')  
            cls.append('        if (len > STR_SLOT) flat_buf.reserve(ro + 32 + len);')
            #cls.append('        flat_buf.reserve(ro + 32 + len);')
            cls.append('')  
            cls.append('        // ---- header 32B ----')  
            cls.append('        flat_buf.data[ro + 0] = 1;  // present')  
            cls.append('        flat_buf.data[ro + 1] = 2;  // length-delimited')  
            cls.append('        flat_buf.data[ro + 2] = 0;  // varint_type unused')  
            cls.append(f'        uint16_t fnum = {fnum};')  
            cls.append('        flat_buf.data[ro + 3] = fnum & 0xFF;')  
            cls.append('        flat_buf.data[ro + 4] = (fnum >> 8) & 0xFF;')  
            cls.append('        uint16_t store_len = len;')  
            cls.append('        flat_buf.data[ro + 5] = store_len & 0xFF;')  
            cls.append('        flat_buf.data[ro + 6] = (store_len >> 8) & 0xFF;')  
            cls.append('')  
            cls.append('        // ---- first 24 bytes ----')  
            cls.append('        size_t first_len = (len <= 24) ? len : 24;')  
            cls.append('        memcpy(&flat_buf.data[ro + 8], s.data(), first_len);')  
            cls.append('        if (first_len < 24) memset(&flat_buf.data[ro + 8 + first_len], 0, 24 - first_len);')  
            cls.append('        ro += 32;')  
            cls.append('')  
            cls.append('        // ---- remaining 32B chunks ----')  
            cls.append('        size_t offset = 24;')  
            cls.append('        size_t blocks = 1;')  
            cls.append('        while (offset < len) {')  
            cls.append('            size_t chunk_len = (len - offset >= 32) ? 32 : (len - offset);')  
            cls.append('            memcpy(&flat_buf.data[ro], s.data() + offset, chunk_len);')  
            cls.append('            if (chunk_len < 32) memset(&flat_buf.data[ro + chunk_len], 0, 32 - chunk_len);')  
            cls.append('            offset += chunk_len;')  
            cls.append('            ro += 32;')  
            cls.append('            blocks++;')  
            cls.append('        }')  
            cls.append(f'        blk_count_for_{name} = blocks;')  
            cls.append('        tmp_off = ro;')  
            cls.append('        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;')  
            cls.append('    }')  
            cls.append('')  
    
        # VARINT FIELD  
        else:  
            cls.append(f'    void set_{name}(int64_t v) {{')  
            cls.append('        size_t ro = tmp_off;')  
            cls.append('        flat_buf.reserve(ro + 32);')  
            cls.append('        flat_buf.data[ro + 0] = 1;  // present')  
            cls.append('        flat_buf.data[ro + 1] = 0;  // varint')  
            cls.append(f'        flat_buf.data[ro + 2] = {varint_type};')  
            cls.append(f'        uint16_t fnum = {fnum};')  
            cls.append('        flat_buf.data[ro + 3] = fnum & 0xFF;')  
            cls.append('        flat_buf.data[ro + 4] = (fnum >> 8) & 0xFF;')  
            cls.append('        uint64_t tmp = v;')  
            cls.append('        for (int i=0;i<8;i++) flat_buf.data[ro + 8 + i] = (tmp >> (8*i)) & 0xFF;')  
            cls.append('        memset(&flat_buf.data[ro + 16], 0, 16);')  
            cls.append(f'        blk_count_for_{name} = 1;')  
            cls.append('        tmp_off += 32;')  
            cls.append('        flat_buf.size = tmp_off;')  
            cls.append('    }')  
            cls.append('')  
    
    # ----------------------------------------------------------------------  
    # total_blocks()  
    # ----------------------------------------------------------------------  
    cls.append('    size_t total_blocks() const {')  
    cls.append('        size_t sum = 0;')  
    for typ, name, fnum in fields:  
        cls.append(f'        sum += blk_count_for_{name};')  
    cls.append('        return sum;')  
    cls.append('    }')  
    cls.append('')  
    
    cls.append('    const uint8_t* data() const { return flat_buf.data; }')  
    cls.append('    size_t size() const { return flat_buf.size; }')  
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
