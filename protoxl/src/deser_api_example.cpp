// Decode API example: make deser_api_example BENCHMARK=gnutella; ./deser_api_example <protoxl_de.xclbin> [wire-dir] decodes every *_M1_*.bin with Decoder and BatchDecoder and prints both rates.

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
#include "protoxl_deser_api.h"
#include "api_example_util.h"

// Bind each destination type to its schema name (the generator does not emit this yet).
PROTOXL_MESSAGE(RawData_M1, "M1")
PROTOXL_MESSAGE(RawData_M2, "M2")

using namespace protoxl_example;

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <protoxl_de.xclbin> [wire-dir]\n";
        return 1;
    }
    const std::string xclbin = argv[1];
    const std::string wire_dir = argc > 2 ? argv[2] : "../testbench/sw/gnutella/results";

    std::vector<std::string> wires = load_wires(wire_dir, "_M1_");
    if (wires.empty()) {
        std::cerr << "no *_M1_*.bin under " << wire_dir << "\n";
        return 1;
    }
    size_t total_bytes = 0, max_bytes = 0;
    for (const std::string& w : wires) {
        total_bytes += w.size();
        max_bytes = std::max(max_bytes, w.size());
    }
    std::cout << ">> " << wires.size() << " messages, " << total_bytes << " wire bytes\n";

    // --- schema ROM, packed once -------------------------------------------
    std::vector<uint64_t> romi_w, rome_w;
    std::string err;
    if (!protoxl::BuildSchemaRom(romi_w, rome_w, err)) {
        std::cerr << "schema ROM: " << err << "\n";
        return 1;
    }

    Device dev;
    if (!open_device(xclbin, &dev)) return 1;
    const double mib = (double)total_bytes / (1024.0 * 1024.0);

    // 1. protobuf's shape, one message at a time: dec.ParseFromString(wire, &m) like m.ParseFromString(wire).
    {
        protoxl::Decoder dec(dev.ctx, dev.q, dev.prog, /*pe_index=*/0, max_bytes, romi_w, rome_w);
        if (!dec.ok()) { std::cerr << "decoder: " << dec.last_error() << "\n"; return 1; }

        RawData_M1 m;
        size_t ok = 0;
        auto t0 = std::chrono::high_resolution_clock::now();
        for (const std::string& w : wires) {
            if (dec.ParseFromString(w, &m)) ++ok;
            else std::cerr << "  parse failed: " << dec.last_error() << "\n";
        }
        const double ms = ms_since(t0);
        std::cout << "\n  Decoder::ParseFromString        "
                  << ok << "/" << wires.size() << " ok  "
                  << std::fixed << std::setprecision(2) << ms << " ms  "
                  << std::setprecision(1) << mib / (ms / 1000.0) << " MiB/s\n";
    }

    // 2. The form that uses the fabric: messages dealt across PEs, each scatter overlapping the other PEs' kernels.
    {
        protoxl::BatchDecoder batch(dev.ctx, dev.q, dev.prog, max_bytes, romi_w, rome_w);
        if (!batch.ok()) { std::cerr << "batch: " << batch.last_error() << "\n"; return 1; }

        std::vector<RawData_M1> out(wires.size());
        std::vector<bool> failed;
        auto t0 = std::chrono::high_resolution_clock::now();
        const size_t ok = batch.ParseFromStrings(wires, out, &failed);
        const double ms = ms_since(t0);

        std::cout << "  BatchDecoder::ParseFromStrings  "
                  << ok << "/" << wires.size() << " ok  "
                  << std::fixed << std::setprecision(2) << ms << " ms  "
                  << std::setprecision(1) << mib / (ms / 1000.0) << " MiB/s"
                  << "   (" << NUM_DE_PES << " PEs)\n";
        for (size_t i = 0; i < failed.size(); ++i)
            if (failed[i]) std::cerr << "    message " << i << " failed\n";
        return ok == wires.size() ? 0 : 1;
    }
}
