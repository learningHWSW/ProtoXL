#pragma once
#include "fpga_wrappers.h"
#include "benchmark_data.h"

// Forward Declarations for recursive calls
void run_setters_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_setters_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_setters_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_setters_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw);
void run_setters_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw);
void run_setters_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw);
void run_setters_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw);

inline void run_setters_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.start_f2();
    FPGA_Friendly_M2 nested_f2(wrapper.get_buffer());
    run_setters_M2(nested_f2, raw.f2);
    wrapper.end_f2();
}

inline void run_setters_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.start_f2();
    FPGA_Friendly_M3 nested_f2(wrapper.get_buffer());
    run_setters_M3(nested_f2, raw.f2);
    wrapper.end_f2();
}

inline void run_setters_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.start_f2();
    FPGA_Friendly_M4 nested_f2(wrapper.get_buffer());
    run_setters_M4(nested_f2, raw.f2);
    wrapper.end_f2();
    wrapper.start_f3();
    FPGA_Friendly_M5 nested_f3(wrapper.get_buffer());
    run_setters_M5(nested_f3, raw.f3);
    wrapper.end_f3();
    wrapper.start_f4();
    FPGA_Friendly_M6 nested_f4(wrapper.get_buffer());
    run_setters_M6(nested_f4, raw.f4);
    wrapper.end_f4();
    wrapper.start_f5();
    FPGA_Friendly_M7 nested_f5(wrapper.get_buffer());
    run_setters_M7(nested_f5, raw.f5);
    wrapper.end_f5();
}

inline void run_setters_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.set_f1(raw.f1);
}

inline void run_setters_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.set_f2(raw.f2);
}

inline void run_setters_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.set_f2(raw.f2);
    wrapper.set_f3(raw.f3);
    wrapper.set_f4(raw.f4);
}

inline void run_setters_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.set_f1(raw.f1);
    wrapper.set_f2(raw.f2);
    wrapper.set_f3(raw.f3);
}

