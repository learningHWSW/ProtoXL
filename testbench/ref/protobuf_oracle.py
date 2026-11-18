#!/usr/bin/env python3
"""
Independent field dump, produced by protobuf's own parser.

The reference deserializer emits the same canonical lines from its PDIR walk.
Diffing the two is the check that matters: the bytes were produced by protobuf
and are re-parsed by protobuf, so nothing in the C++ model participates in
deciding what the right answer is.

Values print as raw hex of the application-width word -- the same normalization
PdirVisitor applies -- so float formatting can never explain a difference.

    python3 protobuf_oracle.py -p benchmark.proto -m M1 -i M1.bin -o M1.oracle
"""
import argparse
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from google.protobuf import descriptor_pb2, descriptor_pool, message_factory

T = descriptor_pb2.FieldDescriptorProto

# Mirrors TYPE_INFO in gen_ref_schema.py: (header ftype, application width in bits).
FTYPE_WIDTH = {
    T.TYPE_INT32:    (0, 32), T.TYPE_SINT32:   (0, 32),
    T.TYPE_UINT32:   (0, 32), T.TYPE_ENUM:     (0, 32),
    T.TYPE_INT64:    (0, 64), T.TYPE_SINT64:   (0, 64),
    T.TYPE_UINT64:   (0, 64), T.TYPE_BOOL:     (0, 8),
    T.TYPE_FIXED64:  (1, 64), T.TYPE_SFIXED64: (1, 64), T.TYPE_DOUBLE: (1, 64),
    T.TYPE_FIXED32:  (5, 32), T.TYPE_SFIXED32: (5, 32), T.TYPE_FLOAT:  (5, 32),
}

FNV_OFFSET = 1469598103934665603
FNV_PRIME = 1099511628211
MASK64 = (1 << 64) - 1


def fnv1a64(data):
    h = FNV_OFFSET
    for b in data:
        h = ((h ^ b) * FNV_PRIME) & MASK64
    return h


def app_value(fd, v):
    """The 64-bit word the host would memcpy into a PIR payload lane."""
    ftype, width = FTYPE_WIDTH[fd.type]
    if fd.type == T.TYPE_DOUBLE:
        return struct.unpack("<Q", struct.pack("<d", v))[0]
    if fd.type == T.TYPE_FLOAT:
        return struct.unpack("<I", struct.pack("<f", v))[0]
    if fd.type == T.TYPE_BOOL:
        return 1 if v else 0
    return int(v) & ((1 << width) - 1)


def tag_of(fd):
    ftype, _ = FTYPE_WIDTH[fd.type]
    return "f64" if ftype == 1 else ("f32" if ftype == 5 else "v")


def is_packed(fd):
    if not fd.is_repeated:
        return False
    if fd.type in (T.TYPE_MESSAGE, T.TYPE_GROUP, T.TYPE_STRING, T.TYPE_BYTES):
        return False
    return fd.is_packed


def walk(msg, prefix, lines):
    for fd, value in msg.ListFields():
        path = prefix + fd.name

        if fd.type in (T.TYPE_MESSAGE, T.TYPE_GROUP):
            subs = value if fd.is_repeated else [value]
            for i, sub in enumerate(subs):
                walk(sub, f"{path}[{i}].", lines)
            continue

        if fd.type in (T.TYPE_STRING, T.TYPE_BYTES):
            items = value if fd.is_repeated else [value]
            for i, s in enumerate(items):
                raw = s.encode("utf-8", "surrogateescape") if isinstance(s, str) else s
                lines.append(f"{path}[{i}] s {len(raw)} {fnv1a64(raw):016x}")
            continue

        if is_packed(fd):
            vals = [app_value(fd, v) for v in value]
            blob = b"".join(struct.pack("<Q", v) for v in vals)
            lines.append(f"{path}[0] p {len(vals)} {fnv1a64(blob):016x}")
            continue

        if fd.is_repeated:
            # Unpacked repeated numerics are one record each, matching the reference's one scalar line per record.
            for v in value:
                lines.append(f"{path} {tag_of(fd)} {app_value(fd, v):016x}")
            continue

        lines.append(f"{path} {tag_of(fd)} {app_value(fd, value):016x}")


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
        sys.exit("protoc failed")
    fds = descriptor_pb2.FileDescriptorSet()
    fds.ParseFromString(Path(out).read_bytes())
    Path(out).unlink()
    pool = descriptor_pool.DescriptorPool()
    for f in fds.file:
        pool.Add(f)
    return pool, fds


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-p", "--proto", required=True)
    ap.add_argument("-m", "--message", required=True)
    ap.add_argument("-i", "--input", required=True)
    ap.add_argument("-o", "--output")
    args = ap.parse_args()

    pool, fds = load_pool(args.proto)
    pkg = fds.file[0].package
    fqn = f"{pkg}.{args.message}" if pkg else args.message
    cls = message_factory.GetMessageClass(pool.FindMessageTypeByName(fqn))

    msg = cls()
    data = Path(args.input).read_bytes()
    parsed = msg.MergeFromString(data)
    if parsed != len(data):
        sys.exit(f"protobuf consumed {parsed} of {len(data)} bytes")

    lines = []
    walk(msg, "", lines)
    lines.sort()

    text = "".join(l + "\n" for l in lines)
    if args.output:
        Path(args.output).write_text(text)
    else:
        sys.stdout.write(text)


if __name__ == "__main__":
    main()
