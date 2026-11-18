#!/usr/bin/env python3
"""
Builds the edge-case wire corpus for the reference deserializer.

Unlike the benchmark corpus these messages are constructed directly, to hit
values the benchmarks never produce: zigzag extremes, the sign-extended int32
case, empty and slot-boundary strings, odd-length packed arrays, repeated
submessages, and unknown fields of every wire type.

    python3 gen_edge_corpus.py -o corpus/edge
"""
import argparse
import subprocess
import sys
import tempfile
from pathlib import Path

from google.protobuf import descriptor_pb2, descriptor_pool, message_factory

HERE = Path(__file__).resolve().parent

I32_MIN, I32_MAX = -2**31, 2**31 - 1
I64_MIN, I64_MAX = -2**63, 2**63 - 1
U32_MAX, U64_MAX = 2**32 - 1, 2**64 - 1


def load(proto_name):
    proto = HERE / proto_name
    with tempfile.NamedTemporaryFile(suffix=".desc", delete=False) as tmp:
        out = tmp.name
    r = subprocess.run(
        ["protoc", f"-I{HERE}", f"--descriptor_set_out={out}", "--include_imports", str(proto)],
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
    return message_factory.GetMessageClass(pool.FindMessageTypeByName("protoxl_edge.Edge"))


def base_cases(Edge):
    """(name, message) pairs. Each isolates a specific decode hazard."""
    cases = []

    # Negative int32 is a 10-byte sign-extended varint but a 4-byte value, so decode must truncate.
    m = Edge(); m.i32 = -1
    cases.append(("i32_neg1", m))
    m = Edge(); m.i32 = I32_MIN
    cases.append(("i32_min", m))
    m = Edge(); m.i32 = I32_MAX
    cases.append(("i32_max", m))

    m = Edge(); m.i64 = -1
    cases.append(("i64_neg1", m))
    m = Edge(); m.i64 = I64_MIN
    cases.append(("i64_min", m))
    m = Edge(); m.i64 = I64_MAX
    cases.append(("i64_max", m))

    # Zigzag: -1 is the shortest encoding and the extremes the widest.
    for v, tag in [(-1, "neg1"), (1, "pos1"), (I32_MIN, "min"), (I32_MAX, "max"), (0, "zero")]:
        m = Edge(); m.s32 = v
        cases.append((f"s32_{tag}", m))
    for v, tag in [(-1, "neg1"), (1, "pos1"), (I64_MIN, "min"), (I64_MAX, "max")]:
        m = Edge(); m.s64 = v
        cases.append((f"s64_{tag}", m))

    m = Edge(); m.u32 = U32_MAX
    cases.append(("u32_max", m))
    m = Edge(); m.u64 = U64_MAX
    cases.append(("u64_max", m))
    m = Edge(); m.b = True
    cases.append(("bool_true", m))

    # Fixed-width values, including negative patterns and float specials whose bits must survive verbatim.
    m = Edge(); m.f32 = U32_MAX; m.f64 = U64_MAX
    cases.append(("fixed_max", m))
    m = Edge(); m.sf32 = I32_MIN; m.sf64 = I64_MIN
    cases.append(("sfixed_min", m))
    m = Edge(); m.fl = -1.5; m.db = -2.25
    cases.append(("float_neg", m))
    m = Edge(); m.fl = float("inf"); m.db = float("nan")
    cases.append(("float_special", m))

    # Strings of 15/16/17 bytes, around the 16-byte slot boundary.
    for n in (0, 1, 15, 16, 17, 31, 32, 33):
        m = Edge(); m.str = "x" * n
        cases.append((f"str_{n}", m))

    # Bytes with NUL and high bytes -- content a string-typed path might mangle.
    m = Edge(); m.byt = bytes(range(256))
    cases.append(("bytes_all", m))
    m = Edge(); m.byt = b"\x00" * 20
    cases.append(("bytes_nul", m))

    # Repeated strings, including an empty element between non-empty ones.
    m = Edge(); m.rstr.extend(["", "a", "", "bb", ""])
    cases.append(("rstr_empty_mix", m))

    # Packed arrays of 1, 2 and 3 elements: odd tail, full pair, and both.
    for n in (1, 2, 3, 8, 9):
        m = Edge(); m.pi32.extend(range(-n, 0))
        cases.append((f"pi32_{n}", m))
    m = Edge(); m.ps64.extend([I64_MIN, -1, 0, 1, I64_MAX])
    cases.append(("ps64_extremes", m))
    m = Edge(); m.pf64.extend([0, U64_MAX, 1])
    cases.append(("pf64_odd", m))
    m = Edge(); m.pfl.extend([-1.5, 0.0, 2.5])
    cases.append(("pfl_odd", m))
    m = Edge(); m.pb.extend([True, False, True])
    cases.append(("pb_odd", m))

    # Singular and repeated nesting (no benchmark schema has repeated submessages).
    m = Edge(); m.one.a = -5; m.one.b = "inner"
    cases.append(("submsg_one", m))
    m = Edge()
    for i in range(4):
        it = m.many.add(); it.a = i - 2; it.b = "e" * i
    cases.append(("submsg_many", m))

    # An empty submessage still has to produce start/end with no body between.
    m = Edge(); m.one.SetInParent()
    cases.append(("submsg_empty", m))

    # Everything at once.
    m = Edge()
    m.i32, m.i64, m.s32, m.s64 = -7, -8, -9, -10
    m.u32, m.u64, m.b = 11, 12, True
    m.f32, m.f64, m.sf32, m.sf64 = 13, 14, -15, -16
    m.fl, m.db = 1.25, 2.5
    m.str, m.byt = "mixed", b"\x01\x02\x03"
    m.rstr.extend(["p", "q"])
    m.pi32.extend([-1, 2, -3])
    m.ps64.extend([4, -5])
    m.one.a = 17
    it = m.many.add(); it.a = 18; it.b = "deep"
    cases.append(("kitchen_sink", m))

    return cases


def ext_cases(EdgeExt):
    """Messages carrying fields the base schema does not know."""
    cases = []
    m = EdgeExt(); m.i32 = 1; m.x_varint = 999
    cases.append(("unknown_varint", m))
    m = EdgeExt(); m.i32 = 2; m.x_i64 = 0xDEADBEEFCAFEBABE
    cases.append(("unknown_i64", m))
    m = EdgeExt(); m.i32 = 3; m.x_len = "skip me please"
    cases.append(("unknown_len", m))
    m = EdgeExt(); m.i32 = 4; m.x_i32 = 0x12345678
    cases.append(("unknown_i32", m))
    m = EdgeExt()
    m.i32 = 5
    m.x_varint, m.x_i64, m.x_len, m.x_i32 = 1, 2, "all four", 3
    m.str = "after the unknowns"
    cases.append(("unknown_all", m))
    return cases


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-o", "--outdir", required=True)
    args = ap.parse_args()

    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)

    Edge = load("edge.proto")
    EdgeExt = load("edge_ext.proto")

    names = []
    for name, msg in base_cases(Edge):
        (outdir / f"{name}.bin").write_bytes(msg.SerializeToString())
        names.append((name, False))
    for name, msg in ext_cases(EdgeExt):
        (outdir / f"{name}.bin").write_bytes(msg.SerializeToString())
        names.append((name, True))

    (outdir / "cases.txt").write_text(
        "".join(f"{n} {'ext' if e else 'base'}\n" for n, e in names))
    sys.stderr.write(f"[gen_edge_corpus] {len(names)} cases -> {outdir}\n")


if __name__ == "__main__":
    main()
