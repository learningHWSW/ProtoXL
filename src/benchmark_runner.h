#pragma once
#include "fpga_wrappers.h"
#include "benchmark_data.h"

inline void run_setters(FPGA_Friendly_Product& wrapper, const RawData_Product& raw) {
    wrapper.set_f1(raw.f1.data(), raw.f1.size());
    wrapper.set_f2(raw.f2.data(), raw.f2.size());
}