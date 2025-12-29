#pragma once
#include "fpga_wrappers.h"
#include "benchmark_data.h"

inline void run_setters(FPGA_Friendly_Product& wrapper, const RawData_Product& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.set_f2(raw.f2);
    wrapper.set_f3(raw.f3);
    wrapper.set_f4(raw.f4);
    wrapper.set_f5(raw.f5);
    wrapper.set_f6(raw.f6);
    wrapper.set_f7(raw.f7);
    wrapper.set_f8(raw.f8);
    wrapper.set_f9(raw.f9);
    wrapper.set_f10(raw.f10);
}