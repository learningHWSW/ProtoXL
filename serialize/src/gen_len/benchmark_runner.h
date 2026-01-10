#pragma once
#include "fpga_wrappers.h"
#include "benchmark_data.h"

// Forward Declarations for recursive calls
void run_setters_SubMessage(FPGA_Friendly_SubMessage& wrapper, const RawData_SubMessage& raw);
void run_setters_Product(FPGA_Friendly_Product& wrapper, const RawData_Product& raw);

inline void run_setters_SubMessage(FPGA_Friendly_SubMessage& wrapper, const RawData_SubMessage& raw) {
    wrapper.set_sub_id(raw.sub_id);
    wrapper.set_sub_name(raw.sub_name.data(), raw.sub_name.size());
}

inline void run_setters_Product(FPGA_Friendly_Product& wrapper, const RawData_Product& raw) {
    // Repeated SubMessage: f1
    for (const auto& item : raw.f1) {
        wrapper.start_f1();
        FPGA_Friendly_SubMessage nested_f1(wrapper.get_buffer());
        run_setters_SubMessage(nested_f1, item);
        wrapper.end_f1();
    }
}
