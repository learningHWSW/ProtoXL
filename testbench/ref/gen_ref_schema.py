#!/usr/bin/env python3
"""
Compiles a .proto into the flat schema table the reference deserializer needs.

Deserialization cannot recover field types from the wire -- a LEN field may be a
submessage, a string, or a packed array, and only the schema says which.  This
emits that mapping as a line-oriented table so both the C++ reference model and
(later) the HLS schema ROM read one description.

The ftype / varint_type encoding here MUST match gen_wrapper.py's header_raw
computation, or the reference will decode fields the kernel encoded differently.

    python3 gen_ref_schema.py -i benchmark.proto -o benchmark.schema
"""
import argparse
import subprocess
import sys
import tempfile
from pathlib import Path

from google.protobuf import descriptor_pb2

# Field kinds: what the decoder must do with a field, the distinction the wire format loses.
K_SCALAR = 0
K_STRING = 1
K_SUBMSG = 2
K_PACKED = 3
K_REP_STRING = 4
K_REP_SUBMSG = 5

T = descriptor_pb2.FieldDescriptorProto

# proto type -> (header ftype, varint_type), mirroring gen_wrapper.py.
TYPE_INFO = {
    T.TYPE_INT32:    (0, 2),
    T.TYPE_INT64:    (0, 3),
    T.TYPE_UINT32:   (0, 0),
    T.TYPE_UINT64:   (0, 1),
    T.TYPE_SINT32:   (0, 4),
    T.TYPE_SINT64:   (0, 5),
    T.TYPE_BOOL:     (0, 6),
    T.TYPE_ENUM:     (0, 0),   # gen_wrapper.py falls through to ("int32_t", 0)
    T.TYPE_FIXED64:  (1, 0),
    T.TYPE_SFIXED64: (1, 0),
    T.TYPE_DOUBLE:   (1, 0),
    T.TYPE_FIXED32:  (5, 0),
    T.TYPE_SFIXED32: (5, 0),
    T.TYPE_FLOAT:    (5, 0),
    T.TYPE_STRING:   (2, 0),
    T.TYPE_BYTES:    (2, 0),
    T.TYPE_MESSAGE:  (2, 0),
    T.TYPE_GROUP:    (2, 0),
}

# Types proto3 packs by default when repeated.
PACKABLE = {
    T.TYPE_INT32, T.TYPE_INT64, T.TYPE_UINT32, T.TYPE_UINT64,
    T.TYPE_SINT32, T.TYPE_SINT64, T.TYPE_BOOL, T.TYPE_ENUM,
    T.TYPE_FIXED64, T.TYPE_SFIXED64, T.TYPE_DOUBLE,
    T.TYPE_FIXED32, T.TYPE_SFIXED32, T.TYPE_FLOAT,
}


def build_descriptor_set(proto_path):
    proto_path = Path(proto_path).resolve()
    with tempfile.NamedTemporaryFile(suffix=".desc", delete=False) as tmp:
        out = tmp.name
    cmd = ["protoc", f"-I{proto_path.parent}",
           f"--descriptor_set_out={out}", "--include_imports", str(proto_path)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        sys.stderr.write(r.stderr)
        sys.exit(f"protoc failed for {proto_path}")
    fds = descriptor_pb2.FileDescriptorSet()
    fds.ParseFromString(Path(out).read_bytes())
    Path(out).unlink()
    return fds


def collect_messages(fds):
    """Flatten nested message types into an ordered id-assigned list."""
    order = []          # list of (fqn, DescriptorProto)
    by_fqn = {}

    def walk(prefix, desc):
        fqn = f"{prefix}.{desc.name}" if prefix else desc.name
        by_fqn[fqn] = desc
        order.append((fqn, desc))
        for nested in desc.nested_type:
            walk(fqn, nested)

    for f in fds.file:
        pkg = f.package
        for m in f.message_type:
            walk(pkg, m)
    return order, by_fqn


def resolve(type_name, by_fqn):
    """protoc emits fully-qualified names with a leading dot."""
    return type_name.lstrip(".")


def classify(fd, by_fqn):
    ftype, vtype = TYPE_INFO[fd.type]
    repeated = (fd.label == T.LABEL_REPEATED)
    is_msg = fd.type in (T.TYPE_MESSAGE, T.TYPE_GROUP)
    is_str = fd.type in (T.TYPE_STRING, T.TYPE_BYTES)

    if repeated:
        if is_msg:
            kind = K_REP_SUBMSG
        elif is_str:
            kind = K_REP_STRING
        elif fd.type in PACKABLE:
            # proto3 packs by default; an explicit [packed=false] opts out.
            packed = True
            if fd.options.HasField("packed"):
                packed = fd.options.packed
            kind = K_PACKED if packed else K_SCALAR
        else:
            kind = K_SCALAR
    else:
        kind = K_SUBMSG if is_msg else (K_STRING if is_str else K_SCALAR)
    return ftype, vtype, kind


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-i", "--input", required=True, help="path to .proto")
    ap.add_argument("-o", "--output", help="output schema table (default stdout)")
    args = ap.parse_args()

    fds = build_descriptor_set(args.input)
    order, by_fqn = collect_messages(fds)
    ids = {fqn: i for i, (fqn, _) in enumerate(order)}

    lines = ["# protoxl reference schema v1",
             "# M <id> <name> <nfields>",
             "# F <num> <ftype> <vtype> <kind> <child_id> <name>",
             f"N {len(order)}"]

    for fqn, desc in order:
        lines.append(f"M {ids[fqn]} {fqn} {len(desc.field)}")
        for fd in desc.field:
            ftype, vtype, kind = classify(fd, by_fqn)
            child = -1
            if fd.type in (T.TYPE_MESSAGE, T.TYPE_GROUP):
                target = resolve(fd.type_name, by_fqn)
                if target not in ids:
                    sys.exit(f"unresolved message type {target} for {fqn}.{fd.name}")
                child = ids[target]
            lines.append(f"F {fd.number} {ftype} {vtype} {kind} {child} {fd.name}")

    # Top-level messages are the only ones a benchmark serializes as a root.
    for f in fds.file:
        pkg = f.package
        for m in f.message_type:
            fqn = f"{pkg}.{m.name}" if pkg else m.name
            lines.append(f"R {ids[fqn]} {fqn}")

    text = "\n".join(lines) + "\n"
    if args.output:
        Path(args.output).write_text(text)
        sys.stderr.write(f"[gen_ref_schema] {len(order)} messages -> {args.output}\n")
    else:
        sys.stdout.write(text)


if __name__ == "__main__":
    main()
