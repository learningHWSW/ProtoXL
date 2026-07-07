
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"
// Signal to runtime_inc_parser.h that resolve_enum() is available here
#define RESOLVE_ENUM_AVAILABLE 1

void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

inline std::string resolve_enum(const std::string& val_str) {
    static const std::unordered_map<std::string, std::string> enum_map = {
        {"E1_UNSPECIFIED", "0"},
        {"M1::E1_UNSPECIFIED", "0"},
        {"E1_CONST_1", "5"},
        {"M1::E1_CONST_1", "35"},
        {"E1_CONST_2", "78"},
        {"M1::E1_CONST_2", "7"},
        {"E1_CONST_3", "21"},
        {"M1::E1_CONST_3", "77"},
        {"E1_CONST_4", "121"},
        {"M1::E1_CONST_4", "15"},
        {"E1_CONST_5", "57"},
        {"M1::E1_CONST_5", "53"},
        {"M3::E1_UNSPECIFIED", "0"},
        {"M3::E1_CONST_1", "69"},
        {"M3::E1_CONST_2", "122"},
        {"M3::E1_CONST_3", "10"},
        {"M3::E1_CONST_4", "9754"},
        {"M3::E1_CONST_5", "27"},
        {"E2_UNSPECIFIED", "0"},
        {"M3::E2_UNSPECIFIED", "0"},
        {"E2_CONST_1", "69"},
        {"M3::E2_CONST_1", "9"},
        {"E2_CONST_2", "10"},
        {"M3::E2_CONST_2", "42"},
        {"E2_CONST_3", "86"},
        {"M3::E2_CONST_3", "81"},
        {"E2_CONST_4", "126"},
        {"M3::E2_CONST_4", "50"},
        {"E2_CONST_5", "94"},
        {"M3::E2_CONST_5", "31"},
        {"M11::E1_UNSPECIFIED", "0"},
        {"M11::E1_CONST_1", "67"},
        {"M11::E1_CONST_2", "100"},
        {"M11::E1_CONST_3", "108"},
        {"M11::E1_CONST_4", "88"},
        {"M11::E1_CONST_5", "91"},
        {"M11::E2_UNSPECIFIED", "0"},
        {"M11::E2_CONST_1", "69"},
        {"M11::E2_CONST_2", "10"},
        {"M11::E2_CONST_3", "86"},
        {"M11::E2_CONST_4", "126"},
        {"M11::E2_CONST_5", "94"},
        {"M11::M12::E1_UNSPECIFIED", "0"},
        {"M12::E1_UNSPECIFIED", "0"},
        {"M11::M12::E1_CONST_1", "5"},
        {"M12::E1_CONST_1", "5"},
        {"M11::M12::E1_CONST_2", "78"},
        {"M12::E1_CONST_2", "78"},
        {"M11::M12::E1_CONST_3", "21"},
        {"M12::E1_CONST_3", "21"},
        {"M11::M12::E1_CONST_4", "121"},
        {"M12::E1_CONST_4", "121"},
        {"M11::M12::E1_CONST_5", "57"},
        {"M12::E1_CONST_5", "57"},
    };
    auto it = enum_map.find(val_str);
    if (it != enum_map.end()) return it->second;
    std::string key = val_str;
    while (true) {
        size_t pos = key.find("::");
        if (pos == std::string::npos) break;
        key = key.substr(pos + 2);
        auto it2 = enum_map.find(key);
        if (it2 != enum_map.end()) return it2->second;
    }
    return val_str;  // not an enum constant, return as-is
}

inline void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f1), FPGA_Friendly_M16::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f2), FPGA_Friendly_M16::header_for_f2, FT_DOUBLE, 1, prefix + "f2"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f1), FPGA_Friendly_M13::header_for_f1, FT_UINT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f2), FPGA_Friendly_M13::header_for_f2, FT_UINT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f3), FPGA_Friendly_M13::header_for_f3, FT_BYTES, 1, prefix + "f3"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f1), FPGA_Friendly_M12::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f2), FPGA_Friendly_M12::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f3), FPGA_Friendly_M12::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f1), FPGA_Friendly_M11::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f2), FPGA_Friendly_M11::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f3), FPGA_Friendly_M11::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f4), FPGA_Friendly_M11::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f5), FPGA_Friendly_M11::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f6), FPGA_Friendly_M11::header_for_f6, FT_BYTES, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f7), FPGA_Friendly_M11::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f8), FPGA_Friendly_M11::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f9), FPGA_Friendly_M11::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({0, FPGA_Friendly_M11::header_start_f10, FT_SUBMSG_START, 1, prefix + "f10"});
    build_table_M12(table, base_offset + OFFSET_OF(RawData_M11, f10), prefix + "f10.");
    table.push_back({0, FPGA_Friendly_M11::header_end_f10, FT_SUBMSG_END, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f11), FPGA_Friendly_M11::header_for_f11, FT_UINT64, 1, prefix + "f11"});
    table.push_back({0, FPGA_Friendly_M11::header_start_f12, FT_SUBMSG_START, 1, prefix + "f12"});
    build_table_M13(table, base_offset + OFFSET_OF(RawData_M11, f12), prefix + "f12.");
    table.push_back({0, FPGA_Friendly_M11::header_end_f12, FT_SUBMSG_END, 1, prefix + "f12"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f1), FPGA_Friendly_M8::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f2), FPGA_Friendly_M8::header_for_f2, FT_BOOL, 1, prefix + "f2"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f1), FPGA_Friendly_M10::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f2), FPGA_Friendly_M10::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f3), FPGA_Friendly_M10::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f1), FPGA_Friendly_M9::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f2), FPGA_Friendly_M9::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f3), FPGA_Friendly_M9::header_packed_start_f3, FT_INT32_PACKED, 0, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M9::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M10(table, base_offset + OFFSET_OF(RawData_M9, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M9::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f5), FPGA_Friendly_M9::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f6), FPGA_Friendly_M9::header_for_f6, FT_INT64, 1, prefix + "f6"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f1), FPGA_Friendly_M30::header_for_f1, FT_INT64, 1, prefix + "f1"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, f1), FPGA_Friendly_M27::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, f2), FPGA_Friendly_M27::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f1), FPGA_Friendly_M28::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f1), FPGA_Friendly_M29::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f2), FPGA_Friendly_M29::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f1), FPGA_Friendly_M26::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f2), FPGA_Friendly_M26::header_for_f2, FT_DOUBLE, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f3), FPGA_Friendly_M26::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f4), FPGA_Friendly_M26::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M26::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M27(table, base_offset + OFFSET_OF(RawData_M26, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M26::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f6), FPGA_Friendly_M26::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M26::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M28(table, base_offset + OFFSET_OF(RawData_M26, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M26::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f8), FPGA_Friendly_M26::header_for_f8, FT_BOOL, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M26::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M29(table, base_offset + OFFSET_OF(RawData_M26, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M26::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f10), FPGA_Friendly_M26::header_for_f10, FT_INT32, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f11), FPGA_Friendly_M26::header_for_f11, FT_INT64, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f12), FPGA_Friendly_M26::header_for_f12, FT_DOUBLE, 1, prefix + "f12"});
    table.push_back({0, FPGA_Friendly_M26::header_start_f13, FT_SUBMSG_START, 1, prefix + "f13"});
    build_table_M30(table, base_offset + OFFSET_OF(RawData_M26, f13), prefix + "f13.");
    table.push_back({0, FPGA_Friendly_M26::header_end_f13, FT_SUBMSG_END, 1, prefix + "f13"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f14), FPGA_Friendly_M26::header_packed_start_f14, FT_INT32_PACKED, 0, prefix + "f14"});
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f1), FPGA_Friendly_M2::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f2), FPGA_Friendly_M2::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f3), FPGA_Friendly_M2::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f4), FPGA_Friendly_M2::header_for_f4, FT_BYTES, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f5), FPGA_Friendly_M2::header_for_f5, FT_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f6), FPGA_Friendly_M2::header_for_f6, FT_BYTES, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f7), FPGA_Friendly_M2::header_for_f7, FT_BYTES, 1, prefix + "f7"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f1), FPGA_Friendly_M1::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f2), FPGA_Friendly_M1::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f3), FPGA_Friendly_M1::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f4), FPGA_Friendly_M1::header_for_f4, FT_BOOL, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f5), FPGA_Friendly_M1::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f6), FPGA_Friendly_M1::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M2(table, base_offset + OFFSET_OF(RawData_M1, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f8), FPGA_Friendly_M1::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f9), FPGA_Friendly_M1::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f10), FPGA_Friendly_M1::header_for_f10, FT_BYTES, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f11), FPGA_Friendly_M1::header_for_f11, FT_INT64, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f12), FPGA_Friendly_M1::header_for_f12, FT_BYTES, 1, prefix + "f12"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f1), FPGA_Friendly_M4::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f2), FPGA_Friendly_M4::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f1), FPGA_Friendly_M5::header_packed_start_f1, FT_INT32_PACKED, 0, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f2), FPGA_Friendly_M5::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f1), FPGA_Friendly_M6::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f2), FPGA_Friendly_M6::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f3), FPGA_Friendly_M6::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f4), FPGA_Friendly_M6::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f5), FPGA_Friendly_M6::header_for_f5, FT_UINT64, 1, prefix + "f5"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f1), FPGA_Friendly_M3::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f2), FPGA_Friendly_M3::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f3), FPGA_Friendly_M3::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f4), FPGA_Friendly_M3::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f5), FPGA_Friendly_M3::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M3::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M4(table, base_offset + OFFSET_OF(RawData_M3, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M3::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f7), FPGA_Friendly_M3::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f8), FPGA_Friendly_M3::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f9), FPGA_Friendly_M3::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f10), FPGA_Friendly_M3::header_for_f10, FT_INT32, 1, prefix + "f10"});
    table.push_back({0, FPGA_Friendly_M3::header_start_f11, FT_SUBMSG_START, 1, prefix + "f11"});
    build_table_M5(table, base_offset + OFFSET_OF(RawData_M3, f11), prefix + "f11.");
    table.push_back({0, FPGA_Friendly_M3::header_end_f11, FT_SUBMSG_END, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f12), FPGA_Friendly_M3::header_for_f12, FT_INT64, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f13), FPGA_Friendly_M3::header_for_f13, FT_FIXED64, 1, prefix + "f13"});
    table.push_back({0, FPGA_Friendly_M3::header_start_f14, FT_SUBMSG_START, 1, prefix + "f14"});
    build_table_M6(table, base_offset + OFFSET_OF(RawData_M3, f14), prefix + "f14.");
    table.push_back({0, FPGA_Friendly_M3::header_end_f14, FT_SUBMSG_END, 1, prefix + "f14"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f1), FPGA_Friendly_M23::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f2), FPGA_Friendly_M23::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f3), FPGA_Friendly_M23::header_for_f3, FT_UINT64, 1, prefix + "f3"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f1), FPGA_Friendly_M25::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f1), FPGA_Friendly_M24::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f1), FPGA_Friendly_M22::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f2), FPGA_Friendly_M22::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f3), FPGA_Friendly_M22::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M22::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M23(table, base_offset + OFFSET_OF(RawData_M22, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M22::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f5), FPGA_Friendly_M22::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f6), FPGA_Friendly_M22::header_for_f6, FT_UINT64, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M22::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M24(table, base_offset + OFFSET_OF(RawData_M22, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M22::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({0, FPGA_Friendly_M22::header_start_f8, FT_SUBMSG_START, 1, prefix + "f8"});
    build_table_M25(table, base_offset + OFFSET_OF(RawData_M22, f8), prefix + "f8.");
    table.push_back({0, FPGA_Friendly_M22::header_end_f8, FT_SUBMSG_END, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f9), FPGA_Friendly_M22::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f10), FPGA_Friendly_M22::header_for_f10, FT_INT32, 1, prefix + "f10"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f1), FPGA_Friendly_M15::header_packed_start_f1, FT_UINT64_PACKED, 0, prefix + "f1"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M14::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M15(table, base_offset + OFFSET_OF(RawData_M14, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M14::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f2), FPGA_Friendly_M14::header_packed_start_f2, FT_INT32_PACKED, 0, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M14::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M16(table, base_offset + OFFSET_OF(RawData_M14, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M14::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f4), FPGA_Friendly_M14::header_for_f4, FT_BYTES, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f5), FPGA_Friendly_M14::header_for_f5, FT_INT64, 1, prefix + "f5"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f1), FPGA_Friendly_M18::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f2), FPGA_Friendly_M18::header_for_f2, FT_INT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f3), FPGA_Friendly_M18::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f4), FPGA_Friendly_M18::header_for_f4, FT_BYTES, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f5), FPGA_Friendly_M18::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f6), FPGA_Friendly_M18::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f7), FPGA_Friendly_M18::header_for_f7, FT_INT32, 1, prefix + "f7"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M17::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M18(table, base_offset + OFFSET_OF(RawData_M17, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M17::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f2), FPGA_Friendly_M17::header_packed_start_f2, FT_INT32_PACKED, 0, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f3), FPGA_Friendly_M17::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f4), FPGA_Friendly_M17::header_for_f4, FT_DOUBLE, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f5), FPGA_Friendly_M17::header_for_f5, FT_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f6), FPGA_Friendly_M17::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f7), FPGA_Friendly_M17::header_for_f7, FT_BYTES, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f8), FPGA_Friendly_M17::header_packed_start_f8, FT_INT32_PACKED, 0, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f9), FPGA_Friendly_M17::header_for_f9, FT_INT64, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f10), FPGA_Friendly_M17::header_for_f10, FT_BYTES, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f11), FPGA_Friendly_M17::header_for_f11, FT_INT32, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f12), FPGA_Friendly_M17::header_for_f12, FT_STRING, 1, prefix + "f12"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, f1), FPGA_Friendly_M20::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, f2), FPGA_Friendly_M20::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f1), FPGA_Friendly_M7::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f2), FPGA_Friendly_M7::header_for_f2, FT_FIXED32, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M7::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M8(table, base_offset + OFFSET_OF(RawData_M7, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M7::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f1), FPGA_Friendly_M21::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f2), FPGA_Friendly_M21::header_for_f2, FT_BOOL, 1, prefix + "f2"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f1), FPGA_Friendly_M19::header_for_f1, FT_FIXED32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M19::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M20(table, base_offset + OFFSET_OF(RawData_M19, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M19::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f3), FPGA_Friendly_M19::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f4), FPGA_Friendly_M19::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f5), FPGA_Friendly_M19::header_for_f5, FT_UINT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f6), FPGA_Friendly_M19::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f7), FPGA_Friendly_M19::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({0, FPGA_Friendly_M19::header_start_f8, FT_SUBMSG_START, 1, prefix + "f8"});
    build_table_M21(table, base_offset + OFFSET_OF(RawData_M19, f8), prefix + "f8.");
    table.push_back({0, FPGA_Friendly_M19::header_end_f8, FT_SUBMSG_END, 1, prefix + "f8"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

