
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"

void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

inline std::string resolve_enum(const std::string& val_str) {
    static std::unordered_map<std::string, std::string> enum_map = {
    };
    size_t last_colon = val_str.rfind("::");
    std::string key = (last_colon != std::string::npos) ? val_str.substr(last_colon + 2) : val_str;
    auto it = enum_map.find(key);
    if (it != enum_map.end()) return it->second;
    return val_str;
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, time_ns), FPGA_Friendly_M1::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, event_type), FPGA_Friendly_M1::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, order_id), FPGA_Friendly_M1::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, size), FPGA_Friendly_M1::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, price), FPGA_Friendly_M1::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, side), FPGA_Friendly_M1::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, time_ns), FPGA_Friendly_M20::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, event_type), FPGA_Friendly_M20::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, order_id), FPGA_Friendly_M20::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, size), FPGA_Friendly_M20::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, price), FPGA_Friendly_M20::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, side), FPGA_Friendly_M20::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, time_ns), FPGA_Friendly_M27::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, event_type), FPGA_Friendly_M27::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, order_id), FPGA_Friendly_M27::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, size), FPGA_Friendly_M27::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, price), FPGA_Friendly_M27::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, side), FPGA_Friendly_M27::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, time_ns), FPGA_Friendly_M3::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, event_type), FPGA_Friendly_M3::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, order_id), FPGA_Friendly_M3::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, size), FPGA_Friendly_M3::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, price), FPGA_Friendly_M3::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, side), FPGA_Friendly_M3::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, time_ns), FPGA_Friendly_M24::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, event_type), FPGA_Friendly_M24::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, order_id), FPGA_Friendly_M24::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, size), FPGA_Friendly_M24::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, price), FPGA_Friendly_M24::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, side), FPGA_Friendly_M24::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M30, time_ns), FPGA_Friendly_M30::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, event_type), FPGA_Friendly_M30::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, order_id), FPGA_Friendly_M30::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, size), FPGA_Friendly_M30::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, price), FPGA_Friendly_M30::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, side), FPGA_Friendly_M30::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, time_ns), FPGA_Friendly_M12::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, event_type), FPGA_Friendly_M12::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, order_id), FPGA_Friendly_M12::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, size), FPGA_Friendly_M12::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, price), FPGA_Friendly_M12::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, side), FPGA_Friendly_M12::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, time_ns), FPGA_Friendly_M18::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, event_type), FPGA_Friendly_M18::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, order_id), FPGA_Friendly_M18::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, size), FPGA_Friendly_M18::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, price), FPGA_Friendly_M18::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, side), FPGA_Friendly_M18::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, time_ns), FPGA_Friendly_M13::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, event_type), FPGA_Friendly_M13::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, order_id), FPGA_Friendly_M13::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, size), FPGA_Friendly_M13::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, price), FPGA_Friendly_M13::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, side), FPGA_Friendly_M13::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, time_ns), FPGA_Friendly_M15::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, event_type), FPGA_Friendly_M15::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, order_id), FPGA_Friendly_M15::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, size), FPGA_Friendly_M15::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, price), FPGA_Friendly_M15::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, side), FPGA_Friendly_M15::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M10, time_ns), FPGA_Friendly_M10::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, event_type), FPGA_Friendly_M10::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, order_id), FPGA_Friendly_M10::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, size), FPGA_Friendly_M10::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, price), FPGA_Friendly_M10::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, side), FPGA_Friendly_M10::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, time_ns), FPGA_Friendly_M28::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, event_type), FPGA_Friendly_M28::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, order_id), FPGA_Friendly_M28::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, size), FPGA_Friendly_M28::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, price), FPGA_Friendly_M28::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, side), FPGA_Friendly_M28::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, time_ns), FPGA_Friendly_M26::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, event_type), FPGA_Friendly_M26::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, order_id), FPGA_Friendly_M26::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, size), FPGA_Friendly_M26::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, price), FPGA_Friendly_M26::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, side), FPGA_Friendly_M26::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M32, time_ns), FPGA_Friendly_M32::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, event_type), FPGA_Friendly_M32::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, order_id), FPGA_Friendly_M32::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, size), FPGA_Friendly_M32::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, price), FPGA_Friendly_M32::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, side), FPGA_Friendly_M32::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, time_ns), FPGA_Friendly_M8::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, event_type), FPGA_Friendly_M8::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, order_id), FPGA_Friendly_M8::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, size), FPGA_Friendly_M8::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, price), FPGA_Friendly_M8::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, side), FPGA_Friendly_M8::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, time_ns), FPGA_Friendly_M2::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, event_type), FPGA_Friendly_M2::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, order_id), FPGA_Friendly_M2::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, size), FPGA_Friendly_M2::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, price), FPGA_Friendly_M2::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, side), FPGA_Friendly_M2::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, time_ns), FPGA_Friendly_M5::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, event_type), FPGA_Friendly_M5::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, order_id), FPGA_Friendly_M5::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, size), FPGA_Friendly_M5::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, price), FPGA_Friendly_M5::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, side), FPGA_Friendly_M5::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, time_ns), FPGA_Friendly_M23::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, event_type), FPGA_Friendly_M23::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, order_id), FPGA_Friendly_M23::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, size), FPGA_Friendly_M23::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, price), FPGA_Friendly_M23::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, side), FPGA_Friendly_M23::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, time_ns), FPGA_Friendly_M6::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, event_type), FPGA_Friendly_M6::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, order_id), FPGA_Friendly_M6::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, size), FPGA_Friendly_M6::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, price), FPGA_Friendly_M6::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, side), FPGA_Friendly_M6::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M31, time_ns), FPGA_Friendly_M31::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, event_type), FPGA_Friendly_M31::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, order_id), FPGA_Friendly_M31::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, size), FPGA_Friendly_M31::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, price), FPGA_Friendly_M31::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, side), FPGA_Friendly_M31::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, time_ns), FPGA_Friendly_M9::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, event_type), FPGA_Friendly_M9::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, order_id), FPGA_Friendly_M9::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, size), FPGA_Friendly_M9::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, price), FPGA_Friendly_M9::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, side), FPGA_Friendly_M9::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M16, time_ns), FPGA_Friendly_M16::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, event_type), FPGA_Friendly_M16::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, order_id), FPGA_Friendly_M16::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, size), FPGA_Friendly_M16::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, price), FPGA_Friendly_M16::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, side), FPGA_Friendly_M16::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, time_ns), FPGA_Friendly_M19::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, event_type), FPGA_Friendly_M19::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, order_id), FPGA_Friendly_M19::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, size), FPGA_Friendly_M19::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, price), FPGA_Friendly_M19::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, side), FPGA_Friendly_M19::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, time_ns), FPGA_Friendly_M25::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, event_type), FPGA_Friendly_M25::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, order_id), FPGA_Friendly_M25::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, size), FPGA_Friendly_M25::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, price), FPGA_Friendly_M25::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, side), FPGA_Friendly_M25::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, time_ns), FPGA_Friendly_M29::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, event_type), FPGA_Friendly_M29::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, order_id), FPGA_Friendly_M29::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, size), FPGA_Friendly_M29::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, price), FPGA_Friendly_M29::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, side), FPGA_Friendly_M29::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M11, time_ns), FPGA_Friendly_M11::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, event_type), FPGA_Friendly_M11::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, order_id), FPGA_Friendly_M11::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, size), FPGA_Friendly_M11::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, price), FPGA_Friendly_M11::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, side), FPGA_Friendly_M11::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M17, time_ns), FPGA_Friendly_M17::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, event_type), FPGA_Friendly_M17::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, order_id), FPGA_Friendly_M17::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, size), FPGA_Friendly_M17::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, price), FPGA_Friendly_M17::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, side), FPGA_Friendly_M17::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, time_ns), FPGA_Friendly_M22::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, event_type), FPGA_Friendly_M22::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, order_id), FPGA_Friendly_M22::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, size), FPGA_Friendly_M22::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, price), FPGA_Friendly_M22::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, side), FPGA_Friendly_M22::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, time_ns), FPGA_Friendly_M21::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, event_type), FPGA_Friendly_M21::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, order_id), FPGA_Friendly_M21::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, size), FPGA_Friendly_M21::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, price), FPGA_Friendly_M21::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, side), FPGA_Friendly_M21::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M4, time_ns), FPGA_Friendly_M4::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, event_type), FPGA_Friendly_M4::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, order_id), FPGA_Friendly_M4::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, size), FPGA_Friendly_M4::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, price), FPGA_Friendly_M4::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, side), FPGA_Friendly_M4::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, time_ns), FPGA_Friendly_M14::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, event_type), FPGA_Friendly_M14::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, order_id), FPGA_Friendly_M14::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, size), FPGA_Friendly_M14::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, price), FPGA_Friendly_M14::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, side), FPGA_Friendly_M14::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M7, time_ns), FPGA_Friendly_M7::header_packed_start_time_ns, FT_UINT64_PACKED, 1, prefix + "time_ns"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, event_type), FPGA_Friendly_M7::header_packed_start_event_type, FT_UINT32_PACKED, 1, prefix + "event_type"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, order_id), FPGA_Friendly_M7::header_packed_start_order_id, FT_UINT32_PACKED, 1, prefix + "order_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, size), FPGA_Friendly_M7::header_packed_start_size, FT_UINT32_PACKED, 1, prefix + "size"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, price), FPGA_Friendly_M7::header_packed_start_price, FT_UINT32_PACKED, 1, prefix + "price"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, side), FPGA_Friendly_M7::header_packed_start_side, FT_UINT32_PACKED, 1, prefix + "side"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M32>(std::vector<FieldEntry>& table) {
    build_table_M32(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M31>(std::vector<FieldEntry>& table) {
    build_table_M31(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

