
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"
// Signal to runtime_inc_parser.h that resolve_enum() is available here
#define RESOLVE_ENUM_AVAILABLE 1

void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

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

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, ip), FPGA_Friendly_M28::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, time), FPGA_Friendly_M28::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, url), FPGA_Friendly_M28::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, response_status), FPGA_Friendly_M28::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M17, ip), FPGA_Friendly_M17::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, time), FPGA_Friendly_M17::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, url), FPGA_Friendly_M17::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, response_status), FPGA_Friendly_M17::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, ip), FPGA_Friendly_M14::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, time), FPGA_Friendly_M14::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, url), FPGA_Friendly_M14::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, response_status), FPGA_Friendly_M14::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, ip), FPGA_Friendly_M19::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, time), FPGA_Friendly_M19::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, url), FPGA_Friendly_M19::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, response_status), FPGA_Friendly_M19::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, ip), FPGA_Friendly_M5::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, time), FPGA_Friendly_M5::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, url), FPGA_Friendly_M5::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, response_status), FPGA_Friendly_M5::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M10, ip), FPGA_Friendly_M10::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, time), FPGA_Friendly_M10::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, url), FPGA_Friendly_M10::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, response_status), FPGA_Friendly_M10::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M4, ip), FPGA_Friendly_M4::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, time), FPGA_Friendly_M4::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, url), FPGA_Friendly_M4::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, response_status), FPGA_Friendly_M4::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, ip), FPGA_Friendly_M20::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, time), FPGA_Friendly_M20::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, url), FPGA_Friendly_M20::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, response_status), FPGA_Friendly_M20::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, ip), FPGA_Friendly_M13::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, time), FPGA_Friendly_M13::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, url), FPGA_Friendly_M13::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, response_status), FPGA_Friendly_M13::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, ip), FPGA_Friendly_M8::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, time), FPGA_Friendly_M8::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, url), FPGA_Friendly_M8::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, response_status), FPGA_Friendly_M8::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, ip), FPGA_Friendly_M6::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, time), FPGA_Friendly_M6::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, url), FPGA_Friendly_M6::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, response_status), FPGA_Friendly_M6::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, ip), FPGA_Friendly_M9::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, time), FPGA_Friendly_M9::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, url), FPGA_Friendly_M9::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, response_status), FPGA_Friendly_M9::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, ip), FPGA_Friendly_M27::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, time), FPGA_Friendly_M27::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, url), FPGA_Friendly_M27::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, response_status), FPGA_Friendly_M27::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, ip), FPGA_Friendly_M26::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, time), FPGA_Friendly_M26::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, url), FPGA_Friendly_M26::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, response_status), FPGA_Friendly_M26::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, ip), FPGA_Friendly_M1::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, time), FPGA_Friendly_M1::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, url), FPGA_Friendly_M1::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, response_status), FPGA_Friendly_M1::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, ip), FPGA_Friendly_M23::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, time), FPGA_Friendly_M23::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, url), FPGA_Friendly_M23::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, response_status), FPGA_Friendly_M23::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, ip), FPGA_Friendly_M12::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, time), FPGA_Friendly_M12::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, url), FPGA_Friendly_M12::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, response_status), FPGA_Friendly_M12::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, ip), FPGA_Friendly_M25::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, time), FPGA_Friendly_M25::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, url), FPGA_Friendly_M25::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, response_status), FPGA_Friendly_M25::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, ip), FPGA_Friendly_M22::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, time), FPGA_Friendly_M22::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, url), FPGA_Friendly_M22::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, response_status), FPGA_Friendly_M22::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, ip), FPGA_Friendly_M21::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, time), FPGA_Friendly_M21::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, url), FPGA_Friendly_M21::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, response_status), FPGA_Friendly_M21::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, ip), FPGA_Friendly_M18::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, time), FPGA_Friendly_M18::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, url), FPGA_Friendly_M18::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, response_status), FPGA_Friendly_M18::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, ip), FPGA_Friendly_M29::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, time), FPGA_Friendly_M29::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, url), FPGA_Friendly_M29::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, response_status), FPGA_Friendly_M29::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M31, ip), FPGA_Friendly_M31::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, time), FPGA_Friendly_M31::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, url), FPGA_Friendly_M31::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, response_status), FPGA_Friendly_M31::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M30, ip), FPGA_Friendly_M30::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, time), FPGA_Friendly_M30::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, url), FPGA_Friendly_M30::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, response_status), FPGA_Friendly_M30::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M7, ip), FPGA_Friendly_M7::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, time), FPGA_Friendly_M7::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, url), FPGA_Friendly_M7::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, response_status), FPGA_Friendly_M7::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M32, ip), FPGA_Friendly_M32::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, time), FPGA_Friendly_M32::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, url), FPGA_Friendly_M32::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, response_status), FPGA_Friendly_M32::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M16, ip), FPGA_Friendly_M16::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, time), FPGA_Friendly_M16::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, url), FPGA_Friendly_M16::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, response_status), FPGA_Friendly_M16::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M11, ip), FPGA_Friendly_M11::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, time), FPGA_Friendly_M11::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, url), FPGA_Friendly_M11::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, response_status), FPGA_Friendly_M11::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, ip), FPGA_Friendly_M24::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, time), FPGA_Friendly_M24::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, url), FPGA_Friendly_M24::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, response_status), FPGA_Friendly_M24::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, ip), FPGA_Friendly_M3::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, time), FPGA_Friendly_M3::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, url), FPGA_Friendly_M3::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, response_status), FPGA_Friendly_M3::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, ip), FPGA_Friendly_M15::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, time), FPGA_Friendly_M15::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, url), FPGA_Friendly_M15::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, response_status), FPGA_Friendly_M15::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, ip), FPGA_Friendly_M2::header_for_ip, FT_REPEATED_STRING, 1, prefix + "ip"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, time), FPGA_Friendly_M2::header_for_time, FT_REPEATED_STRING, 1, prefix + "time"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, url), FPGA_Friendly_M2::header_for_url, FT_REPEATED_STRING, 1, prefix + "url"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, response_status), FPGA_Friendly_M2::header_packed_start_response_status, FT_INT32_PACKED, 0, prefix + "response_status"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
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

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
}

template <> inline void build_table_generic<RawData_M31>(std::vector<FieldEntry>& table) {
    build_table_M31(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M32>(std::vector<FieldEntry>& table) {
    build_table_M32(table, 0, "");
}

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

