
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"

void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

inline std::string resolve_enum(const std::string& val_str) {
    static std::unordered_map<std::string, std::string> enum_map = {
    };
    size_t last_colon = val_str.rfind("::");
    std::string key = (last_colon != std::string::npos) ? val_str.substr(last_colon + 2) : val_str;
    auto it = enum_map.find(key);
    if (it != enum_map.end()) return it->second;
    return val_str;
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, fromnodeid), FPGA_Friendly_M2::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, tonodeid), FPGA_Friendly_M2::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, fromnodeid), FPGA_Friendly_M28::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, tonodeid), FPGA_Friendly_M28::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M11, fromnodeid), FPGA_Friendly_M11::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, tonodeid), FPGA_Friendly_M11::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M7, fromnodeid), FPGA_Friendly_M7::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, tonodeid), FPGA_Friendly_M7::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, fromnodeid), FPGA_Friendly_M22::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, tonodeid), FPGA_Friendly_M22::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M32, fromnodeid), FPGA_Friendly_M32::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, tonodeid), FPGA_Friendly_M32::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, fromnodeid), FPGA_Friendly_M24::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, tonodeid), FPGA_Friendly_M24::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, fromnodeid), FPGA_Friendly_M9::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, tonodeid), FPGA_Friendly_M9::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, fromnodeid), FPGA_Friendly_M12::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, tonodeid), FPGA_Friendly_M12::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, fromnodeid), FPGA_Friendly_M26::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, tonodeid), FPGA_Friendly_M26::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, fromnodeid), FPGA_Friendly_M25::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, tonodeid), FPGA_Friendly_M25::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, fromnodeid), FPGA_Friendly_M18::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, tonodeid), FPGA_Friendly_M18::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, fromnodeid), FPGA_Friendly_M27::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, tonodeid), FPGA_Friendly_M27::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M4, fromnodeid), FPGA_Friendly_M4::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, tonodeid), FPGA_Friendly_M4::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, fromnodeid), FPGA_Friendly_M15::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, tonodeid), FPGA_Friendly_M15::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M31, fromnodeid), FPGA_Friendly_M31::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, tonodeid), FPGA_Friendly_M31::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, fromnodeid), FPGA_Friendly_M13::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, tonodeid), FPGA_Friendly_M13::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, fromnodeid), FPGA_Friendly_M19::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, tonodeid), FPGA_Friendly_M19::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M16, fromnodeid), FPGA_Friendly_M16::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, tonodeid), FPGA_Friendly_M16::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M10, fromnodeid), FPGA_Friendly_M10::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, tonodeid), FPGA_Friendly_M10::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, fromnodeid), FPGA_Friendly_M14::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, tonodeid), FPGA_Friendly_M14::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, fromnodeid), FPGA_Friendly_M8::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, tonodeid), FPGA_Friendly_M8::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, fromnodeid), FPGA_Friendly_M23::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, tonodeid), FPGA_Friendly_M23::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M30, fromnodeid), FPGA_Friendly_M30::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, tonodeid), FPGA_Friendly_M30::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, fromnodeid), FPGA_Friendly_M21::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, tonodeid), FPGA_Friendly_M21::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, fromnodeid), FPGA_Friendly_M1::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, tonodeid), FPGA_Friendly_M1::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M17, fromnodeid), FPGA_Friendly_M17::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, tonodeid), FPGA_Friendly_M17::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, fromnodeid), FPGA_Friendly_M20::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, tonodeid), FPGA_Friendly_M20::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, fromnodeid), FPGA_Friendly_M29::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, tonodeid), FPGA_Friendly_M29::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, fromnodeid), FPGA_Friendly_M5::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, tonodeid), FPGA_Friendly_M5::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, fromnodeid), FPGA_Friendly_M6::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, tonodeid), FPGA_Friendly_M6::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, fromnodeid), FPGA_Friendly_M3::header_packed_start_fromnodeid, FT_UINT32_PACKED, 1, prefix + "fromnodeid"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, tonodeid), FPGA_Friendly_M3::header_packed_start_tonodeid, FT_UINT32_PACKED, 1, prefix + "tonodeid"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M32>(std::vector<FieldEntry>& table) {
    build_table_M32(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M31>(std::vector<FieldEntry>& table) {
    build_table_M31(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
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

