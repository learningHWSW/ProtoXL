#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M14;
struct RawData_M16;
struct RawData_M24;
struct RawData_M8;
struct RawData_M6;
struct RawData_M26;
struct RawData_M2;
struct RawData_M12;
struct RawData_M18;
struct RawData_M22;
struct RawData_M4;
struct RawData_M11;
struct RawData_M20;
struct RawData_M13;
struct RawData_M15;
struct RawData_M23;
struct RawData_M7;
struct RawData_M25;
struct RawData_M1;
struct RawData_M17;
struct RawData_M21;
struct RawData_M3;
struct RawData_M10;
struct RawData_M5;
struct RawData_M19;
struct RawData_M9;

struct RawData_M14 {
    int32_t f1;
};

struct RawData_M16 {
    int32_t f1;
};

struct RawData_M24 {
    float f1;
    uint64_t f2;
    uint64_t f3;
    int32_t f4;
    float f5;
};

struct RawData_M8 {
    bool f1;
};

struct RawData_M6 {
    int32_t f1;
};

struct RawData_M26 {
    int32_t f1;
    float f2;
};

struct RawData_M2 {
    std::string f1;
    std::string f2;
    std::string f3;
};

struct RawData_M12 {
    std::vector<int32_t> f1;
    std::vector<int32_t> f2;
    std::string f3;
    int32_t f4;
    float f5;
    int32_t f6;
    bool f7;
};

struct RawData_M18 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 99,
        E1_CONST_2 = 37,
        E1_CONST_3 = 72,
        E1_CONST_4 = 10,
        E1_CONST_5 = 76,
    };
    int32_t f1;
    uint32_t f2;
    int32_t f3;
    int32_t f4;
    E1 f5;
};

struct RawData_M22 {
    std::string f1;
    int32_t f2;
    uint64_t f3;
    int32_t f4;
    uint32_t f5;
    bool f6;
    std::string f7;
    uint64_t f8;
};

struct RawData_M4 {
    float f1;
    int32_t f2;
};

struct RawData_M11 {
    uint32_t f1;
    float f2;
    float f3;
    int32_t f4;
    int32_t f5;
    float f6;
    bool f7;
};

struct RawData_M20 {
    std::string f1;
};

struct RawData_M13 {
    float f1;
    RawData_M14 f2;
    int32_t f3;
    std::string f4;
    std::string f5;
    std::string f6;
    bool f7;
    uint64_t f8;
    int32_t f9;
};

struct RawData_M15 {
    int32_t f1;
    RawData_M16 f2;
    int32_t f3;
    int32_t f4;
    uint32_t f5;
};

struct RawData_M23 {
    RawData_M24 f1;
    double f2;
    std::string f3;
    bool f4;
    int64_t f5;
    std::string f6;
    int32_t f7;
    int32_t f8;
    float f9;
    int32_t f10;
};

struct RawData_M7 {
    RawData_M8 f1;
    std::string f2;
};

struct RawData_M25 {
    int32_t f1;
    int32_t f2;
    std::string f3;
    int32_t f4;
    int32_t f5;
    int32_t f6;
    std::string f7;
    int32_t f8;
    uint32_t f9;
    double f10;
    bool f11;
    RawData_M26 f12;
};

struct RawData_M1 {
    std::string f1;
    RawData_M2 f2;
    std::string f3;
    float f4;
    float f5;
    uint32_t f6;
    int64_t f7;
    int32_t f8;
    int64_t f9;
    bool f10;
    int64_t f11;
};

struct RawData_M17 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 96,
        E1_CONST_2 = 12,
        E1_CONST_3 = 46,
        E1_CONST_4 = 85,
        E1_CONST_5 = 4662,
    };
    uint64_t f1;
    float f2;
    E1 f3;
    std::vector<std::string> f4;
    std::string f5;
    bool f6;
    std::string f7;
    RawData_M18 f8;
};

struct RawData_M21 {
    RawData_M22 f1;
    uint64_t f2;
    std::string f3;
};

struct RawData_M3 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 8,
        E1_CONST_2 = 108,
        E1_CONST_3 = 110,
        E1_CONST_4 = 16,
        E1_CONST_5 = 123,
    };
    uint32_t f1;
    int32_t f2;
    std::string f3;
    float f4;
    float f5;
    std::string f6;
    std::string f7;
    E1 f8;
    RawData_M4 f9;
    float f10;
    std::string f11;
};

struct RawData_M10 {
    RawData_M11 f1;
    uint64_t f2;
};

struct RawData_M5 {
    int64_t f1;
    int32_t f2;
    float f3;
    int32_t f4;
    bool f5;
    uint64_t f6;
    int32_t f7;
    int64_t f8;
    int64_t f9;
    float f10;
    bool f11;
    RawData_M6 f12;
    int32_t f13;
    RawData_M7 f14;
};

struct RawData_M19 {
    int32_t f1;
    bool f2;
    std::string f3;
    bool f4;
    int32_t f5;
    RawData_M20 f6;
    int32_t f7;
    uint64_t f8;
    uint64_t f9;
    RawData_M21 f10;
    float f11;
    float f12;
    std::string f13;
    int32_t f14;
};

struct RawData_M9 {
    std::vector<uint32_t> f1;
    RawData_M10 f2;
    std::string f3;
    float f4;
    RawData_M12 f5;
    int32_t f6;
    std::string f7;
    int32_t f8;
    float f9;
    bool f10;
    float f11;
    int64_t f12;
    float f13;
    int64_t f14;
};

RawData_M14 prepare_M14_data();
RawData_M16 prepare_M16_data();
RawData_M24 prepare_M24_data();
RawData_M8 prepare_M8_data();
RawData_M6 prepare_M6_data();
RawData_M26 prepare_M26_data();
RawData_M2 prepare_M2_data();
RawData_M12 prepare_M12_data();
RawData_M18 prepare_M18_data();
RawData_M22 prepare_M22_data();
RawData_M4 prepare_M4_data();
RawData_M11 prepare_M11_data();
RawData_M20 prepare_M20_data();
RawData_M13 prepare_M13_data();
RawData_M15 prepare_M15_data();
RawData_M23 prepare_M23_data();
RawData_M7 prepare_M7_data();
RawData_M25 prepare_M25_data();
RawData_M1 prepare_M1_data();
RawData_M17 prepare_M17_data();
RawData_M21 prepare_M21_data();
RawData_M3 prepare_M3_data();
RawData_M10 prepare_M10_data();
RawData_M5 prepare_M5_data();
RawData_M19 prepare_M19_data();
RawData_M9 prepare_M9_data();

inline RawData_M14 prepare_M14_data() {
    RawData_M14 d;
    d.f1 = 1;
    return d;
}
inline RawData_M16 prepare_M16_data() {
    RawData_M16 d;
    d.f1 = 1;
    return d;
}
inline RawData_M24 prepare_M24_data() {
    RawData_M24 d;
    d.f1 = 3.14;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 3.14;
    return d;
}
inline RawData_M8 prepare_M8_data() {
    RawData_M8 d;
    d.f1 = true;
    return d;
}
inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.f1 = 1;
    return d;
}
inline RawData_M26 prepare_M26_data() {
    RawData_M26 d;
    d.f1 = 1;
    d.f2 = 3.14;
    return d;
}
inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = "test_str";
    return d;
}
inline RawData_M12 prepare_M12_data() {
    RawData_M12 d;
    d.f1.push_back(1);
    d.f1.push_back(1);
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f3 = "test_str";
    d.f4 = 1;
    d.f5 = 3.14;
    d.f6 = 1;
    d.f7 = true;
    return d;
}
inline RawData_M18 prepare_M18_data() {
    RawData_M18 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = RawData_M18::E1_UNSPECIFIED;
    return d;
}
inline RawData_M22 prepare_M22_data() {
    RawData_M22 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = true;
    d.f7 = "test_str";
    d.f8 = 1;
    return d;
}
inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = 3.14;
    d.f2 = 1;
    return d;
}
inline RawData_M11 prepare_M11_data() {
    RawData_M11 d;
    d.f1 = 1;
    d.f2 = 3.14;
    d.f3 = 3.14;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = 3.14;
    d.f7 = true;
    return d;
}
inline RawData_M20 prepare_M20_data() {
    RawData_M20 d;
    d.f1 = "test_str";
    return d;
}
inline RawData_M13 prepare_M13_data() {
    RawData_M13 d;
    d.f1 = 3.14;
    d.f2 = prepare_M14_data();
    d.f3 = 1;
    d.f4 = "test_str";
    d.f5 = "test_str";
    d.f6 = "test_str";
    d.f7 = true;
    d.f8 = 1;
    d.f9 = 1;
    return d;
}
inline RawData_M15 prepare_M15_data() {
    RawData_M15 d;
    d.f1 = 1;
    d.f2 = prepare_M16_data();
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    return d;
}
inline RawData_M23 prepare_M23_data() {
    RawData_M23 d;
    d.f1 = prepare_M24_data();
    d.f2 = 3.14;
    d.f3 = "test_str";
    d.f4 = true;
    d.f5 = 1;
    d.f6 = "test_str";
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 3.14;
    d.f10 = 1;
    return d;
}
inline RawData_M7 prepare_M7_data() {
    RawData_M7 d;
    d.f1 = prepare_M8_data();
    d.f2 = "test_str";
    return d;
}
inline RawData_M25 prepare_M25_data() {
    RawData_M25 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = "test_str";
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = 3.14;
    d.f11 = true;
    d.f12 = prepare_M26_data();
    return d;
}
inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = "test_str";
    d.f2 = prepare_M2_data();
    d.f3 = "test_str";
    d.f4 = 3.14;
    d.f5 = 3.14;
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = true;
    d.f11 = 1;
    return d;
}
inline RawData_M17 prepare_M17_data() {
    RawData_M17 d;
    d.f1 = 1;
    d.f2 = 3.14;
    d.f3 = RawData_M17::E1_UNSPECIFIED;
    d.f4.push_back("test_str");
    d.f4.push_back("test_str");
    d.f5 = "test_str";
    d.f6 = true;
    d.f7 = "test_str";
    d.f8 = prepare_M18_data();
    return d;
}
inline RawData_M21 prepare_M21_data() {
    RawData_M21 d;
    d.f1 = prepare_M22_data();
    d.f2 = 1;
    d.f3 = "test_str";
    return d;
}
inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = 3.14;
    d.f5 = 3.14;
    d.f6 = "test_str";
    d.f7 = "test_str";
    d.f8 = RawData_M3::E1_UNSPECIFIED;
    d.f9 = prepare_M4_data();
    d.f10 = 3.14;
    d.f11 = "test_str";
    return d;
}
inline RawData_M10 prepare_M10_data() {
    RawData_M10 d;
    d.f1 = prepare_M11_data();
    d.f2 = 1;
    return d;
}
inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 3.14;
    d.f4 = 1;
    d.f5 = true;
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = 3.14;
    d.f11 = true;
    d.f12 = prepare_M6_data();
    d.f13 = 1;
    d.f14 = prepare_M7_data();
    return d;
}
inline RawData_M19 prepare_M19_data() {
    RawData_M19 d;
    d.f1 = 1;
    d.f2 = true;
    d.f3 = "test_str";
    d.f4 = true;
    d.f5 = 1;
    d.f6 = prepare_M20_data();
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = prepare_M21_data();
    d.f11 = 3.14;
    d.f12 = 3.14;
    d.f13 = "test_str";
    d.f14 = 1;
    return d;
}
inline RawData_M9 prepare_M9_data() {
    RawData_M9 d;
    d.f1.push_back(1);
    d.f1.push_back(1);
    d.f1.push_back(1);
    d.f1.push_back(1);
    d.f2 = prepare_M10_data();
    d.f3 = "test_str";
    d.f4 = 3.14;
    d.f5 = prepare_M12_data();
    d.f6 = 1;
    d.f7 = "test_str";
    d.f8 = 1;
    d.f9 = 3.14;
    d.f10 = true;
    d.f11 = 3.14;
    d.f12 = 1;
    d.f13 = 3.14;
    d.f14 = 1;
    return d;
}
