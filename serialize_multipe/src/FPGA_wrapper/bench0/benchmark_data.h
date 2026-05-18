#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M40;
struct RawData_M16;
struct RawData_M53;
struct RawData_M18;
struct RawData_M54;
struct RawData_M20;
struct RawData_M38;
struct RawData_M2;
struct RawData_M6;
struct RawData_M41;
struct RawData_M55;
struct RawData_M7;
struct RawData_M22;
struct RawData_M9;
struct RawData_M19;
struct RawData_M43;
struct RawData_M47;
struct RawData_M51;
struct RawData_M13;
struct RawData_M46;
struct RawData_M5;
struct RawData_M33;
struct RawData_M39;
struct RawData_M49;
struct RawData_M44;
struct RawData_M14;
struct RawData_M27;
struct RawData_M34;
struct RawData_M35;
struct RawData_M29;
struct RawData_M3;
struct RawData_M31;
struct RawData_M57;
struct RawData_M24;
struct RawData_M12;
struct RawData_M8;
struct RawData_M17;
struct RawData_M50;
struct RawData_M45;
struct RawData_M4;
struct RawData_M32;
struct RawData_M37;
struct RawData_M26;
struct RawData_M28;
struct RawData_M56;
struct RawData_M23;
struct RawData_M11;
struct RawData_M15;
struct RawData_M48;
struct RawData_M42;
struct RawData_M1;
struct RawData_M30;
struct RawData_M36;
struct RawData_M25;
struct RawData_M52;
struct RawData_M21;
struct RawData_M10;

struct RawData_M40 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 67,
        E1_CONST_2 = 38,
        E1_CONST_3 = 10155,
        E1_CONST_4 = 78,
        E1_CONST_5 = 15,
    };
    int64_t f1;
    std::string f2;
    std::string f3;
    uint32_t f4;
    uint32_t f5;
    E1 f6;
    int64_t f7;
    int64_t f8;
};

struct RawData_M16 {
    uint32_t f1;
    std::string f2;
    std::vector<std::string> f3;
    std::string f4;
    int64_t f5;
    std::string f6;
    int64_t f7;
};

struct RawData_M53 {
    uint64_t f1;
};

struct RawData_M18 {
    std::string f1;
};

struct RawData_M54 {
    int64_t f1;
    uint64_t f2;
    uint64_t f3;
    int64_t f4;
    int64_t f5;
    std::string f6;
};

struct RawData_M20 {
    int64_t f1;
    int64_t f2;
};

struct RawData_M38 {
    bool f1;
    int64_t f2;
};

struct RawData_M2 {
    int64_t f1;
    std::string f2;
    int64_t f3;
    int64_t f4;
    std::string f5;
    std::string f6;
    std::string f7;
    int64_t f8;
    std::string f9;
    int64_t f10;
};

struct RawData_M6 {
    int64_t f1;
};

struct RawData_M41 {
    int64_t f1;
    std::string f2;
    int64_t f3;
    std::string f4;
    bool f5;
    int32_t f6;
    std::string f7;
};

struct RawData_M55 {
    uint64_t f1;
};

struct RawData_M7 {
    std::string f1;
    std::string f2;
    bool f3;
    bool f4;
};

struct RawData_M22 {
    int64_t f1;
    int64_t f2;
    int32_t f3;
    uint64_t f4;
    int64_t f5;
    int32_t f6;
    int64_t f7;
    std::vector<std::string> f8;
    std::string f9;
    std::string f10;
    int64_t f11;
    std::string f12;
};

struct RawData_M9 {
    int64_t f1;
    bool f2;
    std::vector<std::string> f3;
    std::string f4;
};

struct RawData_M19 {
    int64_t f1;
};

struct RawData_M43 {
    std::string f1;
    std::string f2;
    int64_t f3;
    std::vector<std::string> f4;
    int64_t f5;
    uint64_t f6;
    uint64_t f7;
    std::string f8;
    int64_t f9;
    int64_t f10;
    std::string f11;
};

struct RawData_M47 {
    int64_t f1;
};

struct RawData_M51 {
    std::string f1;
};

struct RawData_M13 {
    std::string f1;
    uint64_t f2;
    uint32_t f3;
    uint32_t f4;
    bool f5;
};

struct RawData_M46 {
    int32_t f1;
    int64_t f2;
    int64_t f3;
};

struct RawData_M5 {
    uint64_t f1;
};

struct RawData_M33 {
    int64_t f1;
    uint64_t f2;
    uint64_t f3;
    int32_t f4;
    std::string f5;
};

struct RawData_M39 {
    double f1;
    int64_t f2;
    std::string f3;
    int64_t f4;
};

struct RawData_M49 {
    uint64_t f1;
};

struct RawData_M44 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 37,
        E1_CONST_2 = 49,
        E1_CONST_3 = 88,
        E1_CONST_4 = 120,
        E1_CONST_5 = 125,
    };
    int64_t f1;
    E1 f2;
    int64_t f3;
    uint64_t f4;
    std::string f5;
    uint32_t f6;
    int32_t f7;
    int64_t f8;
    std::string f9;
};

struct RawData_M14 {
    int64_t f1;
    double f2;
    bool f3;
    int64_t f4;
};

struct RawData_M27 {
    std::string f1;
};

struct RawData_M34 {
    uint64_t f1;
};

struct RawData_M35 {
    std::string f1;
    std::string f2;
    int32_t f3;
    std::vector<std::string> f4;
    std::string f5;
    std::string f6;
    std::string f7;
    std::string f8;
    std::string f9;
};

struct RawData_M29 {
    int64_t f1;
    uint64_t f2;
    uint64_t f3;
    bool f4;
    bool f5;
    int64_t f6;
    int64_t f7;
    bool f8;
};

struct RawData_M3 {
    int64_t f1;
};

struct RawData_M31 {
    uint64_t f1;
};

struct RawData_M57 {
    int64_t f1;
    uint32_t f2;
    std::string f3;
    int64_t f4;
    int64_t f5;
};

struct RawData_M24 {
    std::string f1;
    std::string f2;
    bool f3;
    std::string f4;
    std::string f5;
    uint64_t f6;
    uint64_t f7;
    int64_t f8;
    std::string f9;
    uint64_t f10;
    int64_t f11;
    uint64_t f12;
};

struct RawData_M12 {
    int32_t f1;
    int32_t f2;
};

struct RawData_M8 {
    std::string f1;
    RawData_M9 f2;
    bool f3;
    uint64_t f4;
};

struct RawData_M17 {
    RawData_M18 f1;
    RawData_M19 f2;
    int64_t f3;
};

struct RawData_M50 {
    std::string f1;
    uint64_t f2;
    RawData_M51 f3;
    int64_t f4;
    std::vector<std::string> f5;
    int64_t f6;
};

struct RawData_M45 {
    int32_t f1;
    RawData_M46 f2;
};

struct RawData_M4 {
    RawData_M5 f1;
    RawData_M6 f2;
    int64_t f3;
};

struct RawData_M32 {
    RawData_M33 f1;
    uint64_t f2;
};

struct RawData_M37 {
    int64_t f1;
    RawData_M38 f2;
    RawData_M39 f3;
};

struct RawData_M26 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 65,
        E1_CONST_2 = 8,
        E1_CONST_3 = 78,
        E1_CONST_4 = 110,
        E1_CONST_5 = 87,
    };
    uint64_t f1;
    E1 f2;
    RawData_M27 f3;
};

struct RawData_M28 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 37,
        E1_CONST_2 = 43,
        E1_CONST_3 = 76,
        E1_CONST_4 = 26,
        E1_CONST_5 = 91,
    };
    std::string f1;
    RawData_M29 f2;
    int64_t f3;
    int64_t f4;
    int64_t f5;
    std::string f6;
    E1 f7;
    uint32_t f8;
    std::string f9;
    bool f10;
};

struct RawData_M56 {
    RawData_M57 f1;
    uint32_t f2;
};

struct RawData_M23 {
    int64_t f1;
    RawData_M24 f2;
};

struct RawData_M11 {
    RawData_M12 f1;
    std::string f2;
};

struct RawData_M15 {
    std::string f1;
    uint32_t f2;
    std::string f3;
    bool f4;
    std::string f5;
    int64_t f6;
    bool f7;
    std::string f8;
    RawData_M16 f9;
    RawData_M17 f10;
    std::string f11;
    RawData_M20 f12;
    bool f13;
};

struct RawData_M48 {
    std::string f1;
    double f2;
    int64_t f3;
    std::string f4;
    RawData_M49 f5;
    RawData_M50 f6;
    std::string f7;
    uint64_t f8;
};

struct RawData_M42 {
    std::string f1;
    std::string f2;
    uint64_t f3;
    int64_t f4;
    int64_t f5;
    int64_t f6;
    RawData_M43 f7;
    int64_t f8;
    RawData_M44 f9;
    RawData_M45 f10;
    double f11;
    bool f12;
    std::string f13;
    RawData_M47 f14;
    int64_t f15;
    std::string f16;
};

struct RawData_M1 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 10,
        E1_CONST_2 = 13,
        E1_CONST_3 = 26,
        E1_CONST_4 = 59,
        E1_CONST_5 = 28,
    };
    enum E2 {
        E2_UNSPECIFIED = 0,
        E2_CONST_1 = 9,
        E2_CONST_2 = 44,
        E2_CONST_3 = 110,
        E2_CONST_4 = 29,
        E2_CONST_5 = 95,
    };
    RawData_M2 f1;
    E1 f2;
    int64_t f3;
    int32_t f4;
    uint64_t f5;
    RawData_M3 f6;
    int64_t f7;
    uint64_t f8;
    uint32_t f9;
    bool f10;
    uint64_t f11;
    E2 f12;
    RawData_M4 f13;
    uint64_t f14;
    double f15;
    RawData_M7 f16;
    RawData_M8 f17;
};

struct RawData_M30 {
    RawData_M31 f1;
    RawData_M32 f2;
    RawData_M34 f3;
    bool f4;
    int64_t f5;
    bool f6;
    std::vector<std::string> f7;
    int64_t f8;
    std::string f9;
    uint64_t f10;
    int64_t f11;
    std::string f12;
    std::string f13;
    RawData_M35 f14;
};

struct RawData_M36 {
    int64_t f1;
    RawData_M37 f2;
    std::string f3;
    int32_t f4;
    int64_t f5;
    bool f6;
    int64_t f7;
    RawData_M40 f8;
    double f9;
    bool f10;
    double f11;
    int64_t f12;
    RawData_M41 f13;
    int64_t f14;
    uint64_t f15;
};

struct RawData_M25 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 74,
        E1_CONST_2 = 79,
        E1_CONST_3 = 18,
        E1_CONST_4 = 116,
        E1_CONST_5 = 55,
    };
    uint32_t f1;
    uint64_t f2;
    uint64_t f3;
    double f4;
    std::string f5;
    RawData_M26 f6;
    bool f7;
    std::string f8;
    std::string f9;
    std::string f10;
    bool f11;
    RawData_M28 f12;
    E1 f13;
};

struct RawData_M52 {
    int64_t f1;
    std::string f2;
    int64_t f3;
    uint32_t f4;
    int64_t f5;
    int64_t f6;
    uint64_t f7;
    RawData_M53 f8;
    RawData_M54 f9;
    std::string f10;
    int64_t f11;
    RawData_M55 f12;
    RawData_M56 f13;
};

struct RawData_M21 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 68,
        E1_CONST_2 = 43,
        E1_CONST_3 = 78,
        E1_CONST_4 = 79,
        E1_CONST_5 = 56,
    };
    uint64_t f1;
    int64_t f2;
    uint64_t f3;
    std::string f4;
    RawData_M22 f5;
    uint64_t f6;
    RawData_M23 f7;
    std::string f8;
    E1 f9;
    int64_t f10;
    int64_t f11;
    int32_t f12;
    std::vector<std::string> f13;
    std::string f14;
};

struct RawData_M10 {
    int32_t f1;
    RawData_M11 f2;
    RawData_M13 f3;
    int64_t f4;
    RawData_M14 f5;
    std::string f6;
    uint64_t f7;
    uint64_t f8;
    int32_t f9;
    uint64_t f10;
};

RawData_M40 prepare_M40_data();
RawData_M16 prepare_M16_data();
RawData_M53 prepare_M53_data();
RawData_M18 prepare_M18_data();
RawData_M54 prepare_M54_data();
RawData_M20 prepare_M20_data();
RawData_M38 prepare_M38_data();
RawData_M2 prepare_M2_data();
RawData_M6 prepare_M6_data();
RawData_M41 prepare_M41_data();
RawData_M55 prepare_M55_data();
RawData_M7 prepare_M7_data();
RawData_M22 prepare_M22_data();
RawData_M9 prepare_M9_data();
RawData_M19 prepare_M19_data();
RawData_M43 prepare_M43_data();
RawData_M47 prepare_M47_data();
RawData_M51 prepare_M51_data();
RawData_M13 prepare_M13_data();
RawData_M46 prepare_M46_data();
RawData_M5 prepare_M5_data();
RawData_M33 prepare_M33_data();
RawData_M39 prepare_M39_data();
RawData_M49 prepare_M49_data();
RawData_M44 prepare_M44_data();
RawData_M14 prepare_M14_data();
RawData_M27 prepare_M27_data();
RawData_M34 prepare_M34_data();
RawData_M35 prepare_M35_data();
RawData_M29 prepare_M29_data();
RawData_M3 prepare_M3_data();
RawData_M31 prepare_M31_data();
RawData_M57 prepare_M57_data();
RawData_M24 prepare_M24_data();
RawData_M12 prepare_M12_data();
RawData_M8 prepare_M8_data();
RawData_M17 prepare_M17_data();
RawData_M50 prepare_M50_data();
RawData_M45 prepare_M45_data();
RawData_M4 prepare_M4_data();
RawData_M32 prepare_M32_data();
RawData_M37 prepare_M37_data();
RawData_M26 prepare_M26_data();
RawData_M28 prepare_M28_data();
RawData_M56 prepare_M56_data();
RawData_M23 prepare_M23_data();
RawData_M11 prepare_M11_data();
RawData_M15 prepare_M15_data();
RawData_M48 prepare_M48_data();
RawData_M42 prepare_M42_data();
RawData_M1 prepare_M1_data();
RawData_M30 prepare_M30_data();
RawData_M36 prepare_M36_data();
RawData_M25 prepare_M25_data();
RawData_M52 prepare_M52_data();
RawData_M21 prepare_M21_data();
RawData_M10 prepare_M10_data();

inline RawData_M40 prepare_M40_data() {
    RawData_M40 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = "test_str";
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = RawData_M40::E1_UNSPECIFIED;
    d.f7 = 1;
    d.f8 = 1;
    return d;
}

inline RawData_M16 prepare_M16_data() {
    RawData_M16 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3.push_back("test_str");
    d.f3.push_back("test_str");
    d.f4 = "test_str";
    d.f5 = 1;
    d.f6 = "test_str";
    d.f7 = 1;
    return d;
}

inline RawData_M53 prepare_M53_data() {
    RawData_M53 d;
    d.f1 = 1;
    return d;
}

inline RawData_M18 prepare_M18_data() {
    RawData_M18 d;
    d.f1 = "test_str";
    return d;
}

inline RawData_M54 prepare_M54_data() {
    RawData_M54 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = "test_str";
    return d;
}

inline RawData_M20 prepare_M20_data() {
    RawData_M20 d;
    d.f1 = 1;
    d.f2 = 1;
    return d;
}

inline RawData_M38 prepare_M38_data() {
    RawData_M38 d;
    d.f1 = true;
    d.f2 = 1;
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = "test_str";
    d.f6 = "test_str";
    d.f7 = "test_str";
    d.f8 = 1;
    d.f9 = "test_str";
    d.f10 = 1;
    return d;
}

inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.f1 = 1;
    return d;
}

inline RawData_M41 prepare_M41_data() {
    RawData_M41 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = "test_str";
    d.f5 = true;
    d.f6 = 1;
    d.f7 = "test_str";
    return d;
}

inline RawData_M55 prepare_M55_data() {
    RawData_M55 d;
    d.f1 = 1;
    return d;
}

inline RawData_M7 prepare_M7_data() {
    RawData_M7 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = true;
    d.f4 = true;
    return d;
}

inline RawData_M22 prepare_M22_data() {
    RawData_M22 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = 1;
    d.f8.push_back("test_str");
    d.f8.push_back("test_str");
    d.f8.push_back("test_str");
    d.f9 = "test_str";
    d.f10 = "test_str";
    d.f11 = 1;
    d.f12 = "test_str";
    return d;
}

inline RawData_M9 prepare_M9_data() {
    RawData_M9 d;
    d.f1 = 1;
    d.f2 = true;
    d.f3.push_back("test_str");
    d.f3.push_back("test_str");
    d.f3.push_back("test_str");
    d.f3.push_back("test_str");
    d.f4 = "test_str";
    return d;
}

inline RawData_M19 prepare_M19_data() {
    RawData_M19 d;
    d.f1 = 1;
    return d;
}

inline RawData_M43 prepare_M43_data() {
    RawData_M43 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4.push_back("test_str");
    d.f4.push_back("test_str");
    d.f4.push_back("test_str");
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = "test_str";
    d.f9 = 1;
    d.f10 = 1;
    d.f11 = "test_str";
    return d;
}

inline RawData_M47 prepare_M47_data() {
    RawData_M47 d;
    d.f1 = 1;
    return d;
}

inline RawData_M51 prepare_M51_data() {
    RawData_M51 d;
    d.f1 = "test_str";
    return d;
}

inline RawData_M13 prepare_M13_data() {
    RawData_M13 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = true;
    return d;
}

inline RawData_M46 prepare_M46_data() {
    RawData_M46 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    return d;
}

inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.f1 = 1;
    return d;
}

inline RawData_M33 prepare_M33_data() {
    RawData_M33 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = "test_str";
    return d;
}

inline RawData_M39 prepare_M39_data() {
    RawData_M39 d;
    d.f1 = 3.14;
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = 1;
    return d;
}

inline RawData_M49 prepare_M49_data() {
    RawData_M49 d;
    d.f1 = 1;
    return d;
}

inline RawData_M44 prepare_M44_data() {
    RawData_M44 d;
    d.f1 = 1;
    d.f2 = RawData_M44::E1_UNSPECIFIED;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = "test_str";
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = "test_str";
    return d;
}

inline RawData_M14 prepare_M14_data() {
    RawData_M14 d;
    d.f1 = 1;
    d.f2 = 3.14;
    d.f3 = true;
    d.f4 = 1;
    return d;
}

inline RawData_M27 prepare_M27_data() {
    RawData_M27 d;
    d.f1 = "test_str";
    return d;
}

inline RawData_M34 prepare_M34_data() {
    RawData_M34 d;
    d.f1 = 1;
    return d;
}

inline RawData_M35 prepare_M35_data() {
    RawData_M35 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4.push_back("test_str");
    d.f4.push_back("test_str");
    d.f4.push_back("test_str");
    d.f4.push_back("test_str");
    d.f5 = "test_str";
    d.f6 = "test_str";
    d.f7 = "test_str";
    d.f8 = "test_str";
    d.f9 = "test_str";
    return d;
}

inline RawData_M29 prepare_M29_data() {
    RawData_M29 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = true;
    d.f5 = true;
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = true;
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = 1;
    return d;
}

inline RawData_M31 prepare_M31_data() {
    RawData_M31 d;
    d.f1 = 1;
    return d;
}

inline RawData_M57 prepare_M57_data() {
    RawData_M57 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = 1;
    d.f5 = 1;
    return d;
}

inline RawData_M24 prepare_M24_data() {
    RawData_M24 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = true;
    d.f4 = "test_str";
    d.f5 = "test_str";
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = "test_str";
    d.f10 = 1;
    d.f11 = 1;
    d.f12 = 1;
    return d;
}

inline RawData_M12 prepare_M12_data() {
    RawData_M12 d;
    d.f1 = 1;
    d.f2 = 1;
    return d;
}

inline RawData_M8 prepare_M8_data() {
    RawData_M8 d;
    d.f1 = "test_str";
    d.f2 = prepare_M9_data();
    d.f3 = true;
    d.f4 = 1;
    return d;
}

inline RawData_M17 prepare_M17_data() {
    RawData_M17 d;
    d.f1 = prepare_M18_data();
    d.f2 = prepare_M19_data();
    d.f3 = 1;
    return d;
}

inline RawData_M50 prepare_M50_data() {
    RawData_M50 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = prepare_M51_data();
    d.f4 = 1;
    d.f5.push_back("test_str");
    d.f5.push_back("test_str");
    d.f6 = 1;
    return d;
}

inline RawData_M45 prepare_M45_data() {
    RawData_M45 d;
    d.f1 = 1;
    d.f2 = prepare_M46_data();
    return d;
}

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = prepare_M5_data();
    d.f2 = prepare_M6_data();
    d.f3 = 1;
    return d;
}

inline RawData_M32 prepare_M32_data() {
    RawData_M32 d;
    d.f1 = prepare_M33_data();
    d.f2 = 1;
    return d;
}

inline RawData_M37 prepare_M37_data() {
    RawData_M37 d;
    d.f1 = 1;
    d.f2 = prepare_M38_data();
    d.f3 = prepare_M39_data();
    return d;
}

inline RawData_M26 prepare_M26_data() {
    RawData_M26 d;
    d.f1 = 1;
    d.f2 = RawData_M26::E1_UNSPECIFIED;
    d.f3 = prepare_M27_data();
    return d;
}

inline RawData_M28 prepare_M28_data() {
    RawData_M28 d;
    d.f1 = "test_str";
    d.f2 = prepare_M29_data();
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = "test_str";
    d.f7 = RawData_M28::E1_UNSPECIFIED;
    d.f8 = 1;
    d.f9 = "test_str";
    d.f10 = true;
    return d;
}

inline RawData_M56 prepare_M56_data() {
    RawData_M56 d;
    d.f1 = prepare_M57_data();
    d.f2 = 1;
    return d;
}

inline RawData_M23 prepare_M23_data() {
    RawData_M23 d;
    d.f1 = 1;
    d.f2 = prepare_M24_data();
    return d;
}

inline RawData_M11 prepare_M11_data() {
    RawData_M11 d;
    d.f1 = prepare_M12_data();
    d.f2 = "test_str";
    return d;
}

inline RawData_M15 prepare_M15_data() {
    RawData_M15 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = true;
    d.f5 = "test_str";
    d.f6 = 1;
    d.f7 = true;
    d.f8 = "test_str";
    d.f9 = prepare_M16_data();
    d.f10 = prepare_M17_data();
    d.f11 = "test_str";
    d.f12 = prepare_M20_data();
    d.f13 = true;
    return d;
}

inline RawData_M48 prepare_M48_data() {
    RawData_M48 d;
    d.f1 = "test_str";
    d.f2 = 3.14;
    d.f3 = 1;
    d.f4 = "test_str";
    d.f5 = prepare_M49_data();
    d.f6 = prepare_M50_data();
    d.f7 = "test_str";
    d.f8 = 1;
    return d;
}

inline RawData_M42 prepare_M42_data() {
    RawData_M42 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = prepare_M43_data();
    d.f8 = 1;
    d.f9 = prepare_M44_data();
    d.f10 = prepare_M45_data();
    d.f11 = 3.14;
    d.f12 = true;
    d.f13 = "test_str";
    d.f14 = prepare_M47_data();
    d.f15 = 1;
    d.f16 = "test_str";
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = prepare_M2_data();
    d.f2 = RawData_M1::E1_UNSPECIFIED;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = prepare_M3_data();
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = true;
    d.f11 = 1;
    d.f12 = RawData_M1::E2_UNSPECIFIED;
    d.f13 = prepare_M4_data();
    d.f14 = 1;
    d.f15 = 3.14;
    d.f16 = prepare_M7_data();
    d.f17 = prepare_M8_data();
    return d;
}

inline RawData_M30 prepare_M30_data() {
    RawData_M30 d;
    d.f1 = prepare_M31_data();
    d.f2 = prepare_M32_data();
    d.f3 = prepare_M34_data();
    d.f4 = true;
    d.f5 = 1;
    d.f6 = true;
    d.f7.push_back("test_str");
    d.f7.push_back("test_str");
    d.f7.push_back("test_str");
    d.f7.push_back("test_str");
    d.f8 = 1;
    d.f9 = "test_str";
    d.f10 = 1;
    d.f11 = 1;
    d.f12 = "test_str";
    d.f13 = "test_str";
    d.f14 = prepare_M35_data();
    return d;
}

inline RawData_M36 prepare_M36_data() {
    RawData_M36 d;
    d.f1 = 1;
    d.f2 = prepare_M37_data();
    d.f3 = "test_str";
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = true;
    d.f7 = 1;
    d.f8 = prepare_M40_data();
    d.f9 = 3.14;
    d.f10 = true;
    d.f11 = 3.14;
    d.f12 = 1;
    d.f13 = prepare_M41_data();
    d.f14 = 1;
    d.f15 = 1;
    return d;
}

inline RawData_M25 prepare_M25_data() {
    RawData_M25 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 3.14;
    d.f5 = "test_str";
    d.f6 = prepare_M26_data();
    d.f7 = true;
    d.f8 = "test_str";
    d.f9 = "test_str";
    d.f10 = "test_str";
    d.f11 = true;
    d.f12 = prepare_M28_data();
    d.f13 = RawData_M25::E1_UNSPECIFIED;
    return d;
}

inline RawData_M52 prepare_M52_data() {
    RawData_M52 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = prepare_M53_data();
    d.f9 = prepare_M54_data();
    d.f10 = "test_str";
    d.f11 = 1;
    d.f12 = prepare_M55_data();
    d.f13 = prepare_M56_data();
    return d;
}

inline RawData_M21 prepare_M21_data() {
    RawData_M21 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = "test_str";
    d.f5 = prepare_M22_data();
    d.f6 = 1;
    d.f7 = prepare_M23_data();
    d.f8 = "test_str";
    d.f9 = RawData_M21::E1_UNSPECIFIED;
    d.f10 = 1;
    d.f11 = 1;
    d.f12 = 1;
    d.f13.push_back("test_str");
    d.f13.push_back("test_str");
    d.f13.push_back("test_str");
    d.f13.push_back("test_str");
    d.f14 = "test_str";
    return d;
}

inline RawData_M10 prepare_M10_data() {
    RawData_M10 d;
    d.f1 = 1;
    d.f2 = prepare_M11_data();
    d.f3 = prepare_M13_data();
    d.f4 = 1;
    d.f5 = prepare_M14_data();
    d.f6 = "test_str";
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = 1;
    return d;
}

