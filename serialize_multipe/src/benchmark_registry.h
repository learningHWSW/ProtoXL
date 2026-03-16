#pragma once
#include <vector>
#include "workload.h"

// Hyperprotobench
void register_bench0(std::vector<Workload>& workloads);
void register_bench1(std::vector<Workload>& workloads);
void register_bench2(std::vector<Workload>& workloads);
void register_bench3(std::vector<Workload>& workloads);
void register_bench4(std::vector<Workload>& workloads);
void register_bench5(std::vector<Workload>& workloads);

// microbench
void register_gnutella(std::vector<Workload>& workloads);
void register_lobster(std::vector<Workload>& workloads);
void register_tinystories(std::vector<Workload>& workloads);
void register_stackoverflow(std::vector<Workload>& workloads);
void register_legal(std::vector<Workload>& workloads);
void register_web(std::vector<Workload>& workloads);
