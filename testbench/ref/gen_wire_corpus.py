#!/usr/bin/env python3
"""
Builds golden Protobuf wire-format files from a benchmark's .proto + .inc.

The .inc files hold the actual field values the ProtoXL host replays (the C++
RuntimeIncParser reads the same _Set_F1 functions).  Replaying them through the
real protobuf runtime gives wire bytes that are golden by construction -- the
same bytes the software benchmark would write to testbench/sw/<suite>/results/.

That makes this both the corpus generator for the reference deserializer and an
independent oracle: protobuf produced the bytes, so protobuf's own parse of them
is a check the reference model cannot collude with.

    python3 gen_wire_corpus.py -p benchmark.proto -c benchmark.inc -o corpus/
"""
import argparse
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from google.protobuf import descriptor_pb2, descriptor_pool, message_factory


def load_pool(proto_path):
    proto_path = Path(proto_path).resolve()
    with tempfile.NamedTemporaryFile(suffix=".desc", delete=False) as tmp:
        out = tmp.name
    r = subprocess.run(
        ["protoc", f"-I{proto_path.parent}", f"--descriptor_set_out={out}",
         "--include_imports", str(proto_path)],
        capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        sys.exit(f"protoc failed for {proto_path}")
    fds = descriptor_pb2.FileDescriptorSet()
    fds.ParseFromString(Path(out).read_bytes())
    Path(out).unlink()

    pool = descriptor_pool.DescriptorPool()
    for f in fds.file:
        pool.Add(f)
    return pool, fds


# ---------------------------------------------------------------- value parsing

STR_RE = re.compile(r'^"((?:[^"\\]|\\.)*)"$')


def unescape(s):
    """Decode a C++ string literal body in a single left-to-right pass.

    Chained .replace() calls are order-dependent and get this wrong: in the
    literal "a\\\\nb" the characters are backslash, backslash, n, so the value is
    a backslash followed by 'n' -- but a pass that substitutes \\n first turns it
    into a newline. Stack Overflow post bodies are full of such sequences.
    """
    out = []
    i = 0
    simple = {'n': '\n', 't': '\t', 'r': '\r', '0': '\0', 'a': '\a', 'b': '\b',
              'f': '\f', 'v': '\v', '\\': '\\', '"': '"', "'": "'", '?': '?'}
    while i < len(s):
        ch = s[i]
        if ch != '\\' or i + 1 >= len(s):
            out.append(ch)
            i += 1
            continue
        nxt = s[i + 1]
        if nxt in simple:
            out.append(simple[nxt])
            i += 2
        elif nxt == 'x':
            j = i + 2
            hexd = ''
            while j < len(s) and len(hexd) < 2 and s[j] in '0123456789abcdefABCDEF':
                hexd += s[j]; j += 1
            if hexd:
                out.append(chr(int(hexd, 16))); i = j
            else:
                out.append(nxt); i += 2
        elif nxt in '01234567':
            j = i + 1
            octd = ''
            while j < len(s) and len(octd) < 3 and s[j] in '01234567':
                octd += s[j]; j += 1
            out.append(chr(int(octd, 8))); i = j
        else:
            out.append(nxt)
            i += 2
    return ''.join(out)


T_ = descriptor_pb2.FieldDescriptorProto

# Width and signedness per proto type, for the C++ truncation rule below.
INT_RANGE = {
    T_.TYPE_INT32: (32, True),   T_.TYPE_SINT32: (32, True),
    T_.TYPE_SFIXED32: (32, True), T_.TYPE_ENUM: (32, True),
    T_.TYPE_INT64: (64, True),   T_.TYPE_SINT64: (64, True),
    T_.TYPE_SFIXED64: (64, True),
    T_.TYPE_UINT32: (32, False), T_.TYPE_FIXED32: (32, False),
    T_.TYPE_UINT64: (64, False), T_.TYPE_FIXED64: (64, False),
}


def coerce_int(val, field):
    """Apply C++ integer conversion.

    The .inc writes literals like set_f12(0xffffffffU) against an int32 field;
    C++ silently truncates to -1 where Python protobuf raises.  Reproducing the
    truncation is what keeps these wire bytes identical to the ones the software
    benchmark emits.
    """
    if field is None or field.type not in INT_RANGE:
        return val
    bits, signed = INT_RANGE[field.type]
    val &= (1 << bits) - 1
    if signed and val >= (1 << (bits - 1)):
        val -= (1 << bits)
    return val


def parse_value(tok, field):
    """Convert one .inc literal into a Python value for `field`."""
    tok = tok.strip()

    m = STR_RE.match(tok)
    if m:
        raw = unescape(m.group(1))
        # bytes fields need bytes, string fields need str
        if field is not None and field.type == field.TYPE_BYTES:
            return raw.encode("utf-8", "surrogateescape")
        return raw

    if tok in ("true", "false"):
        return tok == "true"

    # Enum constant, written as Scope::CONST in the .inc
    if "::" in tok:
        name = tok.split("::")[-1]
        if field is not None and field.enum_type is not None:
            v = field.enum_type.values_by_name.get(name)
            if v is None:
                raise ValueError(f"unknown enum constant {tok}")
            return v.number
        raise ValueError(f"enum literal {tok} on non-enum field")

    # Numeric: strip C++ integer suffixes before parsing.
    body = tok.rstrip("uUlL")
    try:
        if body.lower().startswith("0x") or body.lower().startswith("-0x"):
            return coerce_int(int(body, 16), field)
        if "." in body or "e" in body.lower():
            return float(body)
        return coerce_int(int(body), field)
    except ValueError:
        raise ValueError(f"unparseable literal {tok!r}")


def split_until_close(text):
    """Return (content-before-the-closing-brace, closed?).

    The brace must not be inside a string literal -- benchmark data contains
    quoted text with braces and commas in it.
    """
    in_str, esc = False, False
    for i, ch in enumerate(text):
        if in_str:
            if esc:
                esc = False
            elif ch == "\\":
                esc = True
            elif ch == '"':
                in_str = False
            continue
        if ch == '"':
            in_str = True
        elif ch == "}":
            return text[:i], True
    return text, False


def split_args(s):
    """Split a C++ argument list on commas that are not inside strings."""
    out, depth, cur, in_str, esc = [], 0, [], False, False
    for ch in s:
        if in_str:
            cur.append(ch)
            if esc:
                esc = False
            elif ch == "\\":
                esc = True
            elif ch == '"':
                in_str = False
            continue
        if ch == '"':
            in_str = True
            cur.append(ch)
        elif ch in "([{":
            depth += 1
            cur.append(ch)
        elif ch in ")]}":
            depth -= 1
            cur.append(ch)
        elif ch == "," and depth == 0:
            out.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur:
        out.append("".join(cur).strip())
    return out


# ---------------------------------------------------------------- .inc parsing

FUNC_RE = re.compile(r"^\s*int\s+(\w+)_Set_F1\s*\(")
ASSIGN_RE = re.compile(r"^[\w:]+\s*\*\s*(\w+)\s*=\s*(\w+)->mutable_(\w+)\(\)\s*;")
CALL_RE = re.compile(r"^(\w+)->(set|add)_(\w+)\((.*)\)\s*;\s*$")
ARR_DECL_RE = re.compile(r"^static\s+const\s+[\w:]+\s*\**\s*(\w+)\s*\[\]\s*=\s*\{(.*)$")
ADD_RANGE_RE = re.compile(r"^(\w+)->mutable_(\w+)\(\)->Add\(\s*(\w+)\s*,")
ADD_ONE_RE = re.compile(r"^(\w+)->mutable_(\w+)\(\)->Add\(\s*(.+?)\s*\)\s*;")
# Repeated strings come as a range-for over a static array, e.g. for (const char* val : name_data_0) message->add_field(val);
FOR_ADD_RE = re.compile(
    r"^for\s*\(\s*const\s+char\s*\*\s*\w+\s*:\s*(\w+)\s*\)\s*(\w+)->add_(\w+)\(\s*\w+\s*\)\s*;")


def field_of(msg, name):
    """Fields are lowercased in the .inc; descriptors keep the .proto casing."""
    for f in msg.DESCRIPTOR.fields:
        if f.name.lower() == name.lower():
            return f
    return None


def strip_comments(line):
    out, in_str, esc = [], False, False
    i = 0
    while i < len(line):
        ch = line[i]
        if in_str:
            out.append(ch)
            if esc:
                esc = False
            elif ch == "\\":
                esc = True
            elif ch == '"':
                in_str = False
        else:
            if ch == '"':
                in_str = True
                out.append(ch)
            elif ch == "/" and i + 1 < len(line) and line[i + 1] == "/":
                break
            else:
                out.append(ch)
        i += 1
    return "".join(out)


def build_message(lines, root_msg):
    """Replay one _Set_F1 body against a live protobuf message."""
    vars_ = {"message": root_msg}
    arrays = {}
    collecting = None          # (name, [tokens]) while a static array spans lines

    for raw in lines:
        line = strip_comments(raw).strip()
        if not line:
            continue

        if collecting is not None:
            name, toks = collecting
            chunk, closed = split_until_close(line)
            toks.extend(split_args(chunk))
            if closed:
                arrays[name] = [t for t in toks if t]
                collecting = None
            continue

        m = ARR_DECL_RE.match(line)
        if m:
            name, rest = m.group(1), m.group(2)
            chunk, closed = split_until_close(rest)
            toks = split_args(chunk)
            if closed:
                arrays[name] = [t for t in toks if t]
            else:
                collecting = (name, toks)
            continue

        m = ASSIGN_RE.match(line)
        if m:
            var, parent, fname = m.group(1), m.group(2), m.group(3)
            pobj = vars_.get(parent)
            if pobj is None:
                raise ValueError(f"unknown variable {parent}")
            fd = field_of(pobj, fname)
            if fd is None:
                raise ValueError(f"unknown field {fname} on {pobj.DESCRIPTOR.name}")
            if fd.is_repeated:
                vars_[var] = pobj.__getattribute__(fd.name).add()
            else:
                sub = getattr(pobj, fd.name)
                sub.SetInParent()      # mark present even if no scalar is set
                vars_[var] = sub
            continue

        m = FOR_ADD_RE.match(line)
        if m:
            arr, obj, fname = m.group(1), m.group(2), m.group(3)
            tobj = vars_.get(obj)
            fd = field_of(tobj, fname) if tobj is not None else None
            if fd is None or arr not in arrays:
                raise ValueError(f"bad range-for add on {fname}")
            vals = [parse_value(t, fd) for t in arrays[arr]]
            getattr(tobj, fd.name).extend(vals)
            continue

        m = ADD_RANGE_RE.match(line)
        if m:
            obj, fname, arr = m.group(1), m.group(2), m.group(3)
            tobj = vars_.get(obj)
            fd = field_of(tobj, fname)
            if fd is None or arr not in arrays:
                raise ValueError(f"bad Add range on {fname}")
            vals = [parse_value(t, fd) for t in arrays[arr]]
            getattr(tobj, fd.name).extend(vals)
            continue

        m = ADD_ONE_RE.match(line)
        if m:
            obj, fname, val = m.group(1), m.group(2), m.group(3)
            tobj = vars_.get(obj)
            fd = field_of(tobj, fname)
            if fd is None:
                raise ValueError(f"unknown field {fname}")
            getattr(tobj, fd.name).append(parse_value(val, fd))
            continue

        m = CALL_RE.match(line)
        if m:
            obj, verb, fname, args = m.group(1), m.group(2), m.group(3), m.group(4)
            tobj = vars_.get(obj)
            if tobj is None:
                raise ValueError(f"unknown variable {obj}")
            fd = field_of(tobj, fname)
            if fd is None:
                raise ValueError(f"unknown field {fname} on {tobj.DESCRIPTOR.name}")
            arg = split_args(args)[0]
            val = parse_value(arg, fd)
            if verb == "add" or fd.is_repeated:
                getattr(tobj, fd.name).append(val)
            else:
                setattr(tobj, fd.name, val)
            continue

        # Reserve(), return, braces and anything else are irrelevant to the value set.

    return root_msg


def brace_delta(text):
    """Net brace depth change, ignoring braces inside string literals.

    Benchmark data contains code snippets, so counting raw braces closes a
    function body early and silently drops every field after that point.
    """
    depth, in_str, esc = 0, False, False
    for ch in text:
        if in_str:
            if esc:
                esc = False
            elif ch == "\\":
                esc = True
            elif ch == '"':
                in_str = False
            continue
        if ch == '"':
            in_str = True
        elif ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
    return depth


def extract_set_bodies(inc_path):
    """Yield (msg_name, body_lines) for each <Msg>_Set_F1 function."""
    text = Path(inc_path).read_text(errors="replace")
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        m = FUNC_RE.match(lines[i])
        if not m:
            i += 1
            continue
        name = m.group(1)
        depth = brace_delta(strip_comments(lines[i]))
        body, j = [], i + 1
        while j < len(lines) and depth > 0:
            depth += brace_delta(strip_comments(lines[j]))
            if depth > 0:
                body.append(lines[j])
            j += 1
        yield name, body
        i = j


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-p", "--proto", required=True)
    ap.add_argument("-c", "--inc", required=True)
    ap.add_argument("-o", "--outdir", required=True)
    ap.add_argument("--package", default=None, help="override proto package")
    args = ap.parse_args()

    pool, fds = load_pool(args.proto)
    package = args.package
    if package is None:
        package = fds.file[0].package

    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)

    manifest, failures = [], []
    for name, body in extract_set_bodies(args.inc):
        fqn = f"{package}.{name}" if package else name
        try:
            desc = pool.FindMessageTypeByName(fqn)
        except KeyError:
            failures.append((name, "no such message type"))
            continue
        cls = message_factory.GetMessageClass(desc)
        try:
            msg = build_message(body, cls())
            wire = msg.SerializeToString()
        except Exception as e:                       # noqa: BLE001 - report and continue
            failures.append((name, f"{type(e).__name__}: {e}"))
            continue

        (outdir / f"{name}.bin").write_bytes(wire)
        manifest.append({"message": name, "fqn": fqn, "bytes": len(wire)})

    (outdir / "manifest.json").write_text(
        json.dumps({"package": package, "messages": manifest}, indent=2) + "\n")

    total = sum(m["bytes"] for m in manifest)
    sys.stderr.write(
        f"[gen_wire_corpus] {len(manifest)} messages, {total} wire bytes -> {outdir}\n")
    for name, why in failures:
        sys.stderr.write(f"[gen_wire_corpus] SKIP {name}: {why}\n")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
