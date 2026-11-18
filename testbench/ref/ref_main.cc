// Reference deserializer driver: deserialize_ref --schema S.schema --root M1 --in M1.bin [--pdir out.pdir] [--dump out.txt] [--stats].

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "deserialize_ref.h"

using namespace protoxl::ref;

namespace {

bool read_file(const std::string& path, std::vector<uint8_t>& out) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) return false;
    std::streamsize n = f.tellg();
    f.seekg(0);
    out.resize((size_t)n);
    if (n) f.read((char*)out.data(), n);
    return (bool)f;
}

void usage() {
    std::cerr <<
        "usage: deserialize_ref --schema <file> --root <MsgName> --in <wire.bin>\n"
        "                       [--pdir <out>] [--dump <out>] [--stats]\n"
        "                       [--pdir-mode pir|fast]   (default fast)\n";
}

}  // namespace

int main(int argc, char** argv) {
    std::string schema_path, root_name, in_path, pdir_path, dump_path;
    bool want_stats = false;
    std::string pdir_mode = "fast";

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto next = [&](const char* what) -> std::string {
            if (i + 1 >= argc) { std::cerr << "missing value for " << what << "\n"; std::exit(2); }
            return argv[++i];
        };
        if (a == "--schema")     schema_path = next("--schema");
        else if (a == "--root")  root_name   = next("--root");
        else if (a == "--in")    in_path     = next("--in");
        else if (a == "--pdir")  pdir_path   = next("--pdir");
        else if (a == "--dump")  dump_path   = next("--dump");
        else if (a == "--stats") want_stats  = true;
        else if (a == "--pdir-mode") pdir_mode = next("--pdir-mode");
        else if (a == "-h" || a == "--help") { usage(); return 0; }
        else { std::cerr << "unknown argument " << a << "\n"; usage(); return 2; }
    }

    if (schema_path.empty() || root_name.empty() || in_path.empty()) {
        usage();
        return 2;
    }

    Schema schema;
    std::string err;
    if (!load_schema(schema_path, schema, err)) {
        std::cerr << "[ref] " << err << "\n";
        return 1;
    }

    int32_t root = schema.root_id(root_name);
    if (root < 0) {
        std::cerr << "[ref] no message named '" << root_name << "' in " << schema_path << "\n";
        return 1;
    }

    std::vector<uint8_t> wire;
    if (!read_file(in_path, wire)) {
        std::cerr << "[ref] cannot read " << in_path << "\n";
        return 1;
    }

    // "pir" mode is byte-identical to the host's PIR (bring-up memcmp); "fast" is production (zero-copy strings, width-aware packing, dst_offset).
    PdirOptions opt;
    if (pdir_mode == "pir") {
        opt = PdirOptions::pir_identical();
    } else if (pdir_mode != "fast") {
        std::cerr << "[ref] --pdir-mode must be 'pir' or 'fast'\n";
        return 2;
    }

    PdirVisitor pdir(opt);
    DumpVisitor dump;

    // Both sinks come off one walk, so the PDIR bytes and field dump describe the same decode.
    struct Tee : Visitor {
        Visitor& a; Visitor& b;
        Tee(Visitor& x, Visitor& y) : a(x), b(y) {}
        void on_scalar(const SchemaField& f, uint64_t v, uint32_t o) override { a.on_scalar(f, v, o); b.on_scalar(f, v, o); }
        void on_string(const SchemaField& f, const uint8_t* d, size_t n, uint32_t w, uint32_t o) override { a.on_string(f, d, n, w, o); b.on_string(f, d, n, w, o); }
        void on_submsg_start(const SchemaField& f, uint32_t o) override { a.on_submsg_start(f, o); b.on_submsg_start(f, o); }
        void on_submsg_end(const SchemaField& f, uint32_t o) override { a.on_submsg_end(f, o); b.on_submsg_end(f, o); }
        void on_packed(const SchemaField& f, const std::vector<uint64_t>& v, uint32_t o) override { a.on_packed(f, v, o); b.on_packed(f, v, o); }
    } tee(pdir, dump);

    DecodeStats stats;
    if (!walk_message(schema, wire.data(), wire.size(), (uint32_t)root, tee, stats, err)) {
        std::cerr << "[ref] decode failed on " << in_path << ": " << err << "\n";
        return 1;
    }

    if (!pdir_path.empty()) {
        std::ofstream out(pdir_path, std::ios::binary);
        if (!out) { std::cerr << "[ref] cannot write " << pdir_path << "\n"; return 1; }
        out.write((const char*)pdir.bytes().data(), (std::streamsize)pdir.bytes().size());
    }

    if (!dump_path.empty()) {
        std::ofstream out(dump_path);
        if (!out) { std::cerr << "[ref] cannot write " << dump_path << "\n"; return 1; }
        for (const auto& l : dump.sorted_lines()) out << l << "\n";
    }

    if (want_stats) {
        // One machine-readable stats line per message, for aggregation across the corpus.
        std::printf("mode=%s root=%s wire=%zu pdir=%zu slots=%zu expansion=%.3f "
                    "fields=%zu scalars=%zu strings=%zu string_bytes=%zu "
                    "submsgs=%zu packed=%zu packed_elems=%zu unknown=%zu "
                    "max_depth=%zu lanes=%zu "
                    "s_scalar=%zu s_submsg=%zu s_strhdr=%zu s_strpay=%zu "
                    "s_pkhdr=%zu s_pkpay=%zu fit32=%zu str_le8=%zu "
                    "pkw1=%zu pkw4=%zu pkw8=%zu "
                    "vhist=%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu,%zu\n",
                    pdir_mode.c_str(), root_name.c_str(), stats.wire_bytes, pdir.bytes().size(), pdir.slots(),
                    stats.wire_bytes ? (double)pdir.bytes().size() / (double)stats.wire_bytes : 0.0,
                    stats.fields, stats.scalars, stats.strings, stats.string_bytes,
                    stats.submsgs, stats.packed_arrays, stats.packed_elements,
                    stats.unknown_fields, stats.max_depth, stats.lane_loads,
                    stats.slots_scalar, stats.slots_submsg, stats.slots_string_hdr,
                    stats.slots_string_payload, stats.slots_packed_hdr,
                    stats.slots_packed_payload, stats.scalars_fit32, stats.strings_le8,
                    stats.pk_elems_w1, stats.pk_elems_w4, stats.pk_elems_w8,
                    stats.varint_len_hist[0], stats.varint_len_hist[1], stats.varint_len_hist[2],
                    stats.varint_len_hist[3], stats.varint_len_hist[4], stats.varint_len_hist[5],
                    stats.varint_len_hist[6], stats.varint_len_hist[7], stats.varint_len_hist[8],
                    stats.varint_len_hist[9]);
    }

    return 0;
}
