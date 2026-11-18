#pragma once
// Helpers shared by ser_api_example, deser_api_example and co_api_example; not part of the API.

#include <algorithm>
#include <chrono>
#include <dirent.h>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "xcl2.hpp"
#include "workload.h"
#include "runtime_inc_parser.h"

namespace protoxl_example {

inline double ms_since(std::chrono::high_resolution_clock::time_point t0) {
    return std::chrono::duration<double, std::milli>(
               std::chrono::high_resolution_clock::now() - t0).count();
}

inline bool read_file(const std::string& p, std::string& out) {
    std::ifstream f(p, std::ios::binary | std::ios::ate);
    if (!f) return false;
    std::streamsize n = f.tellg();
    f.seekg(0);
    out.assign((size_t)n, '\0');
    if (n) f.read(&out[0], n);
    return true;
}

// Every *.bin under dir whose name contains `tag` (e.g. "_M1_"), sorted.
inline std::vector<std::string> load_wires(const std::string& dir, const std::string& tag) {
    std::vector<std::string> names, wires;
    if (DIR* d = opendir(dir.c_str())) {
        while (struct dirent* e = readdir(d)) {
            std::string n = e->d_name;
            if (n.size() > 4 && n.compare(n.size() - 4, 4, ".bin") == 0 &&
                n.find(tag) != std::string::npos)
                names.push_back(n);
        }
        closedir(d);
    }
    std::sort(names.begin(), names.end());
    for (const std::string& n : names) {
        std::string w;
        if (read_file(dir + "/" + n, w)) wires.push_back(std::move(w));
    }
    return wires;
}

// Fills *obj from testbench/hw/<suite>/benchmark.inc like create_workload(): reserve vectors, then set the fields named by set_func.
template <class RawT>
inline bool load_from_inc(const std::string& suite, const std::string& set_func,
                          const std::vector<FieldEntry>& table, RawT* obj) {
    const std::string inc = "../testbench/hw/" + suite + "/benchmark.inc";
    if (!std::ifstream(inc)) {
        std::cerr << "cannot open " << inc << " (run from protoxl/)\n";
        return false;
    }
    std::string reserve = set_func;
    const size_t at = reserve.find("_Set_");
    if (at != std::string::npos) reserve.replace(at, 5, "_Reserve_");
    RuntimeIncParser::parse_and_reserve(inc, reserve, obj, table);
    RuntimeIncParser::parse_and_set(inc, set_func, obj, table);
    return true;
}

// Opens the first U55C and loads an xclbin onto it.
struct Device {
    cl::Context ctx;
    cl::CommandQueue q;
    cl::Program prog;
    bool ok = false;
};

inline bool open_device(const std::string& xclbin, Device* d) {
    cl_int err = CL_SUCCESS;
    auto devices = xcl::get_xil_devices();
    for (auto& dev : devices) {
        if (dev.getInfo<CL_DEVICE_NAME>().find("u55c") == std::string::npos) continue;
        d->ctx = cl::Context(dev, nullptr, nullptr, nullptr, &err);
        d->q = cl::CommandQueue(d->ctx, dev,
                                CL_QUEUE_PROFILING_ENABLE | CL_QUEUE_OUT_OF_ORDER_EXEC_MODE_ENABLE,
                                &err);
        auto bin = xcl::read_binary_file(xclbin);
        cl::Program::Binaries bins{{bin.data(), bin.size()}};
        d->prog = cl::Program(d->ctx, {dev}, bins, nullptr, &err);
        d->ok = (err == CL_SUCCESS);
        return d->ok;
    }
    std::cerr << "no u55c device\n";
    return false;
}

}  // namespace protoxl_example
