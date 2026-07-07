
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"
// Signal to runtime_inc_parser.h that resolve_enum() is available here
#define RESOLVE_ENUM_AVAILABLE 1

void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M35(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M40(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M43(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M46(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M49(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M55(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M54(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M57(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M56(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M53(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M52(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M38(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M39(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M37(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M33(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M51(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M50(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M48(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M41(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M36(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M47(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M34(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M45(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M44(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M42(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

inline std::string resolve_enum(const std::string& val_str) {
    static const std::unordered_map<std::string, std::string> enum_map = {
        {"E1_UNSPECIFIED", "0"},
        {"M1::E1_UNSPECIFIED", "0"},
        {"E1_CONST_1", "37"},
        {"M1::E1_CONST_1", "10"},
        {"E1_CONST_2", "49"},
        {"M1::E1_CONST_2", "13"},
        {"E1_CONST_3", "88"},
        {"M1::E1_CONST_3", "26"},
        {"E1_CONST_4", "120"},
        {"M1::E1_CONST_4", "59"},
        {"E1_CONST_5", "125"},
        {"M1::E1_CONST_5", "28"},
        {"E2_UNSPECIFIED", "0"},
        {"M1::E2_UNSPECIFIED", "0"},
        {"E2_CONST_1", "9"},
        {"M1::E2_CONST_1", "9"},
        {"E2_CONST_2", "44"},
        {"M1::E2_CONST_2", "44"},
        {"E2_CONST_3", "110"},
        {"M1::E2_CONST_3", "110"},
        {"E2_CONST_4", "29"},
        {"M1::E2_CONST_4", "29"},
        {"E2_CONST_5", "95"},
        {"M1::E2_CONST_5", "95"},
        {"M21::E1_UNSPECIFIED", "0"},
        {"M21::E1_CONST_1", "68"},
        {"M21::E1_CONST_2", "43"},
        {"M21::E1_CONST_3", "78"},
        {"M21::E1_CONST_4", "79"},
        {"M21::E1_CONST_5", "56"},
        {"M25::M26::E1_UNSPECIFIED", "0"},
        {"M26::E1_UNSPECIFIED", "0"},
        {"M25::M26::E1_CONST_1", "65"},
        {"M26::E1_CONST_1", "65"},
        {"M25::M26::E1_CONST_2", "8"},
        {"M26::E1_CONST_2", "8"},
        {"M25::M26::E1_CONST_3", "78"},
        {"M26::E1_CONST_3", "78"},
        {"M25::M26::E1_CONST_4", "110"},
        {"M26::E1_CONST_4", "110"},
        {"M25::M26::E1_CONST_5", "87"},
        {"M26::E1_CONST_5", "87"},
        {"M25::M28::E1_UNSPECIFIED", "0"},
        {"M28::E1_UNSPECIFIED", "0"},
        {"M25::M28::E1_CONST_1", "37"},
        {"M28::E1_CONST_1", "37"},
        {"M25::M28::E1_CONST_2", "43"},
        {"M28::E1_CONST_2", "43"},
        {"M25::M28::E1_CONST_3", "76"},
        {"M28::E1_CONST_3", "76"},
        {"M25::M28::E1_CONST_4", "26"},
        {"M28::E1_CONST_4", "26"},
        {"M25::M28::E1_CONST_5", "91"},
        {"M28::E1_CONST_5", "91"},
        {"M25::E1_UNSPECIFIED", "0"},
        {"M25::E1_CONST_1", "74"},
        {"M25::E1_CONST_2", "79"},
        {"M25::E1_CONST_3", "18"},
        {"M25::E1_CONST_4", "116"},
        {"M25::E1_CONST_5", "55"},
        {"M36::M40::E1_UNSPECIFIED", "0"},
        {"M40::E1_UNSPECIFIED", "0"},
        {"M36::M40::E1_CONST_1", "67"},
        {"M40::E1_CONST_1", "67"},
        {"M36::M40::E1_CONST_2", "38"},
        {"M40::E1_CONST_2", "38"},
        {"M36::M40::E1_CONST_3", "10155"},
        {"M40::E1_CONST_3", "10155"},
        {"M36::M40::E1_CONST_4", "78"},
        {"M40::E1_CONST_4", "78"},
        {"M36::M40::E1_CONST_5", "15"},
        {"M40::E1_CONST_5", "15"},
        {"M42::M44::E1_UNSPECIFIED", "0"},
        {"M44::E1_UNSPECIFIED", "0"},
        {"M42::M44::E1_CONST_1", "37"},
        {"M44::E1_CONST_1", "37"},
        {"M42::M44::E1_CONST_2", "49"},
        {"M44::E1_CONST_2", "49"},
        {"M42::M44::E1_CONST_3", "88"},
        {"M44::E1_CONST_3", "88"},
        {"M42::M44::E1_CONST_4", "120"},
        {"M44::E1_CONST_4", "120"},
        {"M42::M44::E1_CONST_5", "125"},
        {"M44::E1_CONST_5", "125"},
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

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f1), FPGA_Friendly_M12::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, f2), FPGA_Friendly_M12::header_for_f2, FT_INT32, 1, prefix + "f2"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M11::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M12(table, base_offset + OFFSET_OF(RawData_M11, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M11::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, f2), FPGA_Friendly_M11::header_for_f2, FT_BYTES, 1, prefix + "f2"});
}

inline void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f1), FPGA_Friendly_M16::header_for_f1, FT_FIXED32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f2), FPGA_Friendly_M16::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f3), FPGA_Friendly_M16::header_for_f3, FT_REPEATED_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f4), FPGA_Friendly_M16::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f5), FPGA_Friendly_M16::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f6), FPGA_Friendly_M16::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, f7), FPGA_Friendly_M16::header_for_f7, FT_INT64, 1, prefix + "f7"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, f1), FPGA_Friendly_M6::header_for_f1, FT_INT64, 1, prefix + "f1"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f1), FPGA_Friendly_M22::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f2), FPGA_Friendly_M22::header_for_f2, FT_INT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f3), FPGA_Friendly_M22::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f4), FPGA_Friendly_M22::header_for_f4, FT_FIXED64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f5), FPGA_Friendly_M22::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f6), FPGA_Friendly_M22::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f7), FPGA_Friendly_M22::header_for_f7, FT_INT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f8), FPGA_Friendly_M22::header_for_f8, FT_REPEATED_STRING, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f9), FPGA_Friendly_M22::header_for_f9, FT_BYTES, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f10), FPGA_Friendly_M22::header_for_f10, FT_BYTES, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f11), FPGA_Friendly_M22::header_for_f11, FT_INT64, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, f12), FPGA_Friendly_M22::header_for_f12, FT_BYTES, 1, prefix + "f12"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, f1), FPGA_Friendly_M5::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M4::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M5(table, base_offset + OFFSET_OF(RawData_M4, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M4::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M4::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M6(table, base_offset + OFFSET_OF(RawData_M4, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M4::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, f3), FPGA_Friendly_M4::header_for_f3, FT_INT64, 1, prefix + "f3"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f1), FPGA_Friendly_M13::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f2), FPGA_Friendly_M13::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f3), FPGA_Friendly_M13::header_for_f3, FT_FIXED32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f4), FPGA_Friendly_M13::header_for_f4, FT_FIXED32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, f5), FPGA_Friendly_M13::header_for_f5, FT_BOOL, 1, prefix + "f5"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f1), FPGA_Friendly_M14::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f2), FPGA_Friendly_M14::header_for_f2, FT_DOUBLE, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f3), FPGA_Friendly_M14::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, f4), FPGA_Friendly_M14::header_for_f4, FT_INT64, 1, prefix + "f4"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f1), FPGA_Friendly_M10::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M10::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M11(table, base_offset + OFFSET_OF(RawData_M10, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M10::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M10::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M13(table, base_offset + OFFSET_OF(RawData_M10, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M10::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f4), FPGA_Friendly_M10::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M10::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M14(table, base_offset + OFFSET_OF(RawData_M10, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M10::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f6), FPGA_Friendly_M10::header_for_f6, FT_BYTES, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f7), FPGA_Friendly_M10::header_for_f7, FT_UINT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f8), FPGA_Friendly_M10::header_for_f8, FT_FIXED64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f9), FPGA_Friendly_M10::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, f10), FPGA_Friendly_M10::header_for_f10, FT_FIXED64, 1, prefix + "f10"});
}

inline void build_table_M35(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f1), FPGA_Friendly_M35::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f2), FPGA_Friendly_M35::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f3), FPGA_Friendly_M35::header_for_f3, FT_INT32, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f4), FPGA_Friendly_M35::header_for_f4, FT_REPEATED_BYTES, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f5), FPGA_Friendly_M35::header_for_f5, FT_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f6), FPGA_Friendly_M35::header_for_f6, FT_STRING, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f7), FPGA_Friendly_M35::header_for_f7, FT_STRING, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f8), FPGA_Friendly_M35::header_for_f8, FT_BYTES, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M35, f9), FPGA_Friendly_M35::header_for_f9, FT_BYTES, 1, prefix + "f9"});
}

inline void build_table_M40(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f1), FPGA_Friendly_M40::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f2), FPGA_Friendly_M40::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f3), FPGA_Friendly_M40::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f4), FPGA_Friendly_M40::header_for_f4, FT_FIXED32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f5), FPGA_Friendly_M40::header_for_f5, FT_UINT32, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f6), FPGA_Friendly_M40::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f7), FPGA_Friendly_M40::header_for_f7, FT_INT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M40, f8), FPGA_Friendly_M40::header_for_f8, FT_INT64, 1, prefix + "f8"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f1), FPGA_Friendly_M29::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f2), FPGA_Friendly_M29::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f3), FPGA_Friendly_M29::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f4), FPGA_Friendly_M29::header_for_f4, FT_BOOL, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f5), FPGA_Friendly_M29::header_for_f5, FT_BOOL, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f6), FPGA_Friendly_M29::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f7), FPGA_Friendly_M29::header_for_f7, FT_INT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, f8), FPGA_Friendly_M29::header_for_f8, FT_BOOL, 1, prefix + "f8"});
}

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f1), FPGA_Friendly_M28::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M28::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M29(table, base_offset + OFFSET_OF(RawData_M28, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M28::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f3), FPGA_Friendly_M28::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f4), FPGA_Friendly_M28::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f5), FPGA_Friendly_M28::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f6), FPGA_Friendly_M28::header_for_f6, FT_BYTES, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f7), FPGA_Friendly_M28::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f8), FPGA_Friendly_M28::header_for_f8, FT_FIXED32, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f9), FPGA_Friendly_M28::header_for_f9, FT_BYTES, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, f10), FPGA_Friendly_M28::header_for_f10, FT_BOOL, 1, prefix + "f10"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, f1), FPGA_Friendly_M27::header_for_f1, FT_BYTES, 1, prefix + "f1"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f1), FPGA_Friendly_M26::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, f2), FPGA_Friendly_M26::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M26::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M27(table, base_offset + OFFSET_OF(RawData_M26, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M26::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f1), FPGA_Friendly_M25::header_for_f1, FT_FIXED32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f2), FPGA_Friendly_M25::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f3), FPGA_Friendly_M25::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f4), FPGA_Friendly_M25::header_for_f4, FT_DOUBLE, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f5), FPGA_Friendly_M25::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M25::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M26(table, base_offset + OFFSET_OF(RawData_M25, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M25::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f7), FPGA_Friendly_M25::header_for_f7, FT_BOOL, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f8), FPGA_Friendly_M25::header_for_f8, FT_BYTES, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f9), FPGA_Friendly_M25::header_for_f9, FT_BYTES, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f10), FPGA_Friendly_M25::header_for_f10, FT_BYTES, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f11), FPGA_Friendly_M25::header_for_f11, FT_BOOL, 1, prefix + "f11"});
    table.push_back({0, FPGA_Friendly_M25::header_start_f12, FT_SUBMSG_START, 1, prefix + "f12"});
    build_table_M28(table, base_offset + OFFSET_OF(RawData_M25, f12), prefix + "f12.");
    table.push_back({0, FPGA_Friendly_M25::header_end_f12, FT_SUBMSG_END, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, f13), FPGA_Friendly_M25::header_for_f13, FT_INT32, 1, prefix + "f13"});
}

inline void build_table_M43(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f1), FPGA_Friendly_M43::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f2), FPGA_Friendly_M43::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f3), FPGA_Friendly_M43::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f4), FPGA_Friendly_M43::header_for_f4, FT_REPEATED_BYTES, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f5), FPGA_Friendly_M43::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f6), FPGA_Friendly_M43::header_for_f6, FT_FIXED64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f7), FPGA_Friendly_M43::header_for_f7, FT_FIXED64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f8), FPGA_Friendly_M43::header_for_f8, FT_BYTES, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f9), FPGA_Friendly_M43::header_for_f9, FT_INT64, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f10), FPGA_Friendly_M43::header_for_f10, FT_INT64, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M43, f11), FPGA_Friendly_M43::header_for_f11, FT_STRING, 1, prefix + "f11"});
}

inline void build_table_M46(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f1), FPGA_Friendly_M46::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f2), FPGA_Friendly_M46::header_for_f2, FT_INT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M46, f3), FPGA_Friendly_M46::header_for_f3, FT_INT64, 1, prefix + "f3"});
}

inline void build_table_M49(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M49, f1), FPGA_Friendly_M49::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f1), FPGA_Friendly_M7::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f2), FPGA_Friendly_M7::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f3), FPGA_Friendly_M7::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, f4), FPGA_Friendly_M7::header_for_f4, FT_BOOL, 1, prefix + "f4"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, f1), FPGA_Friendly_M3::header_for_f1, FT_INT64, 1, prefix + "f1"});
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f1), FPGA_Friendly_M2::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f2), FPGA_Friendly_M2::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f3), FPGA_Friendly_M2::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f4), FPGA_Friendly_M2::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f5), FPGA_Friendly_M2::header_for_f5, FT_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f6), FPGA_Friendly_M2::header_for_f6, FT_BYTES, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f7), FPGA_Friendly_M2::header_for_f7, FT_BYTES, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f8), FPGA_Friendly_M2::header_for_f8, FT_INT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f9), FPGA_Friendly_M2::header_for_f9, FT_BYTES, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, f10), FPGA_Friendly_M2::header_for_f10, FT_INT64, 1, prefix + "f10"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f1), FPGA_Friendly_M9::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f2), FPGA_Friendly_M9::header_for_f2, FT_BOOL, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f3), FPGA_Friendly_M9::header_for_f3, FT_REPEATED_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, f4), FPGA_Friendly_M9::header_for_f4, FT_BYTES, 1, prefix + "f4"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f1), FPGA_Friendly_M8::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M8::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M9(table, base_offset + OFFSET_OF(RawData_M8, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M8::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f3), FPGA_Friendly_M8::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, f4), FPGA_Friendly_M8::header_for_f4, FT_UINT64, 1, prefix + "f4"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M1::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M2(table, base_offset + OFFSET_OF(RawData_M1, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f2), FPGA_Friendly_M1::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f3), FPGA_Friendly_M1::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f4), FPGA_Friendly_M1::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f5), FPGA_Friendly_M1::header_for_f5, FT_FIXED64, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M3(table, base_offset + OFFSET_OF(RawData_M1, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f7), FPGA_Friendly_M1::header_for_f7, FT_INT64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f8), FPGA_Friendly_M1::header_for_f8, FT_FIXED64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f9), FPGA_Friendly_M1::header_for_f9, FT_FIXED32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f10), FPGA_Friendly_M1::header_for_f10, FT_BOOL, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f11), FPGA_Friendly_M1::header_for_f11, FT_FIXED64, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f12), FPGA_Friendly_M1::header_for_f12, FT_INT32, 1, prefix + "f12"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f13, FT_SUBMSG_START, 1, prefix + "f13"});
    build_table_M4(table, base_offset + OFFSET_OF(RawData_M1, f13), prefix + "f13.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f13, FT_SUBMSG_END, 1, prefix + "f13"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f14), FPGA_Friendly_M1::header_for_f14, FT_UINT64, 1, prefix + "f14"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, f15), FPGA_Friendly_M1::header_for_f15, FT_DOUBLE, 1, prefix + "f15"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f16, FT_SUBMSG_START, 1, prefix + "f16"});
    build_table_M7(table, base_offset + OFFSET_OF(RawData_M1, f16), prefix + "f16.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f16, FT_SUBMSG_END, 1, prefix + "f16"});
    table.push_back({0, FPGA_Friendly_M1::header_start_f17, FT_SUBMSG_START, 1, prefix + "f17"});
    build_table_M8(table, base_offset + OFFSET_OF(RawData_M1, f17), prefix + "f17.");
    table.push_back({0, FPGA_Friendly_M1::header_end_f17, FT_SUBMSG_END, 1, prefix + "f17"});
}

inline void build_table_M55(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M55, f1), FPGA_Friendly_M55::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
}

inline void build_table_M54(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f1), FPGA_Friendly_M54::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f2), FPGA_Friendly_M54::header_for_f2, FT_UINT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f3), FPGA_Friendly_M54::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f4), FPGA_Friendly_M54::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f5), FPGA_Friendly_M54::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M54, f6), FPGA_Friendly_M54::header_for_f6, FT_BYTES, 1, prefix + "f6"});
}

inline void build_table_M57(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M57, f1), FPGA_Friendly_M57::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M57, f2), FPGA_Friendly_M57::header_for_f2, FT_FIXED32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M57, f3), FPGA_Friendly_M57::header_for_f3, FT_STRING, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M57, f4), FPGA_Friendly_M57::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M57, f5), FPGA_Friendly_M57::header_for_f5, FT_INT64, 1, prefix + "f5"});
}

inline void build_table_M56(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M56::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M57(table, base_offset + OFFSET_OF(RawData_M56, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M56::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M56, f2), FPGA_Friendly_M56::header_for_f2, FT_FIXED32, 1, prefix + "f2"});
}

inline void build_table_M53(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M53, f1), FPGA_Friendly_M53::header_for_f1, FT_UINT64, 1, prefix + "f1"});
}

inline void build_table_M52(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f1), FPGA_Friendly_M52::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f2), FPGA_Friendly_M52::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f3), FPGA_Friendly_M52::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f4), FPGA_Friendly_M52::header_for_f4, FT_FIXED32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f5), FPGA_Friendly_M52::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f6), FPGA_Friendly_M52::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f7), FPGA_Friendly_M52::header_for_f7, FT_UINT64, 1, prefix + "f7"});
    table.push_back({0, FPGA_Friendly_M52::header_start_f8, FT_SUBMSG_START, 1, prefix + "f8"});
    build_table_M53(table, base_offset + OFFSET_OF(RawData_M52, f8), prefix + "f8.");
    table.push_back({0, FPGA_Friendly_M52::header_end_f8, FT_SUBMSG_END, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M52::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M54(table, base_offset + OFFSET_OF(RawData_M52, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M52::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f10), FPGA_Friendly_M52::header_for_f10, FT_BYTES, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M52, f11), FPGA_Friendly_M52::header_for_f11, FT_INT64, 1, prefix + "f11"});
    table.push_back({0, FPGA_Friendly_M52::header_start_f12, FT_SUBMSG_START, 1, prefix + "f12"});
    build_table_M55(table, base_offset + OFFSET_OF(RawData_M52, f12), prefix + "f12.");
    table.push_back({0, FPGA_Friendly_M52::header_end_f12, FT_SUBMSG_END, 1, prefix + "f12"});
    table.push_back({0, FPGA_Friendly_M52::header_start_f13, FT_SUBMSG_START, 1, prefix + "f13"});
    build_table_M56(table, base_offset + OFFSET_OF(RawData_M52, f13), prefix + "f13.");
    table.push_back({0, FPGA_Friendly_M52::header_end_f13, FT_SUBMSG_END, 1, prefix + "f13"});
}

inline void build_table_M38(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f1), FPGA_Friendly_M38::header_for_f1, FT_BOOL, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M38, f2), FPGA_Friendly_M38::header_for_f2, FT_INT64, 1, prefix + "f2"});
}

inline void build_table_M39(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f1), FPGA_Friendly_M39::header_for_f1, FT_DOUBLE, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f2), FPGA_Friendly_M39::header_for_f2, FT_INT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f3), FPGA_Friendly_M39::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M39, f4), FPGA_Friendly_M39::header_for_f4, FT_INT64, 1, prefix + "f4"});
}

inline void build_table_M37(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M37, f1), FPGA_Friendly_M37::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M37::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M38(table, base_offset + OFFSET_OF(RawData_M37, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M37::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M37::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M39(table, base_offset + OFFSET_OF(RawData_M37, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M37::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f1), FPGA_Friendly_M24::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f2), FPGA_Friendly_M24::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f3), FPGA_Friendly_M24::header_for_f3, FT_BOOL, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f4), FPGA_Friendly_M24::header_for_f4, FT_BYTES, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f5), FPGA_Friendly_M24::header_for_f5, FT_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f6), FPGA_Friendly_M24::header_for_f6, FT_UINT64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f7), FPGA_Friendly_M24::header_for_f7, FT_FIXED64, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f8), FPGA_Friendly_M24::header_for_f8, FT_INT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f9), FPGA_Friendly_M24::header_for_f9, FT_BYTES, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f10), FPGA_Friendly_M24::header_for_f10, FT_FIXED64, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f11), FPGA_Friendly_M24::header_for_f11, FT_INT64, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, f12), FPGA_Friendly_M24::header_for_f12, FT_UINT64, 1, prefix + "f12"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, f1), FPGA_Friendly_M23::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M23::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M24(table, base_offset + OFFSET_OF(RawData_M23, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M23::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M31, f1), FPGA_Friendly_M31::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
}

inline void build_table_M33(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f1), FPGA_Friendly_M33::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f2), FPGA_Friendly_M33::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f3), FPGA_Friendly_M33::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f4), FPGA_Friendly_M33::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M33, f5), FPGA_Friendly_M33::header_for_f5, FT_BYTES, 1, prefix + "f5"});
}

inline void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M32::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M33(table, base_offset + OFFSET_OF(RawData_M32, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M32::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, f2), FPGA_Friendly_M32::header_for_f2, FT_UINT64, 1, prefix + "f2"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, f1), FPGA_Friendly_M19::header_for_f1, FT_INT64, 1, prefix + "f1"});
}

inline void build_table_M51(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M51, f1), FPGA_Friendly_M51::header_for_f1, FT_BYTES, 1, prefix + "f1"});
}

inline void build_table_M50(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M50, f1), FPGA_Friendly_M50::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M50, f2), FPGA_Friendly_M50::header_for_f2, FT_FIXED64, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M50::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M51(table, base_offset + OFFSET_OF(RawData_M50, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M50::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M50, f4), FPGA_Friendly_M50::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M50, f5), FPGA_Friendly_M50::header_for_f5, FT_REPEATED_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M50, f6), FPGA_Friendly_M50::header_for_f6, FT_INT64, 1, prefix + "f6"});
}

inline void build_table_M48(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f1), FPGA_Friendly_M48::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f2), FPGA_Friendly_M48::header_for_f2, FT_DOUBLE, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f3), FPGA_Friendly_M48::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f4), FPGA_Friendly_M48::header_for_f4, FT_BYTES, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M48::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M49(table, base_offset + OFFSET_OF(RawData_M48, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M48::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({0, FPGA_Friendly_M48::header_start_f6, FT_SUBMSG_START, 1, prefix + "f6"});
    build_table_M50(table, base_offset + OFFSET_OF(RawData_M48, f6), prefix + "f6.");
    table.push_back({0, FPGA_Friendly_M48::header_end_f6, FT_SUBMSG_END, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f7), FPGA_Friendly_M48::header_for_f7, FT_BYTES, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M48, f8), FPGA_Friendly_M48::header_for_f8, FT_FIXED64, 1, prefix + "f8"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, f1), FPGA_Friendly_M20::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, f2), FPGA_Friendly_M20::header_for_f2, FT_INT64, 1, prefix + "f2"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, f1), FPGA_Friendly_M18::header_for_f1, FT_BYTES, 1, prefix + "f1"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M17::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M18(table, base_offset + OFFSET_OF(RawData_M17, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M17::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M17::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M19(table, base_offset + OFFSET_OF(RawData_M17, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M17::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, f3), FPGA_Friendly_M17::header_for_f3, FT_INT64, 1, prefix + "f3"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f1), FPGA_Friendly_M15::header_for_f1, FT_STRING, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f2), FPGA_Friendly_M15::header_for_f2, FT_FIXED32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f3), FPGA_Friendly_M15::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f4), FPGA_Friendly_M15::header_for_f4, FT_BOOL, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f5), FPGA_Friendly_M15::header_for_f5, FT_STRING, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f6), FPGA_Friendly_M15::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f7), FPGA_Friendly_M15::header_for_f7, FT_BOOL, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f8), FPGA_Friendly_M15::header_for_f8, FT_BYTES, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M15::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M16(table, base_offset + OFFSET_OF(RawData_M15, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M15::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
    table.push_back({0, FPGA_Friendly_M15::header_start_f10, FT_SUBMSG_START, 1, prefix + "f10"});
    build_table_M17(table, base_offset + OFFSET_OF(RawData_M15, f10), prefix + "f10.");
    table.push_back({0, FPGA_Friendly_M15::header_end_f10, FT_SUBMSG_END, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f11), FPGA_Friendly_M15::header_for_f11, FT_BYTES, 1, prefix + "f11"});
    table.push_back({0, FPGA_Friendly_M15::header_start_f12, FT_SUBMSG_START, 1, prefix + "f12"});
    build_table_M20(table, base_offset + OFFSET_OF(RawData_M15, f12), prefix + "f12.");
    table.push_back({0, FPGA_Friendly_M15::header_end_f12, FT_SUBMSG_END, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, f13), FPGA_Friendly_M15::header_for_f13, FT_BOOL, 1, prefix + "f13"});
}

inline void build_table_M41(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f1), FPGA_Friendly_M41::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f2), FPGA_Friendly_M41::header_for_f2, FT_BYTES, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f3), FPGA_Friendly_M41::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f4), FPGA_Friendly_M41::header_for_f4, FT_STRING, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f5), FPGA_Friendly_M41::header_for_f5, FT_BOOL, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f6), FPGA_Friendly_M41::header_for_f6, FT_INT32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M41, f7), FPGA_Friendly_M41::header_for_f7, FT_BYTES, 1, prefix + "f7"});
}

inline void build_table_M36(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f1), FPGA_Friendly_M36::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M36::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M37(table, base_offset + OFFSET_OF(RawData_M36, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M36::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f3), FPGA_Friendly_M36::header_for_f3, FT_BYTES, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f4), FPGA_Friendly_M36::header_for_f4, FT_INT32, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f5), FPGA_Friendly_M36::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f6), FPGA_Friendly_M36::header_for_f6, FT_BOOL, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f7), FPGA_Friendly_M36::header_for_f7, FT_INT64, 1, prefix + "f7"});
    table.push_back({0, FPGA_Friendly_M36::header_start_f8, FT_SUBMSG_START, 1, prefix + "f8"});
    build_table_M40(table, base_offset + OFFSET_OF(RawData_M36, f8), prefix + "f8.");
    table.push_back({0, FPGA_Friendly_M36::header_end_f8, FT_SUBMSG_END, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f9), FPGA_Friendly_M36::header_for_f9, FT_DOUBLE, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f10), FPGA_Friendly_M36::header_for_f10, FT_BOOL, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f11), FPGA_Friendly_M36::header_for_f11, FT_DOUBLE, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f12), FPGA_Friendly_M36::header_for_f12, FT_INT64, 1, prefix + "f12"});
    table.push_back({0, FPGA_Friendly_M36::header_start_f13, FT_SUBMSG_START, 1, prefix + "f13"});
    build_table_M41(table, base_offset + OFFSET_OF(RawData_M36, f13), prefix + "f13.");
    table.push_back({0, FPGA_Friendly_M36::header_end_f13, FT_SUBMSG_END, 1, prefix + "f13"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f14), FPGA_Friendly_M36::header_for_f14, FT_INT64, 1, prefix + "f14"});
    table.push_back({base_offset + OFFSET_OF(RawData_M36, f15), FPGA_Friendly_M36::header_for_f15, FT_UINT64, 1, prefix + "f15"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f1), FPGA_Friendly_M21::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f2), FPGA_Friendly_M21::header_for_f2, FT_INT64, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f3), FPGA_Friendly_M21::header_for_f3, FT_FIXED64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f4), FPGA_Friendly_M21::header_for_f4, FT_BYTES, 1, prefix + "f4"});
    table.push_back({0, FPGA_Friendly_M21::header_start_f5, FT_SUBMSG_START, 1, prefix + "f5"});
    build_table_M22(table, base_offset + OFFSET_OF(RawData_M21, f5), prefix + "f5.");
    table.push_back({0, FPGA_Friendly_M21::header_end_f5, FT_SUBMSG_END, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f6), FPGA_Friendly_M21::header_for_f6, FT_FIXED64, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M21::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M23(table, base_offset + OFFSET_OF(RawData_M21, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M21::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f8), FPGA_Friendly_M21::header_for_f8, FT_BYTES, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f9), FPGA_Friendly_M21::header_for_f9, FT_INT32, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f10), FPGA_Friendly_M21::header_for_f10, FT_INT64, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f11), FPGA_Friendly_M21::header_for_f11, FT_INT64, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f12), FPGA_Friendly_M21::header_for_f12, FT_INT32, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f13), FPGA_Friendly_M21::header_for_f13, FT_REPEATED_BYTES, 1, prefix + "f13"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, f14), FPGA_Friendly_M21::header_for_f14, FT_BYTES, 1, prefix + "f14"});
}

inline void build_table_M47(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M47, f1), FPGA_Friendly_M47::header_for_f1, FT_INT64, 1, prefix + "f1"});
}

inline void build_table_M34(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M34, f1), FPGA_Friendly_M34::header_for_f1, FT_FIXED64, 1, prefix + "f1"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({0, FPGA_Friendly_M30::header_start_f1, FT_SUBMSG_START, 1, prefix + "f1"});
    build_table_M31(table, base_offset + OFFSET_OF(RawData_M30, f1), prefix + "f1.");
    table.push_back({0, FPGA_Friendly_M30::header_end_f1, FT_SUBMSG_END, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M30::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M32(table, base_offset + OFFSET_OF(RawData_M30, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M30::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
    table.push_back({0, FPGA_Friendly_M30::header_start_f3, FT_SUBMSG_START, 1, prefix + "f3"});
    build_table_M34(table, base_offset + OFFSET_OF(RawData_M30, f3), prefix + "f3.");
    table.push_back({0, FPGA_Friendly_M30::header_end_f3, FT_SUBMSG_END, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f4), FPGA_Friendly_M30::header_for_f4, FT_BOOL, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f5), FPGA_Friendly_M30::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f6), FPGA_Friendly_M30::header_for_f6, FT_BOOL, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f7), FPGA_Friendly_M30::header_for_f7, FT_REPEATED_BYTES, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f8), FPGA_Friendly_M30::header_for_f8, FT_INT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f9), FPGA_Friendly_M30::header_for_f9, FT_BYTES, 1, prefix + "f9"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f10), FPGA_Friendly_M30::header_for_f10, FT_FIXED64, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f11), FPGA_Friendly_M30::header_for_f11, FT_INT64, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f12), FPGA_Friendly_M30::header_for_f12, FT_BYTES, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, f13), FPGA_Friendly_M30::header_for_f13, FT_BYTES, 1, prefix + "f13"});
    table.push_back({0, FPGA_Friendly_M30::header_start_f14, FT_SUBMSG_START, 1, prefix + "f14"});
    build_table_M35(table, base_offset + OFFSET_OF(RawData_M30, f14), prefix + "f14.");
    table.push_back({0, FPGA_Friendly_M30::header_end_f14, FT_SUBMSG_END, 1, prefix + "f14"});
}

inline void build_table_M45(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M45, f1), FPGA_Friendly_M45::header_for_f1, FT_INT32, 1, prefix + "f1"});
    table.push_back({0, FPGA_Friendly_M45::header_start_f2, FT_SUBMSG_START, 1, prefix + "f2"});
    build_table_M46(table, base_offset + OFFSET_OF(RawData_M45, f2), prefix + "f2.");
    table.push_back({0, FPGA_Friendly_M45::header_end_f2, FT_SUBMSG_END, 1, prefix + "f2"});
}

inline void build_table_M44(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f1), FPGA_Friendly_M44::header_for_f1, FT_INT64, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f2), FPGA_Friendly_M44::header_for_f2, FT_INT32, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f3), FPGA_Friendly_M44::header_for_f3, FT_INT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f4), FPGA_Friendly_M44::header_for_f4, FT_FIXED64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f5), FPGA_Friendly_M44::header_for_f5, FT_BYTES, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f6), FPGA_Friendly_M44::header_for_f6, FT_FIXED32, 1, prefix + "f6"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f7), FPGA_Friendly_M44::header_for_f7, FT_INT32, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f8), FPGA_Friendly_M44::header_for_f8, FT_INT64, 1, prefix + "f8"});
    table.push_back({base_offset + OFFSET_OF(RawData_M44, f9), FPGA_Friendly_M44::header_for_f9, FT_BYTES, 1, prefix + "f9"});
}

inline void build_table_M42(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f1), FPGA_Friendly_M42::header_for_f1, FT_BYTES, 1, prefix + "f1"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f2), FPGA_Friendly_M42::header_for_f2, FT_STRING, 1, prefix + "f2"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f3), FPGA_Friendly_M42::header_for_f3, FT_UINT64, 1, prefix + "f3"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f4), FPGA_Friendly_M42::header_for_f4, FT_INT64, 1, prefix + "f4"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f5), FPGA_Friendly_M42::header_for_f5, FT_INT64, 1, prefix + "f5"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f6), FPGA_Friendly_M42::header_for_f6, FT_INT64, 1, prefix + "f6"});
    table.push_back({0, FPGA_Friendly_M42::header_start_f7, FT_SUBMSG_START, 1, prefix + "f7"});
    build_table_M43(table, base_offset + OFFSET_OF(RawData_M42, f7), prefix + "f7.");
    table.push_back({0, FPGA_Friendly_M42::header_end_f7, FT_SUBMSG_END, 1, prefix + "f7"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f8), FPGA_Friendly_M42::header_for_f8, FT_INT64, 1, prefix + "f8"});
    table.push_back({0, FPGA_Friendly_M42::header_start_f9, FT_SUBMSG_START, 1, prefix + "f9"});
    build_table_M44(table, base_offset + OFFSET_OF(RawData_M42, f9), prefix + "f9.");
    table.push_back({0, FPGA_Friendly_M42::header_end_f9, FT_SUBMSG_END, 1, prefix + "f9"});
    table.push_back({0, FPGA_Friendly_M42::header_start_f10, FT_SUBMSG_START, 1, prefix + "f10"});
    build_table_M45(table, base_offset + OFFSET_OF(RawData_M42, f10), prefix + "f10.");
    table.push_back({0, FPGA_Friendly_M42::header_end_f10, FT_SUBMSG_END, 1, prefix + "f10"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f11), FPGA_Friendly_M42::header_for_f11, FT_DOUBLE, 1, prefix + "f11"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f12), FPGA_Friendly_M42::header_for_f12, FT_BOOL, 1, prefix + "f12"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f13), FPGA_Friendly_M42::header_for_f13, FT_BYTES, 1, prefix + "f13"});
    table.push_back({0, FPGA_Friendly_M42::header_start_f14, FT_SUBMSG_START, 1, prefix + "f14"});
    build_table_M47(table, base_offset + OFFSET_OF(RawData_M42, f14), prefix + "f14.");
    table.push_back({0, FPGA_Friendly_M42::header_end_f14, FT_SUBMSG_END, 1, prefix + "f14"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f15), FPGA_Friendly_M42::header_for_f15, FT_INT64, 1, prefix + "f15"});
    table.push_back({base_offset + OFFSET_OF(RawData_M42, f16), FPGA_Friendly_M42::header_for_f16, FT_STRING, 1, prefix + "f16"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M35>(std::vector<FieldEntry>& table) {
    build_table_M35(table, 0, "");
}

template <> inline void build_table_generic<RawData_M40>(std::vector<FieldEntry>& table) {
    build_table_M40(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
}

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

template <> inline void build_table_generic<RawData_M43>(std::vector<FieldEntry>& table) {
    build_table_M43(table, 0, "");
}

template <> inline void build_table_generic<RawData_M46>(std::vector<FieldEntry>& table) {
    build_table_M46(table, 0, "");
}

template <> inline void build_table_generic<RawData_M49>(std::vector<FieldEntry>& table) {
    build_table_M49(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M55>(std::vector<FieldEntry>& table) {
    build_table_M55(table, 0, "");
}

template <> inline void build_table_generic<RawData_M54>(std::vector<FieldEntry>& table) {
    build_table_M54(table, 0, "");
}

template <> inline void build_table_generic<RawData_M57>(std::vector<FieldEntry>& table) {
    build_table_M57(table, 0, "");
}

template <> inline void build_table_generic<RawData_M56>(std::vector<FieldEntry>& table) {
    build_table_M56(table, 0, "");
}

template <> inline void build_table_generic<RawData_M53>(std::vector<FieldEntry>& table) {
    build_table_M53(table, 0, "");
}

template <> inline void build_table_generic<RawData_M52>(std::vector<FieldEntry>& table) {
    build_table_M52(table, 0, "");
}

template <> inline void build_table_generic<RawData_M38>(std::vector<FieldEntry>& table) {
    build_table_M38(table, 0, "");
}

template <> inline void build_table_generic<RawData_M39>(std::vector<FieldEntry>& table) {
    build_table_M39(table, 0, "");
}

template <> inline void build_table_generic<RawData_M37>(std::vector<FieldEntry>& table) {
    build_table_M37(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M31>(std::vector<FieldEntry>& table) {
    build_table_M31(table, 0, "");
}

template <> inline void build_table_generic<RawData_M33>(std::vector<FieldEntry>& table) {
    build_table_M33(table, 0, "");
}

template <> inline void build_table_generic<RawData_M32>(std::vector<FieldEntry>& table) {
    build_table_M32(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M51>(std::vector<FieldEntry>& table) {
    build_table_M51(table, 0, "");
}

template <> inline void build_table_generic<RawData_M50>(std::vector<FieldEntry>& table) {
    build_table_M50(table, 0, "");
}

template <> inline void build_table_generic<RawData_M48>(std::vector<FieldEntry>& table) {
    build_table_M48(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M41>(std::vector<FieldEntry>& table) {
    build_table_M41(table, 0, "");
}

template <> inline void build_table_generic<RawData_M36>(std::vector<FieldEntry>& table) {
    build_table_M36(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M47>(std::vector<FieldEntry>& table) {
    build_table_M47(table, 0, "");
}

template <> inline void build_table_generic<RawData_M34>(std::vector<FieldEntry>& table) {
    build_table_M34(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

template <> inline void build_table_generic<RawData_M45>(std::vector<FieldEntry>& table) {
    build_table_M45(table, 0, "");
}

template <> inline void build_table_generic<RawData_M44>(std::vector<FieldEntry>& table) {
    build_table_M44(table, 0, "");
}

template <> inline void build_table_generic<RawData_M42>(std::vector<FieldEntry>& table) {
    build_table_M42(table, 0, "");
}

