// Encode API example: make ser_api_example BENCHMARK=gnutella; ./ser_api_example <protoxl.xclbin> [golden-dir] encodes gnutella M1/M2 with Encoder and BatchEncoder and checks against protobuf goldens.

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "xcl2.hpp"

#define RESOLVE_ENUM_AVAILABLE 1
#include "benchmark_data.h"
#include "fpga_wrappers.h"
#include "runtime_parser.h"

#include "workload.h"
#include "protoxl_ser_api.h"
#include "api_example_util.h"

using namespace protoxl_example;

namespace {

// Encodes one object with `enc` and checks it against its golden file.
template <class T>
bool encode_and_check(protoxl::Encoder& enc, const T& obj, const std::string& golden_path,
                      const char* name) {
    std::string wire;
    if (!enc.SerializeToString(obj, &wire)) {
        std::cerr << "  " << name << ": serialize failed: " << enc.last_error() << "\n";
        return false;
    }
    std::string golden;
    std::cout << "  " << std::left << std::setw(4) << name << " PIR " << std::setw(8)
              << enc.last_pir_bytes() << " B -> wire " << std::setw(8) << wire.size() << " B  ";
    if (!read_file(golden_path, golden)) {
        std::cout << "(no golden at " << golden_path << ")\n";
        return true;
    }
    const bool same = (wire == golden);
    std::cout << (same ? "matches protobuf" : "DIFFERS from protobuf") << "\n";
    return same;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <protoxl.xclbin> [golden-dir]\n";
        return 1;
    }
    const std::string xclbin = argv[1];
    const std::string golden_dir = argc > 2 ? argv[2] : "../testbench/sw/gnutella/results";

    // --- source objects, as the application would hold them -----------------
    RawData_M1 m1;
    RawData_M2 m2;
    if (!load_from_inc("gnutella", "M1_Set_F1", protoxl::EncodeTypeInfo<RawData_M1>::get().table(), &m1) ||
        !load_from_inc("gnutella", "M2_Set_F1", protoxl::EncodeTypeInfo<RawData_M2>::get().table(), &m2))
        return 1;

    const auto& t1 = protoxl::EncodeTypeInfo<RawData_M1>::get().table();
    const auto& t2 = protoxl::EncodeTypeInfo<RawData_M2>::get().table();
    const size_t max_pir = std::max(protoxl::PirBytes(t1, &m1), protoxl::PirBytes(t2, &m2));

    Device dev;
    if (!open_device(xclbin, &dev)) return 1;
    bool all_ok = true;

    // 1. protobuf's shape, one message at a time: enc.SerializeToString(m, &wire) like m.SerializeToString(&wire).
    {
        protoxl::Encoder enc(dev.ctx, dev.q, dev.prog, /*pe_index=*/0, max_pir);
        if (!enc.ok()) { std::cerr << "encoder: " << enc.last_error() << "\n"; return 1; }

        std::cout << "\nEncoder::SerializeToString\n";
        all_ok &= encode_and_check(enc, m1, golden_dir + "/gnutella_M1_0.bin", "M1");
        all_ok &= encode_and_check(enc, m2, golden_dir + "/gnutella_M2_0.bin", "M2");
    }

    // 2. The form that uses the fabric: a batch dealt across every PE.
    {
        protoxl::BatchEncoder batch(dev.ctx, dev.q, dev.prog, max_pir);
        if (!batch.ok()) { std::cerr << "batch: " << batch.last_error() << "\n"; return 1; }

        const size_t copies = 4 * NUM_PES;
        std::vector<RawData_M1> srcs(copies, m1);
        std::vector<std::string> wires;
        std::vector<bool> failed;

        auto t0 = std::chrono::high_resolution_clock::now();
        const size_t ok = batch.SerializeToStrings(srcs, &wires, &failed);
        const double ms = ms_since(t0);

        size_t bytes = 0, consistent = 0;
        for (size_t i = 0; i < wires.size(); ++i) {
            bytes += wires[i].size();
            if (!failed[i] && wires[i] == wires[0]) ++consistent;
        }
        std::cout << "\nBatchEncoder::SerializeToStrings  " << ok << "/" << copies << " ok, "
                  << consistent << " identical  " << std::fixed << std::setprecision(2) << ms
                  << " ms  " << std::setprecision(1)
                  << (bytes / (1024.0 * 1024.0)) / (ms / 1000.0) << " MiB/s   ("
                  << NUM_PES << " PEs)\n";
        if (ok != copies) std::cerr << "  last error: " << batch.last_error() << "\n";
        all_ok &= (ok == copies && consistent == copies);
    }

    std::cout << (all_ok ? "\n[PASS]\n" : "\n[FAIL]\n");
    return all_ok ? 0 : 1;
}
