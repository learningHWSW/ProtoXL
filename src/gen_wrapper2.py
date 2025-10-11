#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
gen_wrapper.py
proto -> FPGA-friendly C++ flat buffer wrapper generator

Usage:
    python gen_wrapper.py your_message.proto > generated_wrappers.h

Features:
- HDR = 32, REC = 16 layout (fnum @ ro+4 (2B), value @ ro+8 (8B))
- Constructor initializes PF type, varint_type, and field number once.
- set_xxx(...) writes only present flag and 8-byte value (memcpy of uint64_t).
- Uses memcpy for fnum and value writes for speed.
- Note: Endianness: this writes native little-endian bytes via memcpy. If your FPGA expects a different endianness, switch to byte-wise writes.
"""
from textwrap import dedent
import re
import sys

# Map proto type -> (C++ type to accept, varint_type code)
TYPE_MAP = {
    "int32":  ("int32_t", 2),
    "int64":  ("int64_t", 3),
    "uint32": ("uint32_t", 0),
    "uint64": ("uint64_t", 1),
    "sint32": ("int32_t", 4),
    "sint64": ("int64_t", 5),
    "bool":   ("bool", 6),
    "Enum":   ("int32_t", 7),
}

# Accept optional|required|repeated field declarations of simple form
FIELD_DECL_RE = re.compile(
    r'^(optional|required|repeated)\s+([A-Za-z0-9_]+)\s+([A-Za-z0-9_]+)\s*=\s*([0-9]+)\s*;'
)

def parse_proto(proto_path):
    """
    Parse a very simple subset of .proto:
      message NAME {
        optional|required|repeated TYPE NAME = NUM;
        ...
      }
    Only fields whose TYPE is in TYPE_MAP are kept.
    """
    messages = {}
    current = None
    with open(proto_path, 'r', encoding='utf-8') as f:
        for raw in f:
            line = raw.strip()
            if not line or line.startswith('//'):
                continue
            # message start
            if line.startswith('message '):
                # support "message Name {" or "message Name"
                parts = line.split()
                if len(parts) >= 2:
                    current = parts[1].strip('{').strip()
                    messages[current] = []
                continue
            # message end
            if current and line.startswith('}'):
                current = None
                continue
            # inside message: try to match field decl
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
    #include <cstddef>
    #include <iostream>
    #include <chrono>
    
    // Flat layout:
    // HDR = 32 bytes header region
    // REC = 16 bytes per-field record
    // Record layout (off from record base 'ro'):
    //  ro + 0 : present (1 byte)
    //  ro + 1 : PF type  (1 byte)  (e.g., PF_VARINT)
    //  ro + 2 : varint_type (1 byte)
    //  ro + 3 : reserved/pad (1 byte)
    //  ro + 4 : field number (uint16_t)
    //  ro + 6 : reserved/pad (2 bytes)
    //  ro + 8 : value (8 bytes) -- always stored as 8 bytes (use memcpy of uint64_t)
    //
    // This layout aligns field number at +4 and value at +8 for efficient DRAM/AXI access.
    enum PFType : uint8_t { PF_VARINT = 0 };
    ''')

def gen_wrapper(msg_name, fields):
    """
    Generate a single C++ class that:
      - has std::vector<uint8_t> flat_buf
      - constructor initializes metadata (PF type, varint_type, fnum)
      - set_<fieldname>(type v) sets present flag and writes 8-byte value
    """
    n = len(fields)
    cls = []
    cls.append(f'class FPGA_Friendly_{msg_name} ' + '{')
    cls.append('public:')
    cls.append('    std::vector<uint8_t> flat_buf;')
    cls.append('')
    cls.append('    static constexpr size_t HDR = 32;')
    cls.append('    static constexpr size_t REC = 16;')
    cls.append(f'    static constexpr size_t kNumFields = {n};')
    cls.append('')
    # Constructor
    cls.append(f'    FPGA_Friendly_{msg_name}() {{')
    cls.append('        // Allocate and zero the buffer')
    cls.append('        flat_buf.assign(HDR + REC * kNumFields, 0);')
    cls.append('')
    cls.append('        // Initialize per-field constant metadata once:')
    for idx, (typ, name, fnum) in enumerate(fields):
        cpp_type, varint_type = TYPE_MAP[typ]
        cls.append('        {')
        cls.append(f'            size_t ro = HDR + {idx} * REC;')
        #cls.append('            // PF type and varint type are fixed per-field')
        cls.append(f'            flat_buf[ro + 1] = PF_VARINT;')
        cls.append(f'            flat_buf[ro + 2] = {varint_type};')
        #cls.append('            // store field number as 2-byte value (native-endian via memcpy)')
        cls.append(f'            uint16_t fnum = {fnum};')
        cls.append('            memcpy(&flat_buf[ro + 4], &fnum, sizeof(fnum));')
        cls.append('        }')
    cls.append('    }')
    cls.append('')
    
    
    # set_ methods
    for idx, (typ, name, fnum) in enumerate(fields):
        cpp_type, varint_type = TYPE_MAP[typ]
        cls.append(f'    void set_{name}({cpp_type} v) ' + '{')
        cls.append(f'        size_t ro = HDR + {idx} * REC;')
        #cls.append('        // mark present')
        cls.append('        flat_buf[ro + 0] = 1;')
        #cls.append('        // Always write 8 bytes for value area for alignment; cast to uint64_t first')
        cls.append('        uint64_t tmp = static_cast<uint64_t>(v);')
        cls.append('        memcpy(&flat_buf[ro + 8], &tmp, sizeof(tmp));')
        cls.append('    }')
        cls.append('')
        

    # buffer accessor
    cls.append('    const std::vector<uint8_t>& buffer() const { return flat_buf; }')
    cls.append('};')
    cls.append('')
    return '\n'.join(cls)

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
