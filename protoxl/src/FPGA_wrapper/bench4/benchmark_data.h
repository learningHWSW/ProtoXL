#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M4;
struct RawData_M34;
struct RawData_M5;
struct RawData_M24;
struct RawData_M15;
struct RawData_M14;
struct RawData_M9;
struct RawData_M42;
struct RawData_M20;
struct RawData_M10;
struct RawData_M46;
struct RawData_M28;
struct RawData_M29;
struct RawData_M38;
struct RawData_M33;
struct RawData_M16;
struct RawData_M3;
struct RawData_M23;
struct RawData_M13;
struct RawData_M8;
struct RawData_M41;
struct RawData_M19;
struct RawData_M45;
struct RawData_M27;
struct RawData_M37;
struct RawData_M32;
struct RawData_M2;
struct RawData_M22;
struct RawData_M12;
struct RawData_M7;
struct RawData_M40;
struct RawData_M18;
struct RawData_M44;
struct RawData_M26;
struct RawData_M36;
struct RawData_M31;
struct RawData_M1;
struct RawData_M21;
struct RawData_M11;
struct RawData_M6;
struct RawData_M39;
struct RawData_M17;
struct RawData_M43;
struct RawData_M25;
struct RawData_M35;
struct RawData_M30;

struct RawData_M4 {
    std::string f1;
    std::string f2;
    uint64_t f3;
    uint64_t f4;
    std::string f5;
};

struct RawData_M34 {
    int64_t f1;
};

struct RawData_M5 {
    std::string f1;
};

struct RawData_M24 {
    uint32_t f1;
    int32_t f2;
    int64_t f3;
    int32_t f4;
};

struct RawData_M15 {
    std::string f1;
    std::string f2;
    int64_t f3;
};

struct RawData_M14 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 5,
        E1_CONST_2 = 75,
        E1_CONST_3 = 110,
        E1_CONST_4 = 88,
        E1_CONST_5 = 60,
    };
    int64_t f1;
    bool f2;
    uint64_t f3;
    uint32_t f4;
    E1 f5;
};

struct RawData_M9 {
    std::string f1;
    std::string f2;
};

struct RawData_M42 {
    int32_t f1;
    bool f2;
    int32_t f3;
};

struct RawData_M20 {
    uint64_t f1;
};

struct RawData_M10 {
    int64_t f1;
    std::string f2;
    uint64_t f3;
};

struct RawData_M46 {
    bool f1;
    std::string f2;
    int32_t f3;
};

struct RawData_M28 {
    std::string f1;
    std::string f2;
    bool f3;
};

struct RawData_M29 {
    std::string f1;
};

struct RawData_M38 {
    std::string f1;
    uint64_t f2;
};

struct RawData_M33 {
    int32_t f1;
    std::string f2;
    std::string f3;
    std::string f4;
};

struct RawData_M16 {
    bool f1;
};

struct RawData_M3 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 67,
        E1_CONST_2 = 74,
        E1_CONST_3 = 78,
        E1_CONST_4 = 16,
        E1_CONST_5 = 26,
    };
    RawData_M4 f1;
    int64_t f2;
    bool f3;
    int32_t f4;
    E1 f5;
    bool f6;
    bool f7;
    bool f8;
    bool f9;
};

struct RawData_M23 {
    int32_t f1;
    RawData_M24 f2;
    int32_t f3;
    bool f4;
    std::string f5;
    uint32_t f6;
};

struct RawData_M13 {
    bool f1;
    RawData_M14 f2;
};

struct RawData_M8 {
    std::string f1;
    RawData_M9 f2;
};

struct RawData_M41 {
    int32_t f1;
    uint64_t f2;
    uint32_t f3;
    bool f4;
    std::string f5;
    std::string f6;
    RawData_M42 f7;
    bool f8;
    int32_t f9;
};

struct RawData_M19 {
    int32_t f1;
    RawData_M20 f2;
    std::string f3;
    int32_t f4;
};

struct RawData_M45 {
    bool f1;
    RawData_M46 f2;
};

struct RawData_M27 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 100,
        E1_CONST_2 = 4,
        E1_CONST_3 = 36,
        E1_CONST_4 = 79,
        E1_CONST_5 = 83,
    };
    int64_t f1;
    std::string f2;
    int32_t f3;
    E1 f4;
    RawData_M28 f5;
};

struct RawData_M37 {
    bool f1;
    int32_t f2;
    RawData_M38 f3;
};

struct RawData_M32 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 74,
        E1_CONST_2 = 50,
        E1_CONST_3 = 21,
        E1_CONST_4 = 55,
        E1_CONST_5 = 56,
    };
    uint64_t f1;
    RawData_M33 f2;
    E1 f3;
    uint64_t f4;
    bool f5;
    int64_t f6;
    RawData_M34 f7;
    int32_t f8;
};

struct RawData_M2 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 73,
        E1_CONST_2 = 9,
        E1_CONST_3 = 110,
        E1_CONST_4 = 51,
        E1_CONST_5 = 21,
    };
    E1 f1;
    int32_t f2;
    int32_t f3;
    double f4;
    std::string f5;
    int64_t f6;
    RawData_M3 f7;
    std::string f8;
};

struct RawData_M22 {
    bool f1;
    RawData_M23 f2;
    uint64_t f3;
    double f4;
};

struct RawData_M12 {
    std::string f1;
    std::string f2;
    int32_t f3;
    RawData_M13 f4;
    RawData_M15 f5;
};

struct RawData_M7 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 33,
        E1_CONST_2 = 67,
        E1_CONST_3 = 39,
        E1_CONST_4 = 115,
        E1_CONST_5 = 60,
    };
    RawData_M8 f1;
    int32_t f2;
    double f3;
    int64_t f4;
    uint64_t f5;
    E1 f6;
    bool f7;
    RawData_M10 f8;
};

struct RawData_M40 {
    RawData_M41 f1;
    int32_t f2;
    bool f3;
};

struct RawData_M18 {
    double f1;
    RawData_M19 f2;
    std::string f3;
};

struct RawData_M44 {
    int32_t f1;
    int32_t f2;
    std::string f3;
    RawData_M45 f4;
};

struct RawData_M26 {
    std::string f1;
    RawData_M27 f2;
};

struct RawData_M36 {
    std::string f1;
    int32_t f2;
    RawData_M37 f3;
};

struct RawData_M31 {
    std::string f1;
    int32_t f2;
    double f3;
    std::string f4;
    RawData_M32 f5;
    bool f6;
    uint64_t f7;
    int32_t f8;
    uint32_t f9;
};

struct RawData_M1 {
    std::string f1;
    std::string f2;
    int32_t f3;
    int32_t f4;
    RawData_M2 f5;
    int32_t f6;
    int32_t f7;
    std::string f8;
    int32_t f9;
    RawData_M5 f10;
    std::string f11;
};

struct RawData_M21 {
    int64_t f1;
    uint64_t f2;
    std::string f3;
    RawData_M22 f4;
    bool f5;
    std::string f6;
    uint64_t f7;
};

struct RawData_M11 {
    RawData_M12 f1;
    std::string f2;
    std::string f3;
    RawData_M16 f4;
    int32_t f5;
    int32_t f6;
    std::string f7;
    uint64_t f8;
    bool f9;
    bool f10;
    int32_t f11;
    int64_t f12;
    uint64_t f13;
};

struct RawData_M6 {
    bool f1;
    int32_t f2;
    bool f3;
    uint64_t f4;
    std::string f5;
    uint64_t f6;
    uint64_t f7;
    std::string f8;
    RawData_M7 f9;
    uint64_t f10;
    int32_t f11;
};

struct RawData_M39 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 65,
        E1_CONST_2 = 21,
        E1_CONST_3 = 24,
        E1_CONST_4 = 122,
        E1_CONST_5 = 63,
    };
    int64_t f1;
    std::string f2;
    bool f3;
    E1 f4;
    int64_t f5;
    std::string f6;
    std::string f7;
    std::string f8;
    RawData_M40 f9;
    double f10;
};

struct RawData_M17 {
    RawData_M18 f1;
    std::string f2;
    int64_t f3;
    std::string f4;
    uint64_t f5;
};

struct RawData_M43 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 103,
        E1_CONST_2 = 14,
        E1_CONST_3 = 113,
        E1_CONST_4 = 116,
        E1_CONST_5 = 26,
    };
    std::string f1;
    double f2;
    E1 f3;
    RawData_M44 f4;
    uint64_t f5;
};

struct RawData_M25 {
    std::string f1;
    RawData_M26 f2;
    uint64_t f3;
    uint64_t f4;
    RawData_M29 f5;
    int32_t f6;
    int32_t f7;
    uint64_t f8;
    double f9;
};

struct RawData_M35 {
    std::string f1;
    int32_t f2;
    int32_t f3;
    RawData_M36 f4;
    double f5;
};

struct RawData_M30 {
    int32_t f1;
    std::string f2;
    bool f3;
    std::string f4;
    uint64_t f5;
    std::string f6;
    std::string f7;
    uint32_t f8;
    std::string f9;
    std::string f10;
    RawData_M31 f11;
    uint64_t f12;
};

RawData_M4 prepare_M4_data();
RawData_M34 prepare_M34_data();
RawData_M5 prepare_M5_data();
RawData_M24 prepare_M24_data();
RawData_M15 prepare_M15_data();
RawData_M14 prepare_M14_data();
RawData_M9 prepare_M9_data();
RawData_M42 prepare_M42_data();
RawData_M20 prepare_M20_data();
RawData_M10 prepare_M10_data();
RawData_M46 prepare_M46_data();
RawData_M28 prepare_M28_data();
RawData_M29 prepare_M29_data();
RawData_M38 prepare_M38_data();
RawData_M33 prepare_M33_data();
RawData_M16 prepare_M16_data();
RawData_M3 prepare_M3_data();
RawData_M23 prepare_M23_data();
RawData_M13 prepare_M13_data();
RawData_M8 prepare_M8_data();
RawData_M41 prepare_M41_data();
RawData_M19 prepare_M19_data();
RawData_M45 prepare_M45_data();
RawData_M27 prepare_M27_data();
RawData_M37 prepare_M37_data();
RawData_M32 prepare_M32_data();
RawData_M2 prepare_M2_data();
RawData_M22 prepare_M22_data();
RawData_M12 prepare_M12_data();
RawData_M7 prepare_M7_data();
RawData_M40 prepare_M40_data();
RawData_M18 prepare_M18_data();
RawData_M44 prepare_M44_data();
RawData_M26 prepare_M26_data();
RawData_M36 prepare_M36_data();
RawData_M31 prepare_M31_data();
RawData_M1 prepare_M1_data();
RawData_M21 prepare_M21_data();
RawData_M11 prepare_M11_data();
RawData_M6 prepare_M6_data();
RawData_M39 prepare_M39_data();
RawData_M17 prepare_M17_data();
RawData_M43 prepare_M43_data();
RawData_M25 prepare_M25_data();
RawData_M35 prepare_M35_data();
RawData_M30 prepare_M30_data();

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = "test_str";
    return d;
}

inline RawData_M34 prepare_M34_data() {
    RawData_M34 d;
    d.f1 = 1;
    return d;
}

inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.f1 = "test_str";
    return d;
}

inline RawData_M24 prepare_M24_data() {
    RawData_M24 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    return d;
}

inline RawData_M15 prepare_M15_data() {
    RawData_M15 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = 1;
    return d;
}

inline RawData_M14 prepare_M14_data() {
    RawData_M14 d;
    d.f1 = 1;
    d.f2 = true;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = RawData_M14::E1_UNSPECIFIED;
    return d;
}

inline RawData_M9 prepare_M9_data() {
    RawData_M9 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    return d;
}

inline RawData_M42 prepare_M42_data() {
    RawData_M42 d;
    d.f1 = 1;
    d.f2 = true;
    d.f3 = 1;
    return d;
}

inline RawData_M20 prepare_M20_data() {
    RawData_M20 d;
    d.f1 = 1;
    return d;
}

inline RawData_M10 prepare_M10_data() {
    RawData_M10 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    return d;
}

inline RawData_M46 prepare_M46_data() {
    RawData_M46 d;
    d.f1 = true;
    d.f2 = "test_str";
    d.f3 = 1;
    return d;
}

inline RawData_M28 prepare_M28_data() {
    RawData_M28 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = true;
    return d;
}

inline RawData_M29 prepare_M29_data() {
    RawData_M29 d;
    d.f1 = "test_str";
    return d;
}

inline RawData_M38 prepare_M38_data() {
    RawData_M38 d;
    d.f1 = "test_str";
    d.f2 = 1;
    return d;
}

inline RawData_M33 prepare_M33_data() {
    RawData_M33 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = "test_str";
    d.f4 = "test_str";
    return d;
}

inline RawData_M16 prepare_M16_data() {
    RawData_M16 d;
    d.f1 = true;
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = prepare_M4_data();
    d.f2 = 1;
    d.f3 = true;
    d.f4 = 1;
    d.f5 = RawData_M3::E1_UNSPECIFIED;
    d.f6 = true;
    d.f7 = true;
    d.f8 = true;
    d.f9 = true;
    return d;
}

inline RawData_M23 prepare_M23_data() {
    RawData_M23 d;
    d.f1 = 1;
    d.f2 = prepare_M24_data();
    d.f3 = 1;
    d.f4 = true;
    d.f5 = "test_str";
    d.f6 = 1;
    return d;
}

inline RawData_M13 prepare_M13_data() {
    RawData_M13 d;
    d.f1 = true;
    d.f2 = prepare_M14_data();
    return d;
}

inline RawData_M8 prepare_M8_data() {
    RawData_M8 d;
    d.f1 = "test_str";
    d.f2 = prepare_M9_data();
    return d;
}

inline RawData_M41 prepare_M41_data() {
    RawData_M41 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = true;
    d.f5 = "test_str";
    d.f6 = "test_str";
    d.f7 = prepare_M42_data();
    d.f8 = true;
    d.f9 = 1;
    return d;
}

inline RawData_M19 prepare_M19_data() {
    RawData_M19 d;
    d.f1 = 1;
    d.f2 = prepare_M20_data();
    d.f3 = "test_str";
    d.f4 = 1;
    return d;
}

inline RawData_M45 prepare_M45_data() {
    RawData_M45 d;
    d.f1 = true;
    d.f2 = prepare_M46_data();
    return d;
}

inline RawData_M27 prepare_M27_data() {
    RawData_M27 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = RawData_M27::E1_UNSPECIFIED;
    d.f5 = prepare_M28_data();
    return d;
}

inline RawData_M37 prepare_M37_data() {
    RawData_M37 d;
    d.f1 = true;
    d.f2 = 1;
    d.f3 = prepare_M38_data();
    return d;
}

inline RawData_M32 prepare_M32_data() {
    RawData_M32 d;
    d.f1 = 1;
    d.f2 = prepare_M33_data();
    d.f3 = RawData_M32::E1_UNSPECIFIED;
    d.f4 = 1;
    d.f5 = true;
    d.f6 = 1;
    d.f7 = prepare_M34_data();
    d.f8 = 1;
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = RawData_M2::E1_UNSPECIFIED;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 3.14;
    d.f5 = "test_str";
    d.f6 = 1;
    d.f7 = prepare_M3_data();
    d.f8 = "test_str";
    return d;
}

inline RawData_M22 prepare_M22_data() {
    RawData_M22 d;
    d.f1 = true;
    d.f2 = prepare_M23_data();
    d.f3 = 1;
    d.f4 = 3.14;
    return d;
}

inline RawData_M12 prepare_M12_data() {
    RawData_M12 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = prepare_M13_data();
    d.f5 = prepare_M15_data();
    return d;
}

inline RawData_M7 prepare_M7_data() {
    RawData_M7 d;
    d.f1 = prepare_M8_data();
    d.f2 = 1;
    d.f3 = 3.14;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = RawData_M7::E1_UNSPECIFIED;
    d.f7 = true;
    d.f8 = prepare_M10_data();
    return d;
}

inline RawData_M40 prepare_M40_data() {
    RawData_M40 d;
    d.f1 = prepare_M41_data();
    d.f2 = 1;
    d.f3 = true;
    return d;
}

inline RawData_M18 prepare_M18_data() {
    RawData_M18 d;
    d.f1 = 3.14;
    d.f2 = prepare_M19_data();
    d.f3 = "test_str";
    return d;
}

inline RawData_M44 prepare_M44_data() {
    RawData_M44 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = prepare_M45_data();
    return d;
}

inline RawData_M26 prepare_M26_data() {
    RawData_M26 d;
    d.f1 = "test_str";
    d.f2 = prepare_M27_data();
    return d;
}

inline RawData_M36 prepare_M36_data() {
    RawData_M36 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = prepare_M37_data();
    return d;
}

inline RawData_M31 prepare_M31_data() {
    RawData_M31 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = 3.14;
    d.f4 = "test_str";
    d.f5 = prepare_M32_data();
    d.f6 = true;
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 1;
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = prepare_M2_data();
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = "test_str";
    d.f9 = 1;
    d.f10 = prepare_M5_data();
    d.f11 = "test_str";
    return d;
}

inline RawData_M21 prepare_M21_data() {
    RawData_M21 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = prepare_M22_data();
    d.f5 = true;
    d.f6 = "test_str";
    d.f7 = 1;
    return d;
}

inline RawData_M11 prepare_M11_data() {
    RawData_M11 d;
    d.f1 = prepare_M12_data();
    d.f2 = "test_str";
    d.f3 = "test_str";
    d.f4 = prepare_M16_data();
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = "test_str";
    d.f8 = 1;
    d.f9 = true;
    d.f10 = true;
    d.f11 = 1;
    d.f12 = 1;
    d.f13 = 1;
    return d;
}

inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.f1 = true;
    d.f2 = 1;
    d.f3 = true;
    d.f4 = 1;
    d.f5 = "test_str";
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = "test_str";
    d.f9 = prepare_M7_data();
    d.f10 = 1;
    d.f11 = 1;
    return d;
}

inline RawData_M39 prepare_M39_data() {
    RawData_M39 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = true;
    d.f4 = RawData_M39::E1_UNSPECIFIED;
    d.f5 = 1;
    d.f6 = "test_str";
    d.f7 = "test_str";
    d.f8 = "test_str";
    d.f9 = prepare_M40_data();
    d.f10 = 3.14;
    return d;
}

inline RawData_M17 prepare_M17_data() {
    RawData_M17 d;
    d.f1 = prepare_M18_data();
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = "test_str";
    d.f5 = 1;
    return d;
}

inline RawData_M43 prepare_M43_data() {
    RawData_M43 d;
    d.f1 = "test_str";
    d.f2 = 3.14;
    d.f3 = RawData_M43::E1_UNSPECIFIED;
    d.f4 = prepare_M44_data();
    d.f5 = 1;
    return d;
}

inline RawData_M25 prepare_M25_data() {
    RawData_M25 d;
    d.f1 = "test_str";
    d.f2 = prepare_M26_data();
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = prepare_M29_data();
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 3.14;
    return d;
}

inline RawData_M35 prepare_M35_data() {
    RawData_M35 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = prepare_M36_data();
    d.f5 = 3.14;
    return d;
}

inline RawData_M30 prepare_M30_data() {
    RawData_M30 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = true;
    d.f4 = "test_str";
    d.f5 = 1;
    d.f6 = "test_str";
    d.f7 = "test_str";
    d.f8 = 1;
    d.f9 = "test_str";
    d.f10 = "test_str";
    d.f11 = prepare_M31_data();
    d.f12 = 1;
    return d;
}

