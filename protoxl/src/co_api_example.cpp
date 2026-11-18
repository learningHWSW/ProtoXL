// Both-direction API example: make co_api_example BENCHMARK=gnutella; ./co_api_example <protoxl_coresident.xclbin> round-trips object -> Encoder -> Decoder -> object and compares field by field.

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "xcl2.hpp"

#define RESOLVE_ENUM_AVAILABLE 1
#include "benchmark_data.h"
#include "fpga_wrappers.h"
#include "runtime_parser.h"
#include "schema_rom.h"

#include "workload.h"
#include "deserialize.h"
#include "runtime_scatter.h"
#include "protoxl_api.h"
#include "api_example_util.h"

PROTOXL_MESSAGE(RawData_M1, "M1")

// Decode CUs in the co-resident bitstream (link_config_coresident.ini); set by the build with -DCO_DE_PES.
#ifndef CO_DE_PES
#define CO_DE_PES 4
#endif

using namespace protoxl_example;

namespace {

// Field-by-field comparison over the unfolded table, the same check scatter_verify runs for host_de.cpp.
template <class T>
int count_mismatches(const T& a, const T& b, std::string* first_bad) {
    std::vector<FieldEntry> tbl;
    build_table_generic<T>(tbl);
    int bad = 0;
    for (const auto& e : tbl) {
        if (e.type == FT_SUBMSG_START || e.type == FT_SUBMSG_END ||
            e.type == FT_REPEATED_SUBMSG) continue;
        if (!protoxl::field_equal(e, (const uint8_t*)&a, (const uint8_t*)&b)) {
            if (!bad && first_bad) *first_bad = e.name;
            ++bad;
        }
    }
    return bad;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <protoxl_coresident.xclbin>\n";
        return 1;
    }
    const std::string xclbin = argv[1];

    RawData_M1 src;
    const auto& table = protoxl::EncodeTypeInfo<RawData_M1>::get().table();
    if (!load_from_inc("gnutella", "M1_Set_F1", table, &src)) return 1;
    const size_t max_pir = protoxl::PirBytes(table, &src);

    std::vector<uint64_t> romi_w, rome_w;
    std::string err;
    if (!protoxl::BuildSchemaRom(romi_w, rome_w, err)) {
        std::cerr << "schema ROM: " << err << "\n";
        return 1;
    }

    Device dev;
    if (!open_device(xclbin, &dev)) return 1;
    bool all_ok = true;

    // 1. One message: serialize, then parse the result back.
    std::string wire;
    {
        protoxl::Encoder enc(dev.ctx, dev.q, dev.prog, 0, max_pir);
        if (!enc.ok() || !enc.SerializeToString(src, &wire)) {
            std::cerr << "encode: " << enc.last_error() << "\n";
            return 1;
        }
        protoxl::Decoder dec(dev.ctx, dev.q, dev.prog, 0, wire.size(), romi_w, rome_w);
        RawData_M1 back;
        if (!dec.ok() || !dec.ParseFromString(wire, &back)) {
            std::cerr << "decode: " << dec.last_error() << "\n";
            return 1;
        }
        std::string first_bad;
        const int bad = count_mismatches(src, back, &first_bad);
        std::cout << "\nround trip M1: PIR " << enc.last_pir_bytes() << " B -> wire "
                  << wire.size() << " B -> " << dec.last_slots() << " PDIR slots  "
                  << (bad ? "MISMATCH (" + std::to_string(bad) + " fields, first " + first_bad + ")"
                          : std::string("object matches")) << "\n";
        all_ok &= (bad == 0);
    }

    // 2. A batch: every serialize PE encodes, every decode PE parses.
    {
        const size_t copies = 2 * NUM_PES;
        std::vector<RawData_M1> srcs(copies, src), backs(copies);
        std::vector<std::string> wires;
        std::vector<bool> enc_failed, dec_failed;

        protoxl::BatchEncoder benc(dev.ctx, dev.q, dev.prog, max_pir);
        protoxl::BatchDecoder bdec(dev.ctx, dev.q, dev.prog, wire.size(), romi_w, rome_w, CO_DE_PES);
        if (!benc.ok() || !bdec.ok()) {
            std::cerr << "batch setup: " << benc.last_error() << bdec.last_error() << "\n";
            return 1;
        }

        auto t0 = std::chrono::high_resolution_clock::now();
        const size_t enc_ok = benc.SerializeToStrings(srcs, &wires, &enc_failed);
        const double enc_ms = ms_since(t0);
        t0 = std::chrono::high_resolution_clock::now();
        const size_t dec_ok = bdec.ParseFromStrings(wires, backs, &dec_failed);
        const double dec_ms = ms_since(t0);

        size_t matched = 0;
        for (size_t i = 0; i < copies; ++i)
            if (!enc_failed[i] && !dec_failed[i] && count_mismatches(srcs[i], backs[i], nullptr) == 0)
                ++matched;

        std::cout << "batch x" << copies << ": encoded " << enc_ok << " in " << std::fixed
                  << std::setprecision(2) << enc_ms << " ms (" << NUM_PES << " PEs), decoded "
                  << dec_ok << " in " << dec_ms << " ms (" << CO_DE_PES << " PEs), "
                  << matched << " objects match\n";
        all_ok &= (matched == copies);
    }

    std::cout << (all_ok ? "\n[PASS]\n" : "\n[FAIL]\n");
    return all_ok ? 0 : 1;
}
