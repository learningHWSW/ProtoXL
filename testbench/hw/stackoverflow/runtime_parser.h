
#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include "workload.h"
// Signal to runtime_inc_parser.h that resolve_enum() is available here
#define RESOLVE_ENUM_AVAILABLE 1

void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");
void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset = 0, const std::string& prefix = "");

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

inline void build_table_M22(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M22, question_id), FPGA_Friendly_M22::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, title), FPGA_Friendly_M22::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, body), FPGA_Friendly_M22::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, tags), FPGA_Friendly_M22::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, programming_language), FPGA_Friendly_M22::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, creation_date), FPGA_Friendly_M22::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M22, score), FPGA_Friendly_M22::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M4(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M4, question_id), FPGA_Friendly_M4::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, title), FPGA_Friendly_M4::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, body), FPGA_Friendly_M4::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, tags), FPGA_Friendly_M4::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, programming_language), FPGA_Friendly_M4::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, creation_date), FPGA_Friendly_M4::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M4, score), FPGA_Friendly_M4::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M28(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M28, question_id), FPGA_Friendly_M28::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, title), FPGA_Friendly_M28::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, body), FPGA_Friendly_M28::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, tags), FPGA_Friendly_M28::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, programming_language), FPGA_Friendly_M28::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, creation_date), FPGA_Friendly_M28::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M28, score), FPGA_Friendly_M28::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M32(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M32, question_id), FPGA_Friendly_M32::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, title), FPGA_Friendly_M32::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, body), FPGA_Friendly_M32::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, tags), FPGA_Friendly_M32::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, programming_language), FPGA_Friendly_M32::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, creation_date), FPGA_Friendly_M32::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M32, score), FPGA_Friendly_M32::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M16(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M16, question_id), FPGA_Friendly_M16::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, title), FPGA_Friendly_M16::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, body), FPGA_Friendly_M16::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, tags), FPGA_Friendly_M16::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, programming_language), FPGA_Friendly_M16::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, creation_date), FPGA_Friendly_M16::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M16, score), FPGA_Friendly_M16::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M14(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M14, question_id), FPGA_Friendly_M14::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, title), FPGA_Friendly_M14::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, body), FPGA_Friendly_M14::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, tags), FPGA_Friendly_M14::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, programming_language), FPGA_Friendly_M14::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, creation_date), FPGA_Friendly_M14::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M14, score), FPGA_Friendly_M14::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M31(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M31, question_id), FPGA_Friendly_M31::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, title), FPGA_Friendly_M31::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, body), FPGA_Friendly_M31::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, tags), FPGA_Friendly_M31::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, programming_language), FPGA_Friendly_M31::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, creation_date), FPGA_Friendly_M31::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M31, score), FPGA_Friendly_M31::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M2(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M2, question_id), FPGA_Friendly_M2::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, title), FPGA_Friendly_M2::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, body), FPGA_Friendly_M2::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, tags), FPGA_Friendly_M2::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, programming_language), FPGA_Friendly_M2::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, creation_date), FPGA_Friendly_M2::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M2, score), FPGA_Friendly_M2::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M21(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M21, question_id), FPGA_Friendly_M21::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, title), FPGA_Friendly_M21::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, body), FPGA_Friendly_M21::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, tags), FPGA_Friendly_M21::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, programming_language), FPGA_Friendly_M21::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, creation_date), FPGA_Friendly_M21::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M21, score), FPGA_Friendly_M21::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M13(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M13, question_id), FPGA_Friendly_M13::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, title), FPGA_Friendly_M13::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, body), FPGA_Friendly_M13::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, tags), FPGA_Friendly_M13::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, programming_language), FPGA_Friendly_M13::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, creation_date), FPGA_Friendly_M13::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M13, score), FPGA_Friendly_M13::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M15(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M15, question_id), FPGA_Friendly_M15::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, title), FPGA_Friendly_M15::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, body), FPGA_Friendly_M15::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, tags), FPGA_Friendly_M15::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, programming_language), FPGA_Friendly_M15::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, creation_date), FPGA_Friendly_M15::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M15, score), FPGA_Friendly_M15::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M24(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M24, question_id), FPGA_Friendly_M24::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, title), FPGA_Friendly_M24::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, body), FPGA_Friendly_M24::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, tags), FPGA_Friendly_M24::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, programming_language), FPGA_Friendly_M24::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, creation_date), FPGA_Friendly_M24::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M24, score), FPGA_Friendly_M24::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M1(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M1, question_id), FPGA_Friendly_M1::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, title), FPGA_Friendly_M1::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, body), FPGA_Friendly_M1::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, tags), FPGA_Friendly_M1::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, programming_language), FPGA_Friendly_M1::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, creation_date), FPGA_Friendly_M1::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M1, score), FPGA_Friendly_M1::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M25(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M25, question_id), FPGA_Friendly_M25::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, title), FPGA_Friendly_M25::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, body), FPGA_Friendly_M25::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, tags), FPGA_Friendly_M25::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, programming_language), FPGA_Friendly_M25::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, creation_date), FPGA_Friendly_M25::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M25, score), FPGA_Friendly_M25::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M20(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M20, question_id), FPGA_Friendly_M20::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, title), FPGA_Friendly_M20::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, body), FPGA_Friendly_M20::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, tags), FPGA_Friendly_M20::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, programming_language), FPGA_Friendly_M20::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, creation_date), FPGA_Friendly_M20::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M20, score), FPGA_Friendly_M20::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M30(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M30, question_id), FPGA_Friendly_M30::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, title), FPGA_Friendly_M30::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, body), FPGA_Friendly_M30::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, tags), FPGA_Friendly_M30::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, programming_language), FPGA_Friendly_M30::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, creation_date), FPGA_Friendly_M30::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M30, score), FPGA_Friendly_M30::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M23(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M23, question_id), FPGA_Friendly_M23::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, title), FPGA_Friendly_M23::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, body), FPGA_Friendly_M23::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, tags), FPGA_Friendly_M23::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, programming_language), FPGA_Friendly_M23::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, creation_date), FPGA_Friendly_M23::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M23, score), FPGA_Friendly_M23::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M10(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M10, question_id), FPGA_Friendly_M10::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, title), FPGA_Friendly_M10::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, body), FPGA_Friendly_M10::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, tags), FPGA_Friendly_M10::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, programming_language), FPGA_Friendly_M10::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, creation_date), FPGA_Friendly_M10::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M10, score), FPGA_Friendly_M10::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M12(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M12, question_id), FPGA_Friendly_M12::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, title), FPGA_Friendly_M12::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, body), FPGA_Friendly_M12::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, tags), FPGA_Friendly_M12::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, programming_language), FPGA_Friendly_M12::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, creation_date), FPGA_Friendly_M12::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M12, score), FPGA_Friendly_M12::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M6(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M6, question_id), FPGA_Friendly_M6::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, title), FPGA_Friendly_M6::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, body), FPGA_Friendly_M6::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, tags), FPGA_Friendly_M6::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, programming_language), FPGA_Friendly_M6::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, creation_date), FPGA_Friendly_M6::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M6, score), FPGA_Friendly_M6::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M3(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M3, question_id), FPGA_Friendly_M3::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, title), FPGA_Friendly_M3::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, body), FPGA_Friendly_M3::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, tags), FPGA_Friendly_M3::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, programming_language), FPGA_Friendly_M3::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, creation_date), FPGA_Friendly_M3::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M3, score), FPGA_Friendly_M3::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M18(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M18, question_id), FPGA_Friendly_M18::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, title), FPGA_Friendly_M18::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, body), FPGA_Friendly_M18::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, tags), FPGA_Friendly_M18::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, programming_language), FPGA_Friendly_M18::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, creation_date), FPGA_Friendly_M18::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M18, score), FPGA_Friendly_M18::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M7(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M7, question_id), FPGA_Friendly_M7::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, title), FPGA_Friendly_M7::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, body), FPGA_Friendly_M7::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, tags), FPGA_Friendly_M7::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, programming_language), FPGA_Friendly_M7::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, creation_date), FPGA_Friendly_M7::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M7, score), FPGA_Friendly_M7::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M19(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M19, question_id), FPGA_Friendly_M19::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, title), FPGA_Friendly_M19::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, body), FPGA_Friendly_M19::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, tags), FPGA_Friendly_M19::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, programming_language), FPGA_Friendly_M19::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, creation_date), FPGA_Friendly_M19::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M19, score), FPGA_Friendly_M19::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M27(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M27, question_id), FPGA_Friendly_M27::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, title), FPGA_Friendly_M27::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, body), FPGA_Friendly_M27::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, tags), FPGA_Friendly_M27::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, programming_language), FPGA_Friendly_M27::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, creation_date), FPGA_Friendly_M27::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M27, score), FPGA_Friendly_M27::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M11(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M11, question_id), FPGA_Friendly_M11::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, title), FPGA_Friendly_M11::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, body), FPGA_Friendly_M11::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, tags), FPGA_Friendly_M11::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, programming_language), FPGA_Friendly_M11::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, creation_date), FPGA_Friendly_M11::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M11, score), FPGA_Friendly_M11::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M29(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M29, question_id), FPGA_Friendly_M29::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, title), FPGA_Friendly_M29::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, body), FPGA_Friendly_M29::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, tags), FPGA_Friendly_M29::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, programming_language), FPGA_Friendly_M29::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, creation_date), FPGA_Friendly_M29::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M29, score), FPGA_Friendly_M29::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M17(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M17, question_id), FPGA_Friendly_M17::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, title), FPGA_Friendly_M17::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, body), FPGA_Friendly_M17::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, tags), FPGA_Friendly_M17::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, programming_language), FPGA_Friendly_M17::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, creation_date), FPGA_Friendly_M17::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M17, score), FPGA_Friendly_M17::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M5(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M5, question_id), FPGA_Friendly_M5::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, title), FPGA_Friendly_M5::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, body), FPGA_Friendly_M5::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, tags), FPGA_Friendly_M5::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, programming_language), FPGA_Friendly_M5::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, creation_date), FPGA_Friendly_M5::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M5, score), FPGA_Friendly_M5::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M9(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M9, question_id), FPGA_Friendly_M9::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, title), FPGA_Friendly_M9::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, body), FPGA_Friendly_M9::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, tags), FPGA_Friendly_M9::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, programming_language), FPGA_Friendly_M9::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, creation_date), FPGA_Friendly_M9::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M9, score), FPGA_Friendly_M9::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M26(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M26, question_id), FPGA_Friendly_M26::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, title), FPGA_Friendly_M26::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, body), FPGA_Friendly_M26::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, tags), FPGA_Friendly_M26::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, programming_language), FPGA_Friendly_M26::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, creation_date), FPGA_Friendly_M26::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M26, score), FPGA_Friendly_M26::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}

inline void build_table_M8(std::vector<FieldEntry>& table, size_t base_offset, const std::string& prefix) {
    table.push_back({base_offset + OFFSET_OF(RawData_M8, question_id), FPGA_Friendly_M8::header_packed_start_question_id, FT_INT64_PACKED, 0, prefix + "question_id"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, title), FPGA_Friendly_M8::header_for_title, FT_REPEATED_STRING, 1, prefix + "title"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, body), FPGA_Friendly_M8::header_for_body, FT_REPEATED_STRING, 1, prefix + "body"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, tags), FPGA_Friendly_M8::header_for_tags, FT_REPEATED_STRING, 1, prefix + "tags"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, programming_language), FPGA_Friendly_M8::header_for_programming_language, FT_REPEATED_STRING, 1, prefix + "programming_language"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, creation_date), FPGA_Friendly_M8::header_for_creation_date, FT_REPEATED_STRING, 1, prefix + "creation_date"});
    table.push_back({base_offset + OFFSET_OF(RawData_M8, score), FPGA_Friendly_M8::header_packed_start_score, FT_INT32_PACKED, 0, prefix + "score"});
}


template <typename T> inline void build_table_generic(std::vector<FieldEntry>& table);

template <> inline void build_table_generic<RawData_M22>(std::vector<FieldEntry>& table) {
    build_table_M22(table, 0, "");
}

template <> inline void build_table_generic<RawData_M4>(std::vector<FieldEntry>& table) {
    build_table_M4(table, 0, "");
}

template <> inline void build_table_generic<RawData_M28>(std::vector<FieldEntry>& table) {
    build_table_M28(table, 0, "");
}

template <> inline void build_table_generic<RawData_M32>(std::vector<FieldEntry>& table) {
    build_table_M32(table, 0, "");
}

template <> inline void build_table_generic<RawData_M16>(std::vector<FieldEntry>& table) {
    build_table_M16(table, 0, "");
}

template <> inline void build_table_generic<RawData_M14>(std::vector<FieldEntry>& table) {
    build_table_M14(table, 0, "");
}

template <> inline void build_table_generic<RawData_M31>(std::vector<FieldEntry>& table) {
    build_table_M31(table, 0, "");
}

template <> inline void build_table_generic<RawData_M2>(std::vector<FieldEntry>& table) {
    build_table_M2(table, 0, "");
}

template <> inline void build_table_generic<RawData_M21>(std::vector<FieldEntry>& table) {
    build_table_M21(table, 0, "");
}

template <> inline void build_table_generic<RawData_M13>(std::vector<FieldEntry>& table) {
    build_table_M13(table, 0, "");
}

template <> inline void build_table_generic<RawData_M15>(std::vector<FieldEntry>& table) {
    build_table_M15(table, 0, "");
}

template <> inline void build_table_generic<RawData_M24>(std::vector<FieldEntry>& table) {
    build_table_M24(table, 0, "");
}

template <> inline void build_table_generic<RawData_M1>(std::vector<FieldEntry>& table) {
    build_table_M1(table, 0, "");
}

template <> inline void build_table_generic<RawData_M25>(std::vector<FieldEntry>& table) {
    build_table_M25(table, 0, "");
}

template <> inline void build_table_generic<RawData_M20>(std::vector<FieldEntry>& table) {
    build_table_M20(table, 0, "");
}

template <> inline void build_table_generic<RawData_M30>(std::vector<FieldEntry>& table) {
    build_table_M30(table, 0, "");
}

template <> inline void build_table_generic<RawData_M23>(std::vector<FieldEntry>& table) {
    build_table_M23(table, 0, "");
}

template <> inline void build_table_generic<RawData_M10>(std::vector<FieldEntry>& table) {
    build_table_M10(table, 0, "");
}

template <> inline void build_table_generic<RawData_M12>(std::vector<FieldEntry>& table) {
    build_table_M12(table, 0, "");
}

template <> inline void build_table_generic<RawData_M6>(std::vector<FieldEntry>& table) {
    build_table_M6(table, 0, "");
}

template <> inline void build_table_generic<RawData_M3>(std::vector<FieldEntry>& table) {
    build_table_M3(table, 0, "");
}

template <> inline void build_table_generic<RawData_M18>(std::vector<FieldEntry>& table) {
    build_table_M18(table, 0, "");
}

template <> inline void build_table_generic<RawData_M7>(std::vector<FieldEntry>& table) {
    build_table_M7(table, 0, "");
}

template <> inline void build_table_generic<RawData_M19>(std::vector<FieldEntry>& table) {
    build_table_M19(table, 0, "");
}

template <> inline void build_table_generic<RawData_M27>(std::vector<FieldEntry>& table) {
    build_table_M27(table, 0, "");
}

template <> inline void build_table_generic<RawData_M11>(std::vector<FieldEntry>& table) {
    build_table_M11(table, 0, "");
}

template <> inline void build_table_generic<RawData_M29>(std::vector<FieldEntry>& table) {
    build_table_M29(table, 0, "");
}

template <> inline void build_table_generic<RawData_M17>(std::vector<FieldEntry>& table) {
    build_table_M17(table, 0, "");
}

template <> inline void build_table_generic<RawData_M5>(std::vector<FieldEntry>& table) {
    build_table_M5(table, 0, "");
}

template <> inline void build_table_generic<RawData_M9>(std::vector<FieldEntry>& table) {
    build_table_M9(table, 0, "");
}

template <> inline void build_table_generic<RawData_M26>(std::vector<FieldEntry>& table) {
    build_table_M26(table, 0, "");
}

template <> inline void build_table_generic<RawData_M8>(std::vector<FieldEntry>& table) {
    build_table_M8(table, 0, "");
}

