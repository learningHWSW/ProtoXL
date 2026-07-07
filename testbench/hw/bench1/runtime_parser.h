
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"
// Signal to runtime_inc_parser.h that resolve_enum() is available here
#define RESOLVE_ENUM_AVAILABLE 1

void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

inline std::string resolve_enum(const std::string& val_str) {
    static const std::unordered_map<std::string, std::string> enum_map = {
        {"E1_UNSPECIFIED", "0"},
        {"M3::E1_UNSPECIFIED", "0"},
        {"E1_CONST_1", "99"},
        {"M3::E1_CONST_1", "8"},
        {"E1_CONST_2", "37"},
        {"M3::E1_CONST_2", "108"},
        {"E1_CONST_3", "72"},
        {"M3::E1_CONST_3", "110"},
        {"E1_CONST_4", "10"},
        {"M3::E1_CONST_4", "16"},
        {"E1_CONST_5", "76"},
        {"M3::E1_CONST_5", "123"},
        {"M17::E1_UNSPECIFIED", "0"},
        {"M17::E1_CONST_1", "96"},
        {"M17::E1_CONST_2", "12"},
        {"M17::E1_CONST_3", "46"},
        {"M17::E1_CONST_4", "85"},
        {"M17::E1_CONST_5", "4662"},
        {"M17::M18::E1_UNSPECIFIED", "0"},
        {"M18::E1_UNSPECIFIED", "0"},
        {"M17::M18::E1_CONST_1", "99"},
        {"M18::E1_CONST_1", "99"},
        {"M17::M18::E1_CONST_2", "37"},
        {"M18::E1_CONST_2", "37"},
        {"M17::M18::E1_CONST_3", "72"},
        {"M18::E1_CONST_3", "72"},
        {"M17::M18::E1_CONST_4", "10"},
        {"M18::E1_CONST_4", "10"},
        {"M17::M18::E1_CONST_5", "76"},
        {"M18::E1_CONST_5", "76"},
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
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f1), FPGA_Friendly_M2::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f2), FPGA_Friendly_M2::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f3), FPGA_Friendly_M2::header_for_f3, FT_STRING, 1, prefix + "f3"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f1), FPGA_Friendly_M14::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f1), FPGA_Friendly_M26::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f2), FPGA_Friendly_M26::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f1), FPGA_Friendly_M25::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f2), FPGA_Friendly_M25::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f3), FPGA_Friendly_M25::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f4), FPGA_Friendly_M25::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f5), FPGA_Friendly_M25::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f6), FPGA_Friendly_M25::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f7), FPGA_Friendly_M25::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f8), FPGA_Friendly_M25::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f9), FPGA_Friendly_M25::header_for_f9, FT_FIXED32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f10), FPGA_Friendly_M25::header_for_f10, FT_DOUBLE, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f11), FPGA_Friendly_M25::header_for_f11, FT_BOOL, 1, prefix + "f11"});
    table.push_back({0, FPGA_Friendly_M25::header_start_f12, FT_SUBMSG_START, 1, prefix + "f12"});
    build_table_M26(table, base_offset + OFFSET_OF(RawData_M25, f12), prefix + "f12.");
    table.push_back({0, FPGA_Friendly_M25::header_end_f12, FT_SUBMSG_END, 1, prefix + "f12"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f1), FPGA_Friendly_M22::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f2), FPGA_Friendly_M22::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f3), FPGA_Friendly_M22::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f4), FPGA_Friendly_M22::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f5), FPGA_Friendly_M22::header_for_f5, FT_UINT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f6), FPGA_Friendly_M22::header_for_f6, FT_BOOL, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f7), FPGA_Friendly_M22::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f8), FPGA_Friendly_M22::header_for_f8, FT_FIXED64, 1, prefix + "f8"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M21::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M22(table, base_offset + OFFSET_OF(RawData_M21, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M21::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f2), FPGA_Friendly_M21::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f3), FPGA_Friendly_M21::header_for_f3, FT_STRING, 1, prefix + "f3"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, f1), FPGA_Friendly_M20::header_for_f1, FT_STRING, 1, prefix + "f1"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f1), FPGA_Friendly_M19::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f2), FPGA_Friendly_M19::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f3), FPGA_Friendly_M19::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f4), FPGA_Friendly_M19::header_for_f4, FT_BOOL, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f5), FPGA_Friendly_M19::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M19::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M20(table, base_offset + OFFSET_OF(RawData_M19, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M19::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f7), FPGA_Friendly_M19::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f8), FPGA_Friendly_M19::header_for_f8, FT_UINT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f9), FPGA_Friendly_M19::header_for_f9, FT_FIXED64, 1, prefix + "f9"});
    table.push_back({0, FPGA_Friendly_M19::header_start_f10, FT_SUBMSG_START, 1, prefix + "f10"});
    build_table_M21(table, base_offset + OFFSET_OF(RawData_M19, f10), prefix + "f10.");
    table.push_back({0, FPGA_Friendly_M19::header_end_f10, FT_SUBMSG_END, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f11), FPGA_Friendly_M19::header_for_f11, FT_FLOAT, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f12), FPGA_Friendly_M19::header_for_f12, FT_FLOAT, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f13), FPGA_Friendly_M19::header_for_f13, FT_STRING, 1, prefix + "f13"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f14), FPGA_Friendly_M19::header_for_f14, FT_INT32, 1, prefix + "f14"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f1), FPGA_Friendly_M24::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f2), FPGA_Friendly_M24::header_for_f2, FT_UINT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f3), FPGA_Friendly_M24::header_for_f3, FT_UINT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f4), FPGA_Friendly_M24::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f5), FPGA_Friendly_M24::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f1), FPGA_Friendly_M11::header_for_f1, FT_FIXED32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f2), FPGA_Friendly_M11::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f3), FPGA_Friendly_M11::header_for_f3, FT_FLOAT, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f4), FPGA_Friendly_M11::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f5), FPGA_Friendly_M11::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f6), FPGA_Friendly_M11::header_for_f6, FT_FLOAT, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f7), FPGA_Friendly_M11::header_for_f7, FT_BOOL, 1, prefix + "f7"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M10::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M11(table, base_offset + OFFSET_OF(RawData_M10, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M10::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f2), FPGA_Friendly_M10::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f1), FPGA_Friendly_M13::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M13::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M14(table, base_offset + OFFSET_OF(RawData_M13, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M13::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f3), FPGA_Friendly_M13::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f4), FPGA_Friendly_M13::header_for_f4, FT_BYTES, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f5), FPGA_Friendly_M13::header_for_f5, FT_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f6), FPGA_Friendly_M13::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f7), FPGA_Friendly_M13::header_for_f7, FT_BOOL, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f8), FPGA_Friendly_M13::header_for_f8, FT_FIXED64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f9), FPGA_Friendly_M13::header_for_f9, FT_INT32, 1, prefix + "f9"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f1), FPGA_Friendly_M4::header_for_f1, FT_FLOAT, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f2), FPGA_Friendly_M4::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f1), FPGA_Friendly_M8::header_for_f1, FT_BOOL, 1, prefix + "f1"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M7::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M8(table, base_offset + OFFSET_OF(RawData_M7, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M7::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f2), FPGA_Friendly_M7::header_for_f2, FT_BYTES, 1, prefix + "f2"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f1), FPGA_Friendly_M6::header_for_f1, FT_INT32, 1, prefix + "f1"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f1), FPGA_Friendly_M5::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f2), FPGA_Friendly_M5::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f3), FPGA_Friendly_M5::header_for_f3, FT_FLOAT, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f4), FPGA_Friendly_M5::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f5), FPGA_Friendly_M5::header_for_f5, FT_BOOL, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f6), FPGA_Friendly_M5::header_for_f6, FT_FIXED64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f7), FPGA_Friendly_M5::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f8), FPGA_Friendly_M5::header_for_f8, FT_INT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f9), FPGA_Friendly_M5::header_for_f9, FT_INT64, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f10), FPGA_Friendly_M5::header_for_f10, FT_FLOAT, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f11), FPGA_Friendly_M5::header_for_f11, FT_BOOL, 1, prefix + "f11"});
    table.push_back({0, FPGA_Friendly_M5::header_start_f12, FT_SUBMSG_START, 1, prefix + "f12"});
    build_table_M6(table, base_offset + OFFSET_OF(RawData_M5, f12), prefix + "f12.");
    table.push_back({0, FPGA_Friendly_M5::header_end_f12, FT_SUBMSG_END, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f13), FPGA_Friendly_M5::header_for_f13, FT_INT32, 1, prefix + "f13"});
    table.push_back({0, FPGA_Friendly_M5::header_start_f14, FT_SUBMSG_START, 1, prefix + "f14"});
    build_table_M7(table, base_offset + OFFSET_OF(RawData_M5, f14), prefix + "f14.");
    table.push_back({0, FPGA_Friendly_M5::header_end_f14, FT_SUBMSG_END, 1, prefix + "f14"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f1), FPGA_Friendly_M18::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f2), FPGA_Friendly_M18::header_for_f2, FT_FIXED32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f3), FPGA_Friendly_M18::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f4), FPGA_Friendly_M18::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f5), FPGA_Friendly_M18::header_for_f5, FT_INT32, 1, prefix + "f5"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f1), FPGA_Friendly_M17::header_for_f1, FT_UINT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f2), FPGA_Friendly_M17::header_for_f2, FT_FLOAT, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f3), FPGA_Friendly_M17::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f4), FPGA_Friendly_M17::header_for_f4, FT_REPEATED_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f5), FPGA_Friendly_M17::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f6), FPGA_Friendly_M17::header_for_f6, FT_BOOL, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f7), FPGA_Friendly_M17::header_for_f7, FT_BYTES, 1, prefix + "f7"});
    table.push_back({0, FPGA_Friendly_M17::header_start_f8, FT_SUBMSG_START, 1, prefix + "f8"});
    build_table_M18(table, base_offset + OFFSET_OF(RawData_M17, f8), prefix + "f8.");
    table.push_back({0, FPGA_Friendly_M17::header_end_f8, FT_SUBMSG_END, 1, prefix + "f8"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f1), FPGA_Friendly_M1::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M2(table, base_offset + OFFSET_OF(RawData_M1, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f3), FPGA_Friendly_M1::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f4), FPGA_Friendly_M1::header_for_f4, FT_FLOAT, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f5), FPGA_Friendly_M1::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f6), FPGA_Friendly_M1::header_for_f6, FT_UINT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f7), FPGA_Friendly_M1::header_for_f7, FT_INT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f8), FPGA_Friendly_M1::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f9), FPGA_Friendly_M1::header_for_f9, FT_INT64, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f10), FPGA_Friendly_M1::header_for_f10, FT_BOOL, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f11), FPGA_Friendly_M1::header_for_f11, FT_INT64, 1, prefix + "f11"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f1), FPGA_Friendly_M12::header_packed_start_f1, FT_INT32_PACKED, 0, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f2), FPGA_Friendly_M12::header_packed_start_f2, FT_INT32_PACKED, 0, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f3), FPGA_Friendly_M12::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f4), FPGA_Friendly_M12::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f5), FPGA_Friendly_M12::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f6), FPGA_Friendly_M12::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f7), FPGA_Friendly_M12::header_for_f7, FT_BOOL, 1, prefix + "f7"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M23::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M24(table, base_offset + OFFSET_OF(RawData_M23, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M23::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f2), FPGA_Friendly_M23::header_for_f2, FT_DOUBLE, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f3), FPGA_Friendly_M23::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f4), FPGA_Friendly_M23::header_for_f4, FT_BOOL, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f5), FPGA_Friendly_M23::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f6), FPGA_Friendly_M23::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f7), FPGA_Friendly_M23::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f8), FPGA_Friendly_M23::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f9), FPGA_Friendly_M23::header_for_f9, FT_FLOAT, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f10), FPGA_Friendly_M23::header_for_f10, FT_INT32, 1, prefix + "f10"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f1), FPGA_Friendly_M3::header_for_f1, FT_UINT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f2), FPGA_Friendly_M3::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f3), FPGA_Friendly_M3::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f4), FPGA_Friendly_M3::header_for_f4, FT_FLOAT, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f5), FPGA_Friendly_M3::header_for_f5, FT_FLOAT, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f6), FPGA_Friendly_M3::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f7), FPGA_Friendly_M3::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f8), FPGA_Friendly_M3::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M3::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M4(table, base_offset + OFFSET_OF(RawData_M3, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M3::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f10), FPGA_Friendly_M3::header_for_f10, FT_FLOAT, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f11), FPGA_Friendly_M3::header_for_f11, FT_STRING, 1, prefix + "f11"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f1), FPGA_Friendly_M9::header_packed_start_f1, FT_UINT32_PACKED, 0, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M9::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M10(table, base_offset + OFFSET_OF(RawData_M9, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M9::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f3), FPGA_Friendly_M9::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f4), FPGA_Friendly_M9::header_for_f4, FT_FLOAT, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M9::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M12(table, base_offset + OFFSET_OF(RawData_M9, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M9::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f6), FPGA_Friendly_M9::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f7), FPGA_Friendly_M9::header_for_f7, FT_BYTES, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f8), FPGA_Friendly_M9::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f9), FPGA_Friendly_M9::header_for_f9, FT_FLOAT, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f10), FPGA_Friendly_M9::header_for_f10, FT_BOOL, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f11), FPGA_Friendly_M9::header_for_f11, FT_FLOAT, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f12), FPGA_Friendly_M9::header_for_f12, FT_INT64, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f13), FPGA_Friendly_M9::header_for_f13, FT_FLOAT, 1, prefix + "f13"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f14), FPGA_Friendly_M9::header_for_f14, FT_INT64, 1, prefix + "f14"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f1), FPGA_Friendly_M15::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M15::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M16(table, base_offset + OFFSET_OF(RawData_M15, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M15::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f3), FPGA_Friendly_M15::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f4), FPGA_Friendly_M15::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f5), FPGA_Friendly_M15::header_for_f5, FT_UINT32, 1, prefix + "f5"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

