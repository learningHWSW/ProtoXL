// Deserialize host: wire bytes -> protoxl_de -> PDIR -> runtime scatter.

// Mirror of host.cpp: the kernel reads wire from HBM and writes PDIR to host RAM; the reused destination object is reset between messages (about 2x faster than reallocating).

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <vector>
#include <immintrin.h>
#ifdef _OPENMP
#include <omp.h>
#endif

#include "xcl2.hpp"

#define RESOLVE_ENUM_AVAILABLE 1
#include "benchmark_data.h"
#include "fpga_wrappers.h"
#include "runtime_parser.h"
#include "schema_rom.h"

#include "workload.h"
#include "benchmark_registry.h"
#include "deserialize.h"
#include "runtime_scatter.h"

namespace {

size_t file_size(const std::string& p) {
    std::ifstream f(p, std::ios::binary | std::ios::ate);
    return f ? (size_t)f.tellg() : 0;
}

bool read_file(const std::string& p, std::vector<uint8_t>& out) {
    std::ifstream f(p, std::ios::binary | std::ios::ate);
    if (!f) return false;
    std::streamsize n = f.tellg();
    f.seekg(0);
    out.resize((size_t)n);
    if (n) f.read((char*)out.data(), n);
    return true;
}

// Registry names are like "M1_c0"; the schema knows the message as "M1".
std::string message_of(const std::string& workload_name) {
    size_t p = workload_name.rfind("_c");
    return (p == std::string::npos) ? workload_name : workload_name.substr(0, p);
}

// A workload's wire file is the serialize host's golden, read from the same place under the same name.
std::string wire_file(const std::string& suite, const std::string& workload) {
    return "../testbench/sw/" + suite + "/results/" + suite + "_" + workload + "_0.bin";
}

double ms_since(std::chrono::high_resolution_clock::time_point t) {
    return std::chrono::duration<double, std::milli>(
               std::chrono::high_resolution_clock::now() - t).count();
}

struct PEContext {
    std::vector<int> jobs;
    uint8_t* pdir = nullptr;             // host RAM, written by the kernel
    volatile uint8_t* out_flags = nullptr;
    std::vector<uint8_t> wire;           // staged, then migrated to HBM
    size_t wire_bytes = 0;
    size_t flag_alloc = 0;               // flag beats, spans DE_ITERS iterations
    uint32_t flag_base = 0;              // beat index of the flag region
    size_t flag_bytes = 0;               // flag beats per iteration
};

}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "usage: " << argv[0] << " <xclbin> <benchmark>\n"
                  << "  reads ../testbench/sw/<benchmark>/results/, so run from protoxl/\n";
        return EXIT_FAILURE;
    }
    const std::string xclbin = argv[1];
    const std::string bench = argv[2];

    std::vector<Workload> workloads;
    if      (bench == "bench0") register_bench0(workloads);
    else if (bench == "bench1") register_bench1(workloads);
    else if (bench == "bench2") register_bench2(workloads);
    else if (bench == "bench3") register_bench3(workloads);
    else if (bench == "bench4") register_bench4(workloads);
    else if (bench == "bench5") register_bench5(workloads);
    else if (bench == "gnutella") register_gnutella(workloads);
    else if (bench == "lobster") register_lobster(workloads);
    else if (bench == "tinystories") register_tinystories(workloads);
    else if (bench == "stackoverflow") register_stackoverflow(workloads);
    else if (bench == "legal") register_legal(workloads);
    else if (bench == "web") register_web(workloads);
    else { std::cerr << "unknown benchmark " << bench << "\n"; return 1; }

    std::cout << ">> Deserialize: " << bench << " | " << workloads.size()
              << " workloads | " << NUM_DE_PES << " PEs\n";

    // --- schema ROM, packed once on the host ---
    static std::vector<uint16_t> rom_index(DE_ROM_INDEX_SIZE);
    static std::vector<uint64_t> rom_entry(DE_MAX_ROM_ENTRIES);
    int rom_entries = 0;
    std::string err;
    if (!protoxl_schema::build_schema_rom(rom_index.data(), rom_entry.data(),
                                          rom_entries, err)) {
        std::cerr << "schema ROM: " << err << "\n";
        return 1;
    }
    // Pack the schema ROM into 512-bit beats and send only the populated prefix.
    const size_t idx_used = (size_t)protoxl_schema::ROM_MSG_COUNT * DE_ROM_FIELDS;
    std::vector<uint64_t> romi_w((idx_used + 31) / 32 * 8, 0);
    for (size_t i = 0; i < idx_used; ++i)
        ((uint16_t*)romi_w.data())[i] = rom_index[i];
    std::vector<uint64_t> rome_w(((size_t)rom_entries + 7) / 8 * 8, 0);
    for (int i = 0; i < rom_entries; ++i) rome_w[i] = rom_entry[i];
    const size_t idx_beats = romi_w.size() / 8;
    const size_t ent_beats = rome_w.size() / 8;

    // Verify the packed ROM unpacks as the kernel indexes it; a packing error misclassifies every field.
    {
        const uint16_t* iw = (const uint16_t*)romi_w.data();
        const uint64_t* ew = rome_w.data();
        size_t bad = 0;
        for (size_t i = 0; i < idx_used; ++i) if (iw[i] != rom_index[i]) ++bad;
        for (int i = 0; i < rom_entries; ++i) if (ew[i] != rom_entry[i]) ++bad;
        if (bad) {
            std::cerr << "schema ROM packing is wrong in " << bad << " place(s)\n";
            return 1;
        }
    }

    std::cout << "   schema ROM: " << protoxl_schema::ROM_MSG_COUNT
              << " message types, " << rom_entries << " entries, "
              << idx_beats + ent_beats << " beats (packing verified)\n";

    // --- partition work and stage wire bytes ---
    std::vector<PEContext> pe(NUM_DE_PES);
    for (size_t i = 0; i < workloads.size(); ++i) pe[i % NUM_DE_PES].jobs.push_back((int)i);

    // One wire buffer per workload, padded to a block boundary.
    std::vector<std::vector<uint8_t> > wire_of(workloads.size());
    std::vector<size_t> wire_len(workloads.size(), 0);
    // DE_ITERS repeats the decode in one launch, hiding the ~30 us per-launch overhead that dominates small messages.
    unsigned iters = 1;
    if (const char* it = std::getenv("DE_ITERS")) {
        long v = std::strtol(it, nullptr, 10);
        if (v > 0) iters = (unsigned)v;
    }

    size_t total_wire = 0, max_padded = 0;
    for (size_t i = 0; i < workloads.size(); ++i) {
        const std::string path = wire_file(bench, workloads[i].name);
        std::vector<uint8_t> w;
        if (!read_file(path, w)) {
            std::cerr << "cannot read " << path << "\n"
                      << "  (run from protoxl/; populate the goldens with"
                      << " testbench/ref/populate_goldens.py)\n";
            return 1;
        }
        size_t padded = ((w.size() + DE_BLOCK_SIZE - 1) / DE_BLOCK_SIZE) * DE_BLOCK_SIZE;
        wire_of[i].assign(padded, 0);
        std::memcpy(wire_of[i].data(), w.data(), w.size());
        wire_len[i] = w.size();
        total_wire += w.size();
        if (padded > max_padded) max_padded = padded;
    }
    for (int p = 0; p < NUM_DE_PES; ++p) pe[p].wire_bytes = max_padded;
    std::cout << "   wire input: " << std::fixed << std::setprecision(2)
              << total_wire / (1024.0 * 1024.0) << " MB\n";

    // --- OpenCL ---
    cl_int cl_err;
    auto devices = xcl::get_xil_devices();
    if (devices.empty()) { std::cerr << "no device\n"; return 1; }
    cl::Device dev;
    bool found = false;
    for (auto& d : devices)
        if (d.getInfo<CL_DEVICE_NAME>().find("u55c") != std::string::npos) { dev = d; found = true; break; }
    if (!found) { std::cerr << "no u55c\n"; return 1; }

    cl::Context ctx(dev, nullptr, nullptr, nullptr, &cl_err);
    cl::CommandQueue q(ctx, dev, CL_QUEUE_PROFILING_ENABLE | CL_QUEUE_OUT_OF_ORDER_EXEC_MODE_ENABLE, &cl_err);
    // Wire uploads use their own queue so kernels do not wait behind unrelated transfers.
    cl_int cl_err_dma = CL_SUCCESS;
    cl::CommandQueue qdma(ctx, dev, CL_QUEUE_PROFILING_ENABLE | CL_QUEUE_OUT_OF_ORDER_EXEC_MODE_ENABLE, &cl_err_dma);
    auto bin = xcl::read_binary_file(xclbin);
    cl::Program::Binaries bins{{bin.data(), bin.size()}};
    cl::Program prog(ctx, {dev}, bins, nullptr, &cl_err);

    std::vector<cl::Kernel> krnl(NUM_DE_PES);
    for (int p = 0; p < NUM_DE_PES; ++p) {
        std::string nm = "protoxl_de:{protoxl_de_" + std::to_string(p + 1) + "}";
        krnl[p] = cl::Kernel(prog, nm.c_str(), &cl_err);
        if (cl_err != CL_SUCCESS) { std::cerr << "missing kernel " << nm << "\n"; return 1; }
    }

    std::vector<cl::Buffer> b_wire(NUM_DE_PES), b_pdir(NUM_DE_PES),
                            b_romi(NUM_DE_PES), b_rome(NUM_DE_PES),
                            b_infl(NUM_DE_PES);
    // Input flags: one EOS chunk word with the exact byte count per iteration, plus an EMPTY guard word against overruns.
    const size_t DE_IN_FLAG_WORDS = 2;
    const size_t infl_bytes = ((DE_IN_FLAG_WORDS * iters * 4) + 4095) & ~(size_t)4095;
    std::vector<std::vector<uint32_t> > infl(NUM_DE_PES,
        std::vector<uint32_t>(infl_bytes / 4, 0));

    for (int p = 0; p < NUM_DE_PES; ++p) {
        // One output flag per DE_BLOCK_SIZE of PDIR, so the count follows the PDIR size.
        const size_t flag_bytes =
            (((pe[p].wire_bytes * 12) + DE_BLOCK_SIZE) >> DE_BLK_SIZE_LOG) + 8;
        pe[p].flag_bytes = flag_bytes;
        // The flag buffer spans every iteration (out_flags[flag_offset * iter + block]).
        const size_t flag_alloc = flag_bytes * iters;
        // PDIR sized at 12x wire (worst measured expansion 8.4x).
        const size_t pdir_bytes = ((pe[p].wire_bytes * 12) + DE_BLOCK_SIZE) & ~(size_t)(DE_BLOCK_SIZE - 1);
        // Flags sit in pdir_out after the data, one per 64-byte beat, with flag_base given in beats (keeps WRITE_LOOP at II=1).
        const size_t flag_base_beat = pdir_bytes / DE_BEAT_BYTES;
        const size_t pdir_alloc = pdir_bytes + flag_alloc * DE_BEAT_BYTES;

        auto chk = [&](const char* what) {
            if (cl_err != CL_SUCCESS) {
                std::cerr << "buffer alloc failed for " << what << ": " << cl_err << "\n";
                std::exit(1);
            }
        };

        // Wire, ROM and input flags live in HBM, each pinned to its argument's bank (.param = kernel, .flags = arg index).
        auto dev_ext = [&](unsigned argidx) {
            cl_mem_ext_ptr_t e = {0};
            e.obj = nullptr;
            e.flags = argidx;
            e.param = krnl[p].get();
            return e;
        };
        cl_mem_ext_ptr_t ew = dev_ext(0), ei = dev_ext(2), ee = dev_ext(3), ef = dev_ext(10);
        b_infl[p]   = cl::Buffer(ctx, CL_MEM_READ_ONLY  | CL_MEM_EXT_PTR_XILINX, infl_bytes, &ef, &cl_err); chk("in_flags");
        b_wire[p]   = cl::Buffer(ctx, CL_MEM_READ_ONLY  | CL_MEM_EXT_PTR_XILINX, pe[p].wire_bytes, &ew, &cl_err); chk("wire_in");
        b_romi[p]   = cl::Buffer(ctx, CL_MEM_READ_ONLY  | CL_MEM_EXT_PTR_XILINX, romi_w.size() * 8, &ei, &cl_err); chk("rom_index");
        b_rome[p]   = cl::Buffer(ctx, CL_MEM_READ_ONLY  | CL_MEM_EXT_PTR_XILINX, rome_w.size() * 8, &ee, &cl_err); chk("rom_entry");

        // PDIR and its flags live in host RAM so blocks are consumed as they land.
        cl_mem_ext_ptr_t ext_p = {0}; ext_p.flags = XCL_MEM_EXT_HOST_ONLY;
        b_pdir[p] = cl::Buffer(ctx, CL_MEM_READ_WRITE | CL_MEM_EXT_PTR_XILINX, pdir_alloc, &ext_p, &cl_err); chk("pdir_out");

        // Bind buffers before mapping or writing them, or they get no bank and the CU rejects them.
        krnl[p].setArg(0, b_wire[p]);
        krnl[p].setArg(1, b_pdir[p]);
        krnl[p].setArg(2, b_romi[p]);
        krnl[p].setArg(3, b_rome[p]);
        krnl[p].setArg(10, b_infl[p]);

        pe[p].pdir = (uint8_t*)q.enqueueMapBuffer(b_pdir[p], CL_TRUE, CL_MAP_READ | CL_MAP_WRITE, 0, pdir_alloc, nullptr, nullptr, &cl_err);
        // One flag per beat, inside the PDIR mapping.
        pe[p].out_flags = (volatile uint8_t*)(pe[p].pdir + flag_base_beat * DE_BEAT_BYTES);
        pe[p].flag_base = (uint32_t)flag_base_beat;
        pe[p].flag_alloc = flag_alloc;
        std::memset((void*)pe[p].out_flags, DE_FLAG_EMPTY, flag_alloc * DE_BEAT_BYTES);

        // Stage wire bytes, ROM, and the input-ready flags into device memory.
        q.enqueueWriteBuffer(b_romi[p], CL_FALSE, 0, romi_w.size() * 8, romi_w.data());
        q.enqueueWriteBuffer(b_rome[p], CL_FALSE, 0, rome_w.size() * 8, rome_w.data());
    }

    q.finish();
    _mm_sfence();

    for (int idx = 0; idx < (int)workloads.size(); ++idx)
        if (workloads[idx].scatter_init) workloads[idx].scatter_init();

    // Run: one launch per message; reports launch_ms (host wall clock) and device_ms (kernel only), whose difference is per-launch overhead.
    double kernel_ms = 0.0, device_ms = 0.0, scatter_ms = 0.0, scatter_wall_ms = 0.0;
    double upload_ms = 0.0, verify_ms = 0.0, upload_dma_ms = 0.0, preshape_ms = 0.0;
    unsigned launches = 0;
    int failures = 0;
    auto t_all = std::chrono::high_resolution_clock::now();

    // DE_ONLY=<message> restricts the run to one workload.
    const char* only = std::getenv("DE_ONLY");

    // Launch one workload per PE per batch and wait on the batch, so kernels overlap; wire uploads run one batch ahead.
    std::vector<cl::Event> wr_ev(NUM_DE_PES);
    std::vector<char> wr_ok(NUM_DE_PES, 0);
    auto enqueue_writes = [&](size_t wbase) {
        for (int p = 0; p < NUM_DE_PES; ++p) wr_ok[p] = 0;
        for (int p = 0; p < NUM_DE_PES && wbase + (size_t)p < workloads.size(); ++p) {
            const size_t i = wbase + (size_t)p;
            if (only && message_of(workloads[i].name) != std::string(only)) continue;
            cl::Event wev;
            qdma.enqueueWriteBuffer(b_wire[p], CL_FALSE, 0, wire_of[i].size(),
                                    wire_of[i].data(), nullptr, &wev);
            // Input flags are uploaded with the wire bytes, so the kernel's first flag poll succeeds.
            for (unsigned it = 0; it < iters; ++it)
                infl[p][it * DE_IN_FLAG_WORDS] =
                    ((uint32_t)wire_len[i] << DE_IN_BYTES_SHIFT) | (uint32_t)DE_FLAG_EOS;
            std::vector<cl::Event> wdep{wev};
            cl::Event fev;
            qdma.enqueueWriteBuffer(b_infl[p], CL_FALSE, 0, infl_bytes,
                                    infl[p].data(), &wdep, &fev);
            wr_ev[p] = fev;
            wr_ok[p] = 1;
        }
        // No qdma.flush(): XRT submits eagerly and flushing cost 3.43 ms on legal; restore it if a future XRT hangs on the first batch.
    };
    {
        const auto t_up0 = std::chrono::high_resolution_clock::now();
        enqueue_writes(0);
        upload_ms += ms_since(t_up0);
    }

    for (size_t base = 0; base < workloads.size(); base += NUM_DE_PES) {
        struct Live { size_t i; int p; };
        std::vector<Live> live;
        std::vector<cl::Event> evs;
        std::vector<cl::Event> wr_evs;

        for (int p = 0; p < NUM_DE_PES && base + (size_t)p < workloads.size(); ++p) {
            const size_t i = base + (size_t)p;
            if (only && message_of(workloads[i].name) != std::string(only)) continue;
            const size_t flag_bytes = pe[p].flag_bytes;

            std::memset((void*)pe[p].out_flags, DE_FLAG_EMPTY, pe[p].flag_alloc * DE_BEAT_BYTES);
            _mm_sfence();

            // This PE's wire was uploaded a batch ago; just depend on that transfer.
            if (!wr_ok[p]) continue;
            wr_evs.push_back(wr_ev[p]);

            int root = protoxl_schema::schema_root_id(message_of(workloads[i].name).c_str());
            if (root < 0) { std::cerr << "  no schema root for " << workloads[i].name << "\n"; ++failures; continue; }

            krnl[p].setArg(4, (uint32_t)pe[p].flag_base);
            krnl[p].setArg(5, (uint32_t)flag_bytes);
            krnl[p].setArg(6, (uint32_t)root);
            krnl[p].setArg(7, (uint32_t)idx_beats);
            krnl[p].setArg(8, (uint32_t)ent_beats);
            krnl[p].setArg(9, (uint32_t)iters);
            krnl[p].setArg(11, (uint32_t)0);
            krnl[p].setArg(12, (uint32_t)DE_IN_FLAG_WORDS);

            std::vector<cl::Event> deps{wr_ev[p]};
            cl::Event ev;
            q.enqueueTask(krnl[p], &deps, &ev);
            evs.push_back(ev);
            live.push_back({i, p});
        }
        if (evs.empty()) continue;

        const auto t0 = std::chrono::high_resolution_clock::now();
        for (auto& e : evs) e.wait();
        kernel_ms += ms_since(t0);
        for (auto& e : evs) {
            cl_ulong st = 0, en = 0;
            e.getProfilingInfo(CL_PROFILING_COMMAND_START, &st);
            e.getProfilingInfo(CL_PROFILING_COMMAND_END, &en);
            device_ms += (double)(en - st) * 1e-6;
            ++launches;
        }

        // Kernels are done, so start the next batch's uploads before scattering.
        {
            const auto t_upn = std::chrono::high_resolution_clock::now();
            enqueue_writes(base + (size_t)NUM_DE_PES);
            upload_ms += ms_since(t_upn);
        }
        // Device-side transfer durations, so the DMA cost stays on the books now that it overlaps.
        for (auto& e : wr_evs) {
            cl_ulong st = 0, en = 0;
            e.getProfilingInfo(CL_PROFILING_COMMAND_START, &st);
            e.getProfilingInfo(CL_PROFILING_COMMAND_END, &en);
            upload_dma_ms += (double)(en - st) * 1e-6;
        }

        // Scatter the batch in parallel (each workload has its own object and table); results are printed afterwards in order.
        struct Res {
            bool ok = false;
            double ms = 0.0;
            uint32_t slots = 0;
            int bad = 0;
            std::string err, first_bad;
        };
        std::vector<Res> res(live.size());

        // Pre-scatter: size the destination graph once so scatter is allocation-free; timed apart as setup, like host.cpp's header pass.
        const auto t_pre = std::chrono::high_resolution_clock::now();
#ifdef _OPENMP
        const int pre_threads = std::min((int)live.size(), omp_get_max_threads());
#endif
#pragma omp parallel for schedule(dynamic) num_threads(pre_threads)
        for (long k = 0; k < (long)live.size(); ++k) {
            const Live& L = live[(size_t)k];
            Res& r = res[(size_t)k];
            std::memcpy(&r.slots, pe[L.p].pdir, 4);
            if (workloads[L.i].scatter_preshape)
                workloads[L.i].scatter_preshape(pe[L.p].pdir + DE_SLOT_BYTES, r.slots, r.err);
        }
        preshape_ms += ms_since(t_pre);

        // scatter_wall_ms is what the caller waits for; scatter_ms sums per-workload CPU time for thread-independent comparison.
        const auto t_scatter = std::chrono::high_resolution_clock::now();
        // Never more threads than workloads, while still honouring OMP_NUM_THREADS.
#ifdef _OPENMP
        const int scatter_threads = std::min((int)live.size(), omp_get_max_threads());
#endif
#pragma omp parallel for schedule(dynamic) num_threads(scatter_threads)
        for (long k = 0; k < (long)live.size(); ++k) {
            const Live& L = live[(size_t)k];
            Res& r = res[(size_t)k];
            std::memcpy(&r.slots, pe[L.p].pdir, 4);

            const auto t1 = std::chrono::high_resolution_clock::now();
            r.ok = workloads[L.i].scatter_exec(pe[L.p].pdir + DE_SLOT_BYTES, r.slots,
                                               wire_of[L.i].data(), wire_len[L.i], r.err);
            r.ms = ms_since(t1);
        }
        scatter_wall_ms += ms_since(t_scatter);

        // Verification has its own region and clock so it does not inflate the scatter time.
        const auto t_verify = std::chrono::high_resolution_clock::now();
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) num_threads(scatter_threads)
#endif
        for (long k = 0; k < (long)live.size(); ++k) {
            Res& r = res[(size_t)k];
            if (r.ok) r.bad = workloads[live[(size_t)k].i].scatter_verify(r.first_bad);
        }
        verify_ms += ms_since(t_verify);

        for (size_t k = 0; k < live.size(); ++k) {
            const Live& L = live[k];
            const Res& r = res[k];
            if (!r.ok) {
                std::cerr << "  [FAIL] " << workloads[L.i].name << ": " << r.err << "\n";
                ++failures;
                continue;
            }
            scatter_ms += r.ms;
            if (r.bad) {
                std::cerr << "  [FAIL] " << workloads[L.i].name << ": " << r.bad
                          << " field(s) differ, first " << r.first_bad
                          << " (" << r.slots << " slots)\n";
                ++failures;
            } else {
                std::cout << "  [PASS] " << workloads[L.i].name << " (" << r.slots << " slots)\n";
            }
        }
    }
    double total_ms = ms_since(t_all);
    // Pre-scatter is reported separately and excluded from the runtime total and throughput.
    const double runtime_ms = total_ms - preshape_ms;

    std::cout << "\n======================================================\n";
    std::cout << std::left << std::setw(30) << "Wire input" << ": "
              << total_wire / (1024.0 * 1024.0) << " MB\n";
    std::cout << std::left << std::setw(30) << "Kernel iterations" << ": " << iters << "\n";
    // This wait also covers overlapped wire transfers, so concurrency is a lower bound on PE utilisation.
    std::cout << std::left << std::setw(30) << "Wall in kernels (+wire wait)" << ": " << kernel_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Device kernel time (sum)" << ": " << device_ms << " ms\n";
    if (launches) {
        // Under overlap only the wall time per launch, spread across PEs, is meaningful.
        const double wall_per_launch_us = kernel_ms * 1000.0 / (double)launches;
        std::cout << std::left << std::setw(30) << "Launches" << ": " << launches << "\n";
        std::cout << std::left << std::setw(30) << "Concurrency achieved" << ": "
                  << (kernel_ms > 0 ? device_ms / kernel_ms : 0.0)
                  << " of " << NUM_DE_PES << " PEs\n";
        std::cout << std::left << std::setw(30) << "Wall per launch" << ": "
                  << wall_per_launch_us << " us  (device "
                  << device_ms * 1000.0 / (double)launches << " us)\n";
    }
    if (iters > 1) {
        std::cout << std::left << std::setw(30) << "Device time / iteration" << ": "
                  << device_ms / iters << " ms\n";
    }
    std::cout << std::left << std::setw(30) << "Pre-scatter (setup, excluded)" << ": " << preshape_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Host scatter" << ": " << scatter_wall_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Scatter CPU time (sum)" << ": " << scatter_ms << " ms";
#ifdef _OPENMP
    std::cout << "  (up to " << std::min((int)NUM_DE_PES, omp_get_max_threads()) << " threads)";
#endif
    std::cout << "\n";
    std::cout << std::left << std::setw(30) << "Wire upload (enqueue)" << ": " << upload_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Wire upload (DMA, device)" << ": " << upload_dma_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Verify (not deserialize)" << ": " << verify_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Total" << ": " << runtime_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Total incl. setup" << ": " << total_ms << " ms\n";
    std::cout << std::left << std::setw(30) << "Throughput (aggregate)" << ": "
              << (total_wire * iters / 1e6) / (kernel_ms / 1e3) << " MB/s\n";
    if (device_ms > 0.0) {
        // Per-PE: total device busy time over the bytes it processed.
        std::cout << std::left << std::setw(30) << "Kernel only, per PE" << ": "
                  << (total_wire * iters / 1e6) / (device_ms / 1e3) << " MB/s\n";
    }
    std::cout << "======================================================\n";

    for (auto& w : workloads) if (w.scatter_free) w.scatter_free();
    std::cout << (failures ? "\n[TEST FAILED]\n" : "\n[TEST PASSED]\n");
    return failures ? 1 : 0;
}
