import re

proto_file = "product.proto"
output_header = "benchmark_runner.h"

def parse_proto_messages(content):
    msgs = {}
    current_msg = None
    lines = content.split('\n')
    for line in lines:
        line = line.strip()
        if not line or line.startswith('//'):
            continue
        m_start = re.match(r"message\s+(\w+)\s*\{", line)
        if m_start:
            current_msg = m_start.group(1)
            msgs[current_msg] = []
            continue
        if line == "}" and current_msg:
            current_msg = None
            continue
        m_field = re.match(r"(optional|required|repeated)\s+(\w+)\s+(\w+)\s*=\s*(\d+);", line)
        if m_field and current_msg:
            msgs[current_msg].append(m_field.groups())
    return msgs

def generate():
    try:
        with open(proto_file, "r") as f:
            content = f.read()
    except FileNotFoundError:
        print(f"Error: {proto_file} not found.")
        return

    msgs = parse_proto_messages(content)
    known_msgs = set(msgs.keys())

    lines = []
    lines.append("#pragma once")
    lines.append('#include "fpga_wrappers.h"')
    lines.append('#include "benchmark_data.h"')
    lines.append("")
    
    # 1. Forward Declarations (Declare setters for all messages recursively)
    lines.append("// Forward Declarations for recursive calls")
    for m_name in msgs:
        lines.append(f"void run_setters_{m_name}(FPGA_Friendly_{m_name}& wrapper, const RawData_{m_name}& raw);")
    lines.append("")
    
    # 2. Implementations (Setters for each message type)
    for m_name, fields in msgs.items():
        lines.append(f"inline void run_setters_{m_name}(FPGA_Friendly_{m_name}& wrapper, const RawData_{m_name}& raw) {{")
        
        for qual, ftype, fname, _ in fields:
            is_repeated = (qual == "repeated")
            is_submsg = (ftype in known_msgs)
            
            if is_submsg:
                # [Nested Message Logic]
                # 1. Start Tag -> 2. Create Shared Wrapper -> 3. Recursion -> 4. End Tag
                if is_repeated:
                    lines.append(f"    // Repeated SubMessage: {fname}")
                    lines.append(f"    for (const auto& item : raw.{fname}) {{")
                    lines.append(f"        wrapper.start_{fname}();")
                    # [Key Logic] Create child wrapper that shares the parent's buffer (using wrapper.get_buffer())
                    lines.append(f"        FPGA_Friendly_{ftype} nested_{fname}(wrapper.get_buffer());")
                    lines.append(f"        run_setters_{ftype}(nested_{fname}, item);")
                    lines.append(f"        wrapper.end_{fname}();")
                    lines.append(f"    }}")
                else:
                    lines.append(f"    // Single SubMessage: {fname}")
                    lines.append(f"    wrapper.start_{fname}();")
                    lines.append(f"    FPGA_Friendly_{ftype} nested_{fname}(wrapper.get_buffer());")
                    lines.append(f"    run_setters_{ftype}(nested_{fname}, raw.{fname});")
                    lines.append(f"    wrapper.end_{fname}();")
            
            else:
                # [Basic Type Logic]
                if is_repeated:
                    lines.append(f"    wrapper.set_{fname}(raw.{fname});")
                else:
                    if ftype in ["string", "bytes"]:
                        lines.append(f"    wrapper.set_{fname}(raw.{fname}.data(), raw.{fname}.size());")
                    else:
                        lines.append(f"    wrapper.set_{fname}(raw.{fname});")
        
        lines.append("}")
        lines.append("")

    with open(output_header, "w") as f:
        f.write("\n".join(lines))
    print(f"Generated {output_header} with Shared Buffer Logic")

if __name__ == "__main__":
    generate()