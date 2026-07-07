
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"
// Signal to runtime_inc_parser.h that resolve_enum() is available here
#define RESOLVE_ENUM_AVAILABLE 1

void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

inline std::string resolve_enum(const std::string& val_str) {
    static const std::unordered_map<std::string, std::string> enum_map = {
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

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, case_id), FPGA_Friendly_M23::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, case_outcome), FPGA_Friendly_M23::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, case_title), FPGA_Friendly_M23::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, case_text), FPGA_Friendly_M23::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M7, case_id), FPGA_Friendly_M7::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, case_outcome), FPGA_Friendly_M7::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, case_title), FPGA_Friendly_M7::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, case_text), FPGA_Friendly_M7::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, case_id), FPGA_Friendly_M28::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, case_outcome), FPGA_Friendly_M28::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, case_title), FPGA_Friendly_M28::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, case_text), FPGA_Friendly_M28::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M30, case_id), FPGA_Friendly_M30::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, case_outcome), FPGA_Friendly_M30::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, case_title), FPGA_Friendly_M30::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, case_text), FPGA_Friendly_M30::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M11, case_id), FPGA_Friendly_M11::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, case_outcome), FPGA_Friendly_M11::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, case_title), FPGA_Friendly_M11::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, case_text), FPGA_Friendly_M11::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, case_id), FPGA_Friendly_M13::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, case_outcome), FPGA_Friendly_M13::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, case_title), FPGA_Friendly_M13::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, case_text), FPGA_Friendly_M13::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, case_id), FPGA_Friendly_M18::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, case_outcome), FPGA_Friendly_M18::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, case_title), FPGA_Friendly_M18::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, case_text), FPGA_Friendly_M18::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M31, case_id), FPGA_Friendly_M31::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, case_outcome), FPGA_Friendly_M31::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, case_title), FPGA_Friendly_M31::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, case_text), FPGA_Friendly_M31::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, case_id), FPGA_Friendly_M12::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, case_outcome), FPGA_Friendly_M12::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, case_title), FPGA_Friendly_M12::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, case_text), FPGA_Friendly_M12::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, case_id), FPGA_Friendly_M6::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, case_outcome), FPGA_Friendly_M6::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, case_title), FPGA_Friendly_M6::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, case_text), FPGA_Friendly_M6::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, case_id), FPGA_Friendly_M2::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, case_outcome), FPGA_Friendly_M2::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, case_title), FPGA_Friendly_M2::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, case_text), FPGA_Friendly_M2::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, case_id), FPGA_Friendly_M29::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, case_outcome), FPGA_Friendly_M29::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, case_title), FPGA_Friendly_M29::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, case_text), FPGA_Friendly_M29::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M16, case_id), FPGA_Friendly_M16::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, case_outcome), FPGA_Friendly_M16::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, case_title), FPGA_Friendly_M16::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, case_text), FPGA_Friendly_M16::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, case_id), FPGA_Friendly_M19::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, case_outcome), FPGA_Friendly_M19::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, case_title), FPGA_Friendly_M19::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, case_text), FPGA_Friendly_M19::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, case_id), FPGA_Friendly_M1::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, case_outcome), FPGA_Friendly_M1::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, case_title), FPGA_Friendly_M1::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, case_text), FPGA_Friendly_M1::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, case_id), FPGA_Friendly_M24::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, case_outcome), FPGA_Friendly_M24::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, case_title), FPGA_Friendly_M24::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, case_text), FPGA_Friendly_M24::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M4, case_id), FPGA_Friendly_M4::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, case_outcome), FPGA_Friendly_M4::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, case_title), FPGA_Friendly_M4::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, case_text), FPGA_Friendly_M4::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, case_id), FPGA_Friendly_M3::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, case_outcome), FPGA_Friendly_M3::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, case_title), FPGA_Friendly_M3::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, case_text), FPGA_Friendly_M3::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, case_id), FPGA_Friendly_M27::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, case_outcome), FPGA_Friendly_M27::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, case_title), FPGA_Friendly_M27::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, case_text), FPGA_Friendly_M27::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M17, case_id), FPGA_Friendly_M17::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, case_outcome), FPGA_Friendly_M17::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, case_title), FPGA_Friendly_M17::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, case_text), FPGA_Friendly_M17::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, case_id), FPGA_Friendly_M22::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, case_outcome), FPGA_Friendly_M22::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, case_title), FPGA_Friendly_M22::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, case_text), FPGA_Friendly_M22::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, case_id), FPGA_Friendly_M8::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, case_outcome), FPGA_Friendly_M8::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, case_title), FPGA_Friendly_M8::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, case_text), FPGA_Friendly_M8::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, case_id), FPGA_Friendly_M20::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, case_outcome), FPGA_Friendly_M20::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, case_title), FPGA_Friendly_M20::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, case_text), FPGA_Friendly_M20::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, case_id), FPGA_Friendly_M9::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, case_outcome), FPGA_Friendly_M9::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, case_title), FPGA_Friendly_M9::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, case_text), FPGA_Friendly_M9::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M32, case_id), FPGA_Friendly_M32::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, case_outcome), FPGA_Friendly_M32::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, case_title), FPGA_Friendly_M32::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, case_text), FPGA_Friendly_M32::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, case_id), FPGA_Friendly_M21::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, case_outcome), FPGA_Friendly_M21::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, case_title), FPGA_Friendly_M21::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, case_text), FPGA_Friendly_M21::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, case_id), FPGA_Friendly_M15::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, case_outcome), FPGA_Friendly_M15::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, case_title), FPGA_Friendly_M15::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, case_text), FPGA_Friendly_M15::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, case_id), FPGA_Friendly_M26::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, case_outcome), FPGA_Friendly_M26::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, case_title), FPGA_Friendly_M26::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, case_text), FPGA_Friendly_M26::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M10, case_id), FPGA_Friendly_M10::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, case_outcome), FPGA_Friendly_M10::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, case_title), FPGA_Friendly_M10::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, case_text), FPGA_Friendly_M10::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, case_id), FPGA_Friendly_M14::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, case_outcome), FPGA_Friendly_M14::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, case_title), FPGA_Friendly_M14::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, case_text), FPGA_Friendly_M14::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, case_id), FPGA_Friendly_M5::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, case_outcome), FPGA_Friendly_M5::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, case_title), FPGA_Friendly_M5::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, case_text), FPGA_Friendly_M5::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, case_id), FPGA_Friendly_M25::header_packed_start_case_id, FT_INT64_PACKED, 0, prefix + "case_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, case_outcome), FPGA_Friendly_M25::header_for_case_outcome, FT_REPEATED_STRING, 1, prefix + "case_outcome"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, case_title), FPGA_Friendly_M25::header_for_case_title, FT_REPEATED_STRING, 1, prefix + "case_title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, case_text), FPGA_Friendly_M25::header_for_case_text, FT_REPEATED_STRING, 1, prefix + "case_text"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M31>(std::vector<FieldEntry>& table) {
    build_table_M31(table, 0, "");
}

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
}

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M32>(std::vector<FieldEntry>& table) {
    build_table_M32(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

