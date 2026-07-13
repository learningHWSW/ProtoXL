
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"
// Signal to runtime_inc_parser.h that resolve_enum() is available here
#define RESOLVE_ENUM_AVAILABLE 1

void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M42(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M41(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M40(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M34(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M33(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M46(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M45(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M44(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M39(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M43(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M38(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M37(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M36(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M35(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

inline std::string resolve_enum(const std::string& val_str) {
    static const std::unordered_map<std::string, std::string> enum_map = {
        {"E1_UNSPECIFIED", "0"},
        {"M1::M2::E1_UNSPECIFIED", "0"},
        {"M2::E1_UNSPECIFIED", "0"},
        {"E1_CONST_1", "103"},
        {"M1::M2::E1_CONST_1", "73"},
        {"M2::E1_CONST_1", "73"},
        {"E1_CONST_2", "14"},
        {"M1::M2::E1_CONST_2", "9"},
        {"M2::E1_CONST_2", "9"},
        {"E1_CONST_3", "113"},
        {"M1::M2::E1_CONST_3", "110"},
        {"M2::E1_CONST_3", "110"},
        {"E1_CONST_4", "116"},
        {"M1::M2::E1_CONST_4", "51"},
        {"M2::E1_CONST_4", "51"},
        {"E1_CONST_5", "26"},
        {"M1::M2::E1_CONST_5", "21"},
        {"M2::E1_CONST_5", "21"},
        {"M1::M2::M3::E1_UNSPECIFIED", "0"},
        {"M2::M3::E1_UNSPECIFIED", "0"},
        {"M3::E1_UNSPECIFIED", "0"},
        {"M1::M2::M3::E1_CONST_1", "67"},
        {"M2::M3::E1_CONST_1", "67"},
        {"M3::E1_CONST_1", "67"},
        {"M1::M2::M3::E1_CONST_2", "74"},
        {"M2::M3::E1_CONST_2", "74"},
        {"M3::E1_CONST_2", "74"},
        {"M1::M2::M3::E1_CONST_3", "78"},
        {"M2::M3::E1_CONST_3", "78"},
        {"M3::E1_CONST_3", "78"},
        {"M1::M2::M3::E1_CONST_4", "16"},
        {"M2::M3::E1_CONST_4", "16"},
        {"M3::E1_CONST_4", "16"},
        {"M1::M2::M3::E1_CONST_5", "26"},
        {"M2::M3::E1_CONST_5", "26"},
        {"M3::E1_CONST_5", "26"},
        {"M6::M7::E1_UNSPECIFIED", "0"},
        {"M7::E1_UNSPECIFIED", "0"},
        {"M6::M7::E1_CONST_1", "33"},
        {"M7::E1_CONST_1", "33"},
        {"M6::M7::E1_CONST_2", "67"},
        {"M7::E1_CONST_2", "67"},
        {"M6::M7::E1_CONST_3", "39"},
        {"M7::E1_CONST_3", "39"},
        {"M6::M7::E1_CONST_4", "115"},
        {"M7::E1_CONST_4", "115"},
        {"M6::M7::E1_CONST_5", "60"},
        {"M7::E1_CONST_5", "60"},
        {"M11::M12::M13::M14::E1_UNSPECIFIED", "0"},
        {"M12::M13::M14::E1_UNSPECIFIED", "0"},
        {"M13::M14::E1_UNSPECIFIED", "0"},
        {"M14::E1_UNSPECIFIED", "0"},
        {"M11::M12::M13::M14::E1_CONST_1", "5"},
        {"M12::M13::M14::E1_CONST_1", "5"},
        {"M13::M14::E1_CONST_1", "5"},
        {"M14::E1_CONST_1", "5"},
        {"M11::M12::M13::M14::E1_CONST_2", "75"},
        {"M12::M13::M14::E1_CONST_2", "75"},
        {"M13::M14::E1_CONST_2", "75"},
        {"M14::E1_CONST_2", "75"},
        {"M11::M12::M13::M14::E1_CONST_3", "110"},
        {"M12::M13::M14::E1_CONST_3", "110"},
        {"M13::M14::E1_CONST_3", "110"},
        {"M14::E1_CONST_3", "110"},
        {"M11::M12::M13::M14::E1_CONST_4", "88"},
        {"M12::M13::M14::E1_CONST_4", "88"},
        {"M13::M14::E1_CONST_4", "88"},
        {"M14::E1_CONST_4", "88"},
        {"M11::M12::M13::M14::E1_CONST_5", "60"},
        {"M12::M13::M14::E1_CONST_5", "60"},
        {"M13::M14::E1_CONST_5", "60"},
        {"M14::E1_CONST_5", "60"},
        {"M25::M26::M27::E1_UNSPECIFIED", "0"},
        {"M26::M27::E1_UNSPECIFIED", "0"},
        {"M27::E1_UNSPECIFIED", "0"},
        {"M25::M26::M27::E1_CONST_1", "100"},
        {"M26::M27::E1_CONST_1", "100"},
        {"M27::E1_CONST_1", "100"},
        {"M25::M26::M27::E1_CONST_2", "4"},
        {"M26::M27::E1_CONST_2", "4"},
        {"M27::E1_CONST_2", "4"},
        {"M25::M26::M27::E1_CONST_3", "36"},
        {"M26::M27::E1_CONST_3", "36"},
        {"M27::E1_CONST_3", "36"},
        {"M25::M26::M27::E1_CONST_4", "79"},
        {"M26::M27::E1_CONST_4", "79"},
        {"M27::E1_CONST_4", "79"},
        {"M25::M26::M27::E1_CONST_5", "83"},
        {"M26::M27::E1_CONST_5", "83"},
        {"M27::E1_CONST_5", "83"},
        {"M30::M31::M32::E1_UNSPECIFIED", "0"},
        {"M31::M32::E1_UNSPECIFIED", "0"},
        {"M32::E1_UNSPECIFIED", "0"},
        {"M30::M31::M32::E1_CONST_1", "74"},
        {"M31::M32::E1_CONST_1", "74"},
        {"M32::E1_CONST_1", "74"},
        {"M30::M31::M32::E1_CONST_2", "50"},
        {"M31::M32::E1_CONST_2", "50"},
        {"M32::E1_CONST_2", "50"},
        {"M30::M31::M32::E1_CONST_3", "21"},
        {"M31::M32::E1_CONST_3", "21"},
        {"M32::E1_CONST_3", "21"},
        {"M30::M31::M32::E1_CONST_4", "55"},
        {"M31::M32::E1_CONST_4", "55"},
        {"M32::E1_CONST_4", "55"},
        {"M30::M31::M32::E1_CONST_5", "56"},
        {"M31::M32::E1_CONST_5", "56"},
        {"M32::E1_CONST_5", "56"},
        {"M39::E1_UNSPECIFIED", "0"},
        {"M39::E1_CONST_1", "65"},
        {"M39::E1_CONST_2", "21"},
        {"M39::E1_CONST_3", "24"},
        {"M39::E1_CONST_4", "122"},
        {"M39::E1_CONST_5", "63"},
        {"M43::E1_UNSPECIFIED", "0"},
        {"M43::E1_CONST_1", "103"},
        {"M43::E1_CONST_2", "14"},
        {"M43::E1_CONST_3", "113"},
        {"M43::E1_CONST_4", "116"},
        {"M43::E1_CONST_5", "26"},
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
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f1), FPGA_Friendly_M16::header_for_f1, FT_BOOL, 1, prefix + "f1"});
}

inline void build_table_M42(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f1), FPGA_Friendly_M42::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f2), FPGA_Friendly_M42::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f3), FPGA_Friendly_M42::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M41(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f1), FPGA_Friendly_M41::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f2), FPGA_Friendly_M41::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f3), FPGA_Friendly_M41::header_for_f3, FT_FIXED32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f4), FPGA_Friendly_M41::header_for_f4, FT_BOOL, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f5), FPGA_Friendly_M41::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f6), FPGA_Friendly_M41::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M41::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M42(table, base_offset + OFFSET_OF(RawData_M41, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M41::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f8), FPGA_Friendly_M41::header_for_f8, FT_BOOL, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f9), FPGA_Friendly_M41::header_for_f9, FT_INT32, 1, prefix + "f9"});
}

inline void build_table_M40(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M40::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M41(table, base_offset + OFFSET_OF(RawData_M40, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M40::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f2), FPGA_Friendly_M40::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f3), FPGA_Friendly_M40::header_for_f3, FT_BOOL, 1, prefix + "f3"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f1), FPGA_Friendly_M15::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f2), FPGA_Friendly_M15::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f3), FPGA_Friendly_M15::header_for_f3, FT_INT64, 1, prefix + "f3"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, f1), FPGA_Friendly_M20::header_for_f1, FT_UINT64, 1, prefix + "f1"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f1), FPGA_Friendly_M19::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M19::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M20(table, base_offset + OFFSET_OF(RawData_M19, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M19::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f3), FPGA_Friendly_M19::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f4), FPGA_Friendly_M19::header_for_f4, FT_INT32, 1, prefix + "f4"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f1), FPGA_Friendly_M18::header_for_f1, FT_DOUBLE, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M18::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M19(table, base_offset + OFFSET_OF(RawData_M18, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M18::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f3), FPGA_Friendly_M18::header_for_f3, FT_STRING, 1, prefix + "f3"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M17::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M18(table, base_offset + OFFSET_OF(RawData_M17, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M17::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f2), FPGA_Friendly_M17::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f3), FPGA_Friendly_M17::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f4), FPGA_Friendly_M17::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f5), FPGA_Friendly_M17::header_for_f5, FT_FIXED64, 1, prefix + "f5"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f1), FPGA_Friendly_M5::header_for_f1, FT_STRING, 1, prefix + "f1"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f1), FPGA_Friendly_M4::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f2), FPGA_Friendly_M4::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f3), FPGA_Friendly_M4::header_for_f3, FT_UINT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f4), FPGA_Friendly_M4::header_for_f4, FT_FIXED64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f5), FPGA_Friendly_M4::header_for_f5, FT_STRING, 1, prefix + "f5"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M3::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M4(table, base_offset + OFFSET_OF(RawData_M3, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M3::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f2), FPGA_Friendly_M3::header_for_f2, FT_INT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f3), FPGA_Friendly_M3::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f4), FPGA_Friendly_M3::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f5), FPGA_Friendly_M3::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f6), FPGA_Friendly_M3::header_for_f6, FT_BOOL, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f7), FPGA_Friendly_M3::header_for_f7, FT_BOOL, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f8), FPGA_Friendly_M3::header_for_f8, FT_BOOL, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f9), FPGA_Friendly_M3::header_for_f9, FT_BOOL, 1, prefix + "f9"});
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f1), FPGA_Friendly_M2::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f2), FPGA_Friendly_M2::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f3), FPGA_Friendly_M2::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f4), FPGA_Friendly_M2::header_for_f4, FT_DOUBLE, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f5), FPGA_Friendly_M2::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f6), FPGA_Friendly_M2::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M2::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M3(table, base_offset + OFFSET_OF(RawData_M2, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M2::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f8), FPGA_Friendly_M2::header_for_f8, FT_STRING, 1, prefix + "f8"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f1), FPGA_Friendly_M1::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f2), FPGA_Friendly_M1::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f3), FPGA_Friendly_M1::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f4), FPGA_Friendly_M1::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M2(table, base_offset + OFFSET_OF(RawData_M1, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f6), FPGA_Friendly_M1::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f7), FPGA_Friendly_M1::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f8), FPGA_Friendly_M1::header_for_f8, FT_STRING, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f9), FPGA_Friendly_M1::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f10, FT_SUBMSG_START, 1, prefix + "f10"});
    build_table_M5(table, base_offset + OFFSET_OF(RawData_M1, f10), prefix + "f10.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f10, FT_SUBMSG_END, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f11), FPGA_Friendly_M1::header_for_f11, FT_STRING, 1, prefix + "f11"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f1), FPGA_Friendly_M29::header_for_f1, FT_STRING, 1, prefix + "f1"});
}

inline void build_table_M34(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f1), FPGA_Friendly_M34::header_for_f1, FT_INT64, 1, prefix + "f1"});
}

inline void build_table_M33(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f1), FPGA_Friendly_M33::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f2), FPGA_Friendly_M33::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f3), FPGA_Friendly_M33::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f4), FPGA_Friendly_M33::header_for_f4, FT_STRING, 1, prefix + "f4"});
}

inline void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f1), FPGA_Friendly_M32::header_for_f1, FT_UINT64, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M32::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M33(table, base_offset + OFFSET_OF(RawData_M32, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M32::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f3), FPGA_Friendly_M32::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f4), FPGA_Friendly_M32::header_for_f4, FT_FIXED64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f5), FPGA_Friendly_M32::header_for_f5, FT_BOOL, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f6), FPGA_Friendly_M32::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M32::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M34(table, base_offset + OFFSET_OF(RawData_M32, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M32::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f8), FPGA_Friendly_M32::header_for_f8, FT_INT32, 1, prefix + "f8"});
}

inline void build_table_M46(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f1), FPGA_Friendly_M46::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f2), FPGA_Friendly_M46::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f3), FPGA_Friendly_M46::header_for_f3, FT_INT32, 1, prefix + "f3"});
}

inline void build_table_M45(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M45, f1), FPGA_Friendly_M45::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M45::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M46(table, base_offset + OFFSET_OF(RawData_M45, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M45::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M44(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f1), FPGA_Friendly_M44::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f2), FPGA_Friendly_M44::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f3), FPGA_Friendly_M44::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M44::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M45(table, base_offset + OFFSET_OF(RawData_M44, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M44::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
}

inline void build_table_M39(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f1), FPGA_Friendly_M39::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f2), FPGA_Friendly_M39::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f3), FPGA_Friendly_M39::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f4), FPGA_Friendly_M39::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f5), FPGA_Friendly_M39::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f6), FPGA_Friendly_M39::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f7), FPGA_Friendly_M39::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f8), FPGA_Friendly_M39::header_for_f8, FT_BYTES, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M39::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M40(table, base_offset + OFFSET_OF(RawData_M39, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M39::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f10), FPGA_Friendly_M39::header_for_f10, FT_DOUBLE, 1, prefix + "f10"});
}

inline void build_table_M43(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f1), FPGA_Friendly_M43::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f2), FPGA_Friendly_M43::header_for_f2, FT_DOUBLE, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f3), FPGA_Friendly_M43::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M43::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M44(table, base_offset + OFFSET_OF(RawData_M43, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M43::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f5), FPGA_Friendly_M43::header_for_f5, FT_FIXED64, 1, prefix + "f5"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f1), FPGA_Friendly_M24::header_for_f1, FT_FIXED32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f2), FPGA_Friendly_M24::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f3), FPGA_Friendly_M24::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f4), FPGA_Friendly_M24::header_for_f4, FT_INT32, 1, prefix + "f4"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f1), FPGA_Friendly_M23::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M23::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M24(table, base_offset + OFFSET_OF(RawData_M23, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M23::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f3), FPGA_Friendly_M23::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f4), FPGA_Friendly_M23::header_for_f4, FT_BOOL, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f5), FPGA_Friendly_M23::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f6), FPGA_Friendly_M23::header_for_f6, FT_FIXED32, 1, prefix + "f6"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f1), FPGA_Friendly_M22::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M22::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M23(table, base_offset + OFFSET_OF(RawData_M22, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M22::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f3), FPGA_Friendly_M22::header_for_f3, FT_UINT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f4), FPGA_Friendly_M22::header_for_f4, FT_DOUBLE, 1, prefix + "f4"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f1), FPGA_Friendly_M21::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f2), FPGA_Friendly_M21::header_for_f2, FT_UINT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f3), FPGA_Friendly_M21::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M21::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M22(table, base_offset + OFFSET_OF(RawData_M21, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M21::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f5), FPGA_Friendly_M21::header_for_f5, FT_BOOL, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f6), FPGA_Friendly_M21::header_for_f6, FT_BYTES, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f7), FPGA_Friendly_M21::header_for_f7, FT_UINT64, 1, prefix + "f7"});
}

inline void build_table_M38(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f1), FPGA_Friendly_M38::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f2), FPGA_Friendly_M38::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f1), FPGA_Friendly_M14::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f2), FPGA_Friendly_M14::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f3), FPGA_Friendly_M14::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f4), FPGA_Friendly_M14::header_for_f4, FT_FIXED32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f5), FPGA_Friendly_M14::header_for_f5, FT_INT32, 1, prefix + "f5"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f1), FPGA_Friendly_M13::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M13::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M14(table, base_offset + OFFSET_OF(RawData_M13, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M13::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f1), FPGA_Friendly_M12::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f2), FPGA_Friendly_M12::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f3), FPGA_Friendly_M12::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M12::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M13(table, base_offset + OFFSET_OF(RawData_M12, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M12::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M12::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M15(table, base_offset + OFFSET_OF(RawData_M12, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M12::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M11::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M12(table, base_offset + OFFSET_OF(RawData_M11, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M11::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f2), FPGA_Friendly_M11::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f3), FPGA_Friendly_M11::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M11::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M16(table, base_offset + OFFSET_OF(RawData_M11, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M11::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f5), FPGA_Friendly_M11::header_for_f5, FT_INT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f6), FPGA_Friendly_M11::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f7), FPGA_Friendly_M11::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f8), FPGA_Friendly_M11::header_for_f8, FT_FIXED64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f9), FPGA_Friendly_M11::header_for_f9, FT_BOOL, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f10), FPGA_Friendly_M11::header_for_f10, FT_BOOL, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f11), FPGA_Friendly_M11::header_for_f11, FT_INT32, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f12), FPGA_Friendly_M11::header_for_f12, FT_INT64, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f13), FPGA_Friendly_M11::header_for_f13, FT_FIXED64, 1, prefix + "f13"});
}

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f1), FPGA_Friendly_M28::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f2), FPGA_Friendly_M28::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f3), FPGA_Friendly_M28::header_for_f3, FT_BOOL, 1, prefix + "f3"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, f1), FPGA_Friendly_M27::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, f2), FPGA_Friendly_M27::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, f3), FPGA_Friendly_M27::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, f4), FPGA_Friendly_M27::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M27::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M28(table, base_offset + OFFSET_OF(RawData_M27, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M27::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f1), FPGA_Friendly_M10::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f2), FPGA_Friendly_M10::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f3), FPGA_Friendly_M10::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f1), FPGA_Friendly_M9::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f2), FPGA_Friendly_M9::header_for_f2, FT_BYTES, 1, prefix + "f2"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f1), FPGA_Friendly_M8::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M8::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M9(table, base_offset + OFFSET_OF(RawData_M8, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M8::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M7::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M8(table, base_offset + OFFSET_OF(RawData_M7, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M7::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f2), FPGA_Friendly_M7::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f3), FPGA_Friendly_M7::header_for_f3, FT_DOUBLE, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f4), FPGA_Friendly_M7::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f5), FPGA_Friendly_M7::header_for_f5, FT_UINT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f6), FPGA_Friendly_M7::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f7), FPGA_Friendly_M7::header_for_f7, FT_BOOL, 1, prefix + "f7"});
    table.push_back({0, FPGA_Friendly_M7::header_start_f8, FT_SUBMSG_START, 1, prefix + "f8"});
    build_table_M10(table, base_offset + OFFSET_OF(RawData_M7, f8), prefix + "f8.");
    table.push_back({0, FPGA_Friendly_M7::header_end_f8, FT_SUBMSG_END, 1, prefix + "f8"});
}

inline void build_table_M37(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M37, f1), FPGA_Friendly_M37::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M37, f2), FPGA_Friendly_M37::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M37::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M38(table, base_offset + OFFSET_OF(RawData_M37, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M37::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
}

inline void build_table_M36(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f1), FPGA_Friendly_M36::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f2), FPGA_Friendly_M36::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M36::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M37(table, base_offset + OFFSET_OF(RawData_M36, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M36::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
}

inline void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f1), FPGA_Friendly_M31::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f2), FPGA_Friendly_M31::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f3), FPGA_Friendly_M31::header_for_f3, FT_DOUBLE, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f4), FPGA_Friendly_M31::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M31::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M32(table, base_offset + OFFSET_OF(RawData_M31, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M31::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f6), FPGA_Friendly_M31::header_for_f6, FT_BOOL, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f7), FPGA_Friendly_M31::header_for_f7, FT_FIXED64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f8), FPGA_Friendly_M31::header_for_f8, FT_INT32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f9), FPGA_Friendly_M31::header_for_f9, FT_FIXED32, 1, prefix + "f9"});
}

inline void build_table_M35(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f1), FPGA_Friendly_M35::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f2), FPGA_Friendly_M35::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f3), FPGA_Friendly_M35::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({0, FPGA_Friendly_M35::header_start_f4, FT_SUBMSG_START, 1, prefix + "f4"});
    build_table_M36(table, base_offset + OFFSET_OF(RawData_M35, f4), prefix + "f4.");
    table.push_back({0, FPGA_Friendly_M35::header_end_f4, FT_SUBMSG_END, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f5), FPGA_Friendly_M35::header_for_f5, FT_DOUBLE, 1, prefix + "f5"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f1), FPGA_Friendly_M26::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M26::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M27(table, base_offset + OFFSET_OF(RawData_M26, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M26::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f1), FPGA_Friendly_M25::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M25::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M26(table, base_offset + OFFSET_OF(RawData_M25, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M25::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f3), FPGA_Friendly_M25::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f4), FPGA_Friendly_M25::header_for_f4, FT_UINT64, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M25::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M29(table, base_offset + OFFSET_OF(RawData_M25, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M25::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f6), FPGA_Friendly_M25::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f7), FPGA_Friendly_M25::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f8), FPGA_Friendly_M25::header_for_f8, FT_UINT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f9), FPGA_Friendly_M25::header_for_f9, FT_DOUBLE, 1, prefix + "f9"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f1), FPGA_Friendly_M6::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f2), FPGA_Friendly_M6::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f3), FPGA_Friendly_M6::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f4), FPGA_Friendly_M6::header_for_f4, FT_FIXED64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f5), FPGA_Friendly_M6::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f6), FPGA_Friendly_M6::header_for_f6, FT_UINT64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f7), FPGA_Friendly_M6::header_for_f7, FT_UINT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f8), FPGA_Friendly_M6::header_for_f8, FT_BYTES, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M6::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M7(table, base_offset + OFFSET_OF(RawData_M6, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M6::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f10), FPGA_Friendly_M6::header_for_f10, FT_FIXED64, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f11), FPGA_Friendly_M6::header_for_f11, FT_INT32, 1, prefix + "f11"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f1), FPGA_Friendly_M30::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f2), FPGA_Friendly_M30::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f3), FPGA_Friendly_M30::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f4), FPGA_Friendly_M30::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f5), FPGA_Friendly_M30::header_for_f5, FT_FIXED64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f6), FPGA_Friendly_M30::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f7), FPGA_Friendly_M30::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f8), FPGA_Friendly_M30::header_for_f8, FT_FIXED32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f9), FPGA_Friendly_M30::header_for_f9, FT_STRING, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f10), FPGA_Friendly_M30::header_for_f10, FT_STRING, 1, prefix + "f10"});
    table.push_back({0, FPGA_Friendly_M30::header_start_f11, FT_SUBMSG_START, 1, prefix + "f11"});
    build_table_M31(table, base_offset + OFFSET_OF(RawData_M30, f11), prefix + "f11.");
    table.push_back({0, FPGA_Friendly_M30::header_end_f11, FT_SUBMSG_END, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f12), FPGA_Friendly_M30::header_for_f12, FT_FIXED64, 1, prefix + "f12"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M42>(std::vector<FieldEntry>& table) {
    build_table_M42(table, 0, "");
}

template <> inline void build_table_generic<RawData_M41>(std::vector<FieldEntry>& table) {
    build_table_M41(table, 0, "");
}

template <> inline void build_table_generic<RawData_M40>(std::vector<FieldEntry>& table) {
    build_table_M40(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
}

template <> inline void build_table_generic<RawData_M34>(std::vector<FieldEntry>& table) {
    build_table_M34(table, 0, "");
}

template <> inline void build_table_generic<RawData_M33>(std::vector<FieldEntry>& table) {
    build_table_M33(table, 0, "");
}

template <> inline void build_table_generic<RawData_M32>(std::vector<FieldEntry>& table) {
    build_table_M32(table, 0, "");
}

template <> inline void build_table_generic<RawData_M46>(std::vector<FieldEntry>& table) {
    build_table_M46(table, 0, "");
}

template <> inline void build_table_generic<RawData_M45>(std::vector<FieldEntry>& table) {
    build_table_M45(table, 0, "");
}

template <> inline void build_table_generic<RawData_M44>(std::vector<FieldEntry>& table) {
    build_table_M44(table, 0, "");
}

template <> inline void build_table_generic<RawData_M39>(std::vector<FieldEntry>& table) {
    build_table_M39(table, 0, "");
}

template <> inline void build_table_generic<RawData_M43>(std::vector<FieldEntry>& table) {
    build_table_M43(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M38>(std::vector<FieldEntry>& table) {
    build_table_M38(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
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

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M37>(std::vector<FieldEntry>& table) {
    build_table_M37(table, 0, "");
}

template <> inline void build_table_generic<RawData_M36>(std::vector<FieldEntry>& table) {
    build_table_M36(table, 0, "");
}

template <> inline void build_table_generic<RawData_M31>(std::vector<FieldEntry>& table) {
    build_table_M31(table, 0, "");
}

template <> inline void build_table_generic<RawData_M35>(std::vector<FieldEntry>& table) {
    build_table_M35(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

