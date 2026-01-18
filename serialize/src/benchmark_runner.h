#pragma once
#include "fpga_wrappers.h"
#include "benchmark_data.h"

// Forward Declarations for recursive calls
void run_setters_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_setters_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_setters_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_setters_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw);

inline void run_setters_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.set_f2(raw.f2);
    wrapper.set_f3(raw.f3);
    wrapper.start_f4();
    FPGA_Friendly_M2 nested_f4(wrapper.get_buffer());
    run_setters_M2(nested_f4, raw.f4);
    wrapper.end_f4();
}

inline void run_setters_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.start_f1();
    FPGA_Friendly_M3 nested_f1(wrapper.get_buffer());
    run_setters_M3(nested_f1, raw.f1);
    wrapper.end_f1();
    wrapper.start_f2();
    FPGA_Friendly_M4 nested_f2(wrapper.get_buffer());
    run_setters_M4(nested_f2, raw.f2);
    wrapper.end_f2();
    wrapper.set_f3(raw.f3);
}

inline void run_setters_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.set_f2(raw.f2);
}

inline void run_setters_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.set_f1(raw.f1);
}

