
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <cstdlib>
#include <algorithm>
#include "../../workload.h"

#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x)   __builtin_expect(!!(x), 1)
    #define UNLIKELY(x) __builtin_expect(!!(x), 0)
    #define FORCE_INLINE __attribute__((always_inline)) inline
#else
    #define LIKELY(x)   (x)
    #define UNLIKELY(x) (x)
    #define FORCE_INLINE inline
#endif

class FPGA_Friendly_StackOverflowQuestion {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;

    uint64_t header_question_id = 0;
    uint64_t header_title = 0;
    uint64_t header_body = 0;
    uint64_t header_tags = 0;
    uint64_t header_programming_language = 0;
    uint64_t header_creation_date = 0;
    uint64_t header_score = 0;

    FPGA_Friendly_StackOverflowQuestion() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_question_id();
        reserve_title();
        reserve_body();
        reserve_tags();
        reserve_programming_language();
        reserve_creation_date();
        reserve_score();
    }

    void reserve_question_id() {
        uint64_t h = 0; uint32_t id = header_for_question_id; std::memcpy(&h, &id, 4);
        header_question_id = h;
    }
    inline void fill_question_id(Cursor& c, int64_t v) {
        if (v == 0) return;
        uint64_t h = header_question_id;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_title() {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title = h;
    }
    inline void fill_title(Cursor& c, const std::string& s) {
        if (s.empty()) return;
        uint64_t h = header_title;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_body() {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body = h;
    }
    inline void fill_body(Cursor& c, const std::string& s) {
        if (s.empty()) return;
        uint64_t h = header_body;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_tags() {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags = h;
    }
    inline void fill_tags(Cursor& c, const std::string& s) {
        if (s.empty()) return;
        uint64_t h = header_tags;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_programming_language() {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language = h;
    }
    inline void fill_programming_language(Cursor& c, const std::string& s) {
        if (s.empty()) return;
        uint64_t h = header_programming_language;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_creation_date() {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date = h;
    }
    inline void fill_creation_date(Cursor& c, const std::string& s) {
        if (s.empty()) return;
        uint64_t h = header_creation_date;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_score() {
        uint64_t h = 0; uint32_t id = header_for_score; std::memcpy(&h, &id, 4);
        header_score = h;
    }
    inline void fill_score(Cursor& c, int32_t v) {
        if (v == 0) return;
        uint64_t h = header_score;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M11() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M9() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M5() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M26() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M29() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M18() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M7() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M31() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M1 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M1() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M24() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M13 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M13() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M15() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M16() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M2 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M2() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M23() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M30 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M30() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M10() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M25() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M22() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M14() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M3() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M12() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M17() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M27() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M28 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M28() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M20() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M6() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M19() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M8() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M21() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M4 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M4() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr uint32_t header_for_rows = 261U;
    static constexpr uint32_t header_start_rows = 16777477U;
    static constexpr uint32_t header_end_rows   = 33554693U;

    std::vector<FPGA_Friendly_StackOverflowQuestion> shadow_rows;

    FPGA_Friendly_M32() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_rows(size_t count) { shadow_rows.resize(count); }
    inline void fill_start_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_rows, 4);
        c.ptr += 16;
    }
    inline void fill_end_rows(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_rows, 4);
        c.ptr += 16;
    }
};

// --------------------------------------------------------
// Auto-generated Setters (Appended)
// --------------------------------------------------------
#include "benchmark_data.h"

void run_fill_StackOverflowQuestion(Cursor& c, FPGA_Friendly_StackOverflowQuestion& wrapper, const RawData_StackOverflowQuestion& raw);
void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw);
void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw);
void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw);
void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw);
void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw);
void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw);
void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw);
void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw);
void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw);
void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw);
void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw);
void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw);
void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw);
void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw);
void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw);
void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw);
void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw);
void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw);
void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw);
void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw);
void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw);
void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw);
void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw);
void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw);
void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw);
void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw);
void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw);
void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw);
void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw);

inline void run_fill_StackOverflowQuestion(Cursor& c, FPGA_Friendly_StackOverflowQuestion& wrapper, const RawData_StackOverflowQuestion& raw) {
    wrapper.fill_question_id(c, raw.question_id);
    wrapper.fill_title(c, raw.title);
    wrapper.fill_body(c, raw.body);
    wrapper.fill_tags(c, raw.tags);
    wrapper.fill_programming_language(c, raw.programming_language);
    wrapper.fill_creation_date(c, raw.creation_date);
    wrapper.fill_score(c, raw.score);
}

inline void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

inline void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    for (size_t i = 0; i < raw.rows.size(); ++i) {
        wrapper.fill_start_rows(c);
        run_fill_StackOverflowQuestion(c, wrapper.shadow_rows[i], raw.rows[i]);
        wrapper.fill_end_rows(c);
    }
}

