// Cross-checks the generated schema ROM against the host's own field table.
//
// dst_offset in the ROM and FieldEntry::offset in build_table_generic() must
// agree exactly: the kernel ships the former, the host scatter trusts it, and a
// mismatch writes decoded values to the wrong struct member -- silent memory
// corruption rather than a crash. Both are OFFSET_OF() against the same structs,
// so this should hold by construction; the test is here to keep it that way.
//
// Built per-benchmark by the Makefile's `validate-rom` target.

#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include "benchmark_data.h"
#include "fpga_wrappers.h"
#include "runtime_parser.h"
#include "schema_rom.h"

using namespace protoxl_schema;

namespace {

std::string leaf_lower(const char* fqn) {
    const char* dot = nullptr;
    for (const char* p = fqn; *p; ++p) if (*p == '.') dot = p;
    std::string s(dot ? dot + 1 : fqn);
    for (auto& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

// Accumulate ROM offsets down the message tree the way build_table_* does.
void walk_rom(int msg_id, size_t base, const std::string& prefix,
              std::map<std::string, size_t>& out, int depth = 0) {
    if (depth > 32) return;                     // cycles are impossible, but be safe
    for (int i = 0; i < ROM_FIELD_COUNT; ++i) {
        const RomField& f = ROM_FIELDS_TABLE[i];
        if (f.msg_id != msg_id) continue;
        std::string name = leaf_lower(f.name);
        if (f.kind == DE_KIND_SUBMSG && f.child >= 0) {
            walk_rom(f.child, base + f.dst_offset, prefix + name + ".", out, depth + 1);
        } else {
            out[prefix + name] = base + f.dst_offset;
        }
    }
}

int check_root(const char* root_name, const std::vector<FieldEntry>& table) {
    int root = schema_root_id(root_name);
    if (root < 0) {
        std::printf("  %-8s SKIP (not in ROM)\n", root_name);
        return 0;
    }

    std::map<std::string, size_t> rom;
    walk_rom(root, 0, "", rom);

    int checked = 0, bad = 0;
    for (const auto& e : table) {
        // Submessage start/end entries carry no offset.
        if (e.type == FT_SUBMSG_START || e.type == FT_SUBMSG_END) continue;
        auto it = rom.find(e.name);
        if (it == rom.end()) {
            std::printf("  %-8s MISSING in ROM: %s\n", root_name, e.name.c_str());
            ++bad;
            continue;
        }
        ++checked;
        if (it->second != e.offset) {
            std::printf("  %-8s MISMATCH %s: table=%zu rom=%zu\n",
                        root_name, e.name.c_str(), e.offset, it->second);
            ++bad;
        }
    }
    std::printf("  %-8s %3d fields checked, %d mismatched\n", root_name, checked, bad);
    return bad;
}

}  // namespace

#define CHECK(Msg)                                                    \
    do {                                                              \
        std::vector<FieldEntry> t;                                    \
        build_table_generic<RawData_##Msg>(t);                        \
        bad += check_root(#Msg, t);                                   \
        ++roots;                                                      \
    } while (0)

int main() {
    int bad = 0, roots = 0;

    // Also verify the ROM packs cleanly -- field numbers in range, offsets that
    // fit their bit field.
    static uint16_t index[DE_ROM_INDEX_SIZE];
    static uint64_t entries[DE_MAX_ROM_ENTRIES];
    int n = 0;
    std::string err;
    if (!build_schema_rom(index, entries, n, err)) {
        std::printf("  build_schema_rom failed: %s\n", err.c_str());
        return 1;
    }
    std::printf("  ROM packed: %d messages, %d entries\n", ROM_MSG_COUNT, n);

    ROOT_CHECKS;

    std::printf("  %d root message(s), %d problem(s)\n", roots, bad);
    return bad == 0 ? 0 : 1;
}
