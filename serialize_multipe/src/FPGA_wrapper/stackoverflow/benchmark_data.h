#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_StackOverflowQuestion;
struct RawData_M21;
struct RawData_M14;
struct RawData_M19;
struct RawData_M3;
struct RawData_M13;
struct RawData_M1;
struct RawData_M26;
struct RawData_M30;
struct RawData_M32;
struct RawData_M28;
struct RawData_M4;
struct RawData_M5;
struct RawData_M16;
struct RawData_M12;
struct RawData_M2;
struct RawData_M15;
struct RawData_M23;
struct RawData_M6;
struct RawData_M17;
struct RawData_M27;
struct RawData_M25;
struct RawData_M11;
struct RawData_M7;
struct RawData_M22;
struct RawData_M20;
struct RawData_M31;
struct RawData_M18;
struct RawData_M29;
struct RawData_M8;
struct RawData_M10;
struct RawData_M9;
struct RawData_M24;

struct RawData_StackOverflowQuestion {
    int64_t question_id;
    std::string title;
    std::string body;
    std::string tags;
    std::string programming_language;
    std::string creation_date;
    int32_t score;
};

struct RawData_M21 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M14 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M19 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M3 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M13 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M1 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M26 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M30 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M32 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M28 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M4 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M5 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M16 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M12 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M2 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M15 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M23 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M6 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M17 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M27 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M25 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M11 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M7 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M22 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M20 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M31 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M18 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M29 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M8 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M10 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M9 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

struct RawData_M24 {
    std::vector<RawData_StackOverflowQuestion> rows;
};

RawData_StackOverflowQuestion prepare_StackOverflowQuestion_data();
RawData_M21 prepare_M21_data();
RawData_M14 prepare_M14_data();
RawData_M19 prepare_M19_data();
RawData_M3 prepare_M3_data();
RawData_M13 prepare_M13_data();
RawData_M1 prepare_M1_data();
RawData_M26 prepare_M26_data();
RawData_M30 prepare_M30_data();
RawData_M32 prepare_M32_data();
RawData_M28 prepare_M28_data();
RawData_M4 prepare_M4_data();
RawData_M5 prepare_M5_data();
RawData_M16 prepare_M16_data();
RawData_M12 prepare_M12_data();
RawData_M2 prepare_M2_data();
RawData_M15 prepare_M15_data();
RawData_M23 prepare_M23_data();
RawData_M6 prepare_M6_data();
RawData_M17 prepare_M17_data();
RawData_M27 prepare_M27_data();
RawData_M25 prepare_M25_data();
RawData_M11 prepare_M11_data();
RawData_M7 prepare_M7_data();
RawData_M22 prepare_M22_data();
RawData_M20 prepare_M20_data();
RawData_M31 prepare_M31_data();
RawData_M18 prepare_M18_data();
RawData_M29 prepare_M29_data();
RawData_M8 prepare_M8_data();
RawData_M10 prepare_M10_data();
RawData_M9 prepare_M9_data();
RawData_M24 prepare_M24_data();

inline RawData_StackOverflowQuestion prepare_StackOverflowQuestion_data() {
    RawData_StackOverflowQuestion d;
    d.question_id = 1;
    d.title = "test_str";
    d.body = "test_str";
    d.tags = "test_str";
    d.programming_language = "test_str";
    d.creation_date = "test_str";
    d.score = 1;
    return d;
}

inline RawData_M21 prepare_M21_data() {
    RawData_M21 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M14 prepare_M14_data() {
    RawData_M14 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M19 prepare_M19_data() {
    RawData_M19 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M13 prepare_M13_data() {
    RawData_M13 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M26 prepare_M26_data() {
    RawData_M26 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M30 prepare_M30_data() {
    RawData_M30 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M32 prepare_M32_data() {
    RawData_M32 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M28 prepare_M28_data() {
    RawData_M28 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M16 prepare_M16_data() {
    RawData_M16 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M12 prepare_M12_data() {
    RawData_M12 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M15 prepare_M15_data() {
    RawData_M15 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M23 prepare_M23_data() {
    RawData_M23 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M17 prepare_M17_data() {
    RawData_M17 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M27 prepare_M27_data() {
    RawData_M27 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M25 prepare_M25_data() {
    RawData_M25 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M11 prepare_M11_data() {
    RawData_M11 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M7 prepare_M7_data() {
    RawData_M7 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M22 prepare_M22_data() {
    RawData_M22 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M20 prepare_M20_data() {
    RawData_M20 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M31 prepare_M31_data() {
    RawData_M31 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M18 prepare_M18_data() {
    RawData_M18 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M29 prepare_M29_data() {
    RawData_M29 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M8 prepare_M8_data() {
    RawData_M8 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M10 prepare_M10_data() {
    RawData_M10 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M9 prepare_M9_data() {
    RawData_M9 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

inline RawData_M24 prepare_M24_data() {
    RawData_M24 d;
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    d.rows.push_back(prepare_StackOverflowQuestion_data());
    return d;
}

