#!/usr/bin/env python3
# -*- coding: utf-8 -*-

from textwrap import dedent
import re
import sys


TYPE_MAP = {
    "int32":  ("int32_t", 2),
    "int64":  ("int64_t", 3),
    "uint32": ("uint32_t", 0),
    "uint64": ("uint64_t", 1),
    "sint32": ("int32_t", 4),
    "sint64": ("int64_t", 5),
    "bool":   ("int32_t", 6),
    "Enum":   ("int32_t", 7),
}

FIELD_DECL_RE = re.compile(r'^(optional|required)\s+([A-Za-z0-9_]+)\s+([A-Za-z0-9_]+)\s*=\s*([0-9]+)\s*;')

def parse_proto(proto_path):
    messages = {}
    current = None
    with open(proto_path, 'r', encoding='utf-8') as f:
        for raw in f:
            line = raw.strip()
            if not line or line.startswith('//'):
                continue
            if line.startswith('message '):
                current = line.split()[1]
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

def le32_write_lines(val_expr, dest_expr):
    return dedent(f'''
          flat_buf[{dest_expr}]     = static_cast<uint8_t>(({val_expr}) & 0xff);
          flat_buf[{dest_expr} + 1] = static_cast<uint8_t>((({val_expr}) >> 8) & 0xff);
          flat_buf[{dest_expr} + 2] = static_cast<uint8_t>((({val_expr}) >> 16) & 0xff);
          flat_buf[{dest_expr} + 3] = static_cast<uint8_t>((({val_expr}) >> 24) & 0xff);
    ''')

def gen_header_preamble():
    return dedent(r'''
    #pragma once
    #include <cstdint>
    #include <vector>
    #include <cstddef>
    
    enum PFType : uint8_t { PF_VARINT=0 };

    // Layout:
    // [0..31] header (32B)
    // [32..32+N*16-1] field records (16B each)
    ''')

def gen_wrapper(msg_name, fields):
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
    cls.append(f'    FPGA_Friendly_{msg_name}() {{')
    cls.append('        flat_buf.assign(HDR + REC * kNumFields, 0);')
    cls.append('    } ')
    cls.append('')
    for idx, (typ, name, fnum) in enumerate(fields):
        cpp_type, varint_type = TYPE_MAP[typ]
        s = []
        s.append(f'    void set_{name}({cpp_type} v) ' + '{')
        s.append(f'        size_t ro = HDR + {idx} * REC;')
        s.append('        flat_buf[ro + 0] = 1;')
        s.append('        flat_buf[ro + 1] = PF_VARINT;')
        s.append(f'       flat_buf[ro + 2] = {varint_type};')
        s.append(f'       flat_buf[ro + 3] = static_cast<uint8_t>(({fnum}) & 0xff);')
        s.append(f'       flat_buf[ro + 4] = static_cast<uint8_t>((({fnum}) >> 8) & 0xff);')
        s.append('        uint32_t d0 = static_cast<uint32_t>(v);')
        s.append('        uint32_t d1 = static_cast<uint32_t>((static_cast<uint64_t>(v) >> 32) & 0xffffffffu);')
        s.append(le32_write_lines('d0', 'ro + 5'))
        s.append(le32_write_lines('d1', 'ro + 9'))
        s.append('    }')
        s.append('')
        cls.append('\n'.join(s))
    cls.append('};')
    return '\n'.join(cls)

def generate(proto_file):
    msgs = parse_proto(proto_file)
    out = [gen_header_preamble()]
    for name, fields in msgs.items():
        out.append(gen_wrapper(name, fields))
    return '\n'.join(out)

if __name__ == '__main__':
    if len(sys.argv) != 2:
        print('Usage: python generate_fpga_wrapper_varint_only.py your_message.proto')
        sys.exit(1)
    proto = sys.argv[1]
    sys.stdout.write(generate(proto))
