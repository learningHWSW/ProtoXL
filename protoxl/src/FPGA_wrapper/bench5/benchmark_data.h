#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M35;
struct RawData_M53;
struct RawData_M15;
struct RawData_M93;
struct RawData_M49;
struct RawData_M60;
struct RawData_M7;
struct RawData_M67;
struct RawData_M91;
struct RawData_M16;
struct RawData_M47;
struct RawData_M61;
struct RawData_M66;
struct RawData_M81;
struct RawData_M8;
struct RawData_M76;
struct RawData_M22;
struct RawData_M89;
struct RawData_M26;
struct RawData_M36;
struct RawData_M21;
struct RawData_M77;
struct RawData_M95;
struct RawData_M65;
struct RawData_M74;
struct RawData_M42;
struct RawData_M3;
struct RawData_M75;
struct RawData_M58;
struct RawData_M33;
struct RawData_M41;
struct RawData_M32;
struct RawData_M28;
struct RawData_M46;
struct RawData_M87;
struct RawData_M11;
struct RawData_M45;
struct RawData_M83;
struct RawData_M71;
struct RawData_M63;
struct RawData_M25;
struct RawData_M5;
struct RawData_M27;
struct RawData_M52;
struct RawData_M14;
struct RawData_M59;
struct RawData_M90;
struct RawData_M80;
struct RawData_M88;
struct RawData_M20;
struct RawData_M94;
struct RawData_M73;
struct RawData_M57;
struct RawData_M40;
struct RawData_M31;
struct RawData_M86;
struct RawData_M10;
struct RawData_M44;
struct RawData_M70;
struct RawData_M62;
struct RawData_M4;
struct RawData_M24;
struct RawData_M51;
struct RawData_M13;
struct RawData_M79;
struct RawData_M19;
struct RawData_M92;
struct RawData_M56;
struct RawData_M39;
struct RawData_M30;
struct RawData_M85;
struct RawData_M9;
struct RawData_M69;
struct RawData_M2;
struct RawData_M50;
struct RawData_M78;
struct RawData_M18;
struct RawData_M55;
struct RawData_M38;
struct RawData_M29;
struct RawData_M84;
struct RawData_M6;
struct RawData_M68;
struct RawData_M48;
struct RawData_M72;
struct RawData_M17;
struct RawData_M54;
struct RawData_M37;
struct RawData_M23;
struct RawData_M82;
struct RawData_M1;
struct RawData_M64;
struct RawData_M43;
struct RawData_M12;
struct RawData_M34;

struct RawData_M35 {
    uint64_t f1;
};

struct RawData_M53 {
    float f1;
    uint64_t f2;
};

struct RawData_M15 {
    int32_t f1;
};

struct RawData_M93 {
    int32_t f1;
};

struct RawData_M49 {
    std::string f1;
    uint64_t f2;
};

struct RawData_M60 {
    std::string f1;
    int32_t f2;
    std::string f3;
    int32_t f4;
};

struct RawData_M7 {
    float f1;
};

struct RawData_M67 {
    float f1;
};

struct RawData_M91 {
    std::string f1;
};

struct RawData_M16 {
    int32_t f1;
    int32_t f2;
    int32_t f3;
};

struct RawData_M47 {
    int32_t f1;
};

struct RawData_M61 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 67,
        E1_CONST_2 = 38,
        E1_CONST_3 = 40,
        E1_CONST_4 = 43,
        E1_CONST_5 = 78,
    };
    int32_t f1;
    std::vector<E1> f2;
};

struct RawData_M66 {
    int32_t f1;
};

struct RawData_M81 {
    int32_t f1;
};

struct RawData_M8 {
    bool f1;
    int32_t f2;
};

struct RawData_M76 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 4,
        E1_CONST_2 = 104,
        E1_CONST_3 = 14,
        E1_CONST_4 = 53,
        E1_CONST_5 = 91,
    };
    bool f1;
    uint32_t f2;
    int32_t f3;
    E1 f4;
};

struct RawData_M22 {
    float f1;
    std::string f2;
    int32_t f3;
};

struct RawData_M89 {
    int32_t f1;
    float f2;
    int32_t f3;
};

struct RawData_M26 {
    std::string f1;
};

struct RawData_M36 {
    uint64_t f1;
    std::string f2;
    int32_t f3;
    uint32_t f4;
    int32_t f5;
};

struct RawData_M21 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 2,
        E1_CONST_2 = 36,
        E1_CONST_3 = 45,
        E1_CONST_4 = 113,
        E1_CONST_5 = 125,
    };
    std::string f1;
    E1 f2;
};

struct RawData_M77 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 4,
        E1_CONST_2 = 37,
        E1_CONST_3 = 40,
        E1_CONST_4 = 53,
        E1_CONST_5 = 122,
    };
    E1 f1;
    float f2;
};

struct RawData_M95 {
    int32_t f1;
};

struct RawData_M65 {
    int32_t f1;
};

struct RawData_M74 {
    float f1;
};

struct RawData_M42 {
    int32_t f1;
};

struct RawData_M3 {
    int32_t f1;
};

struct RawData_M75 {
    std::string f1;
    double f2;
};

struct RawData_M58 {
    int32_t f1;
    int32_t f2;
    int32_t f3;
};

struct RawData_M33 {
    std::string f1;
    int32_t f2;
    std::string f3;
};

struct RawData_M41 {
    float f1;
    int32_t f2;
    std::string f3;
    std::string f4;
    std::string f5;
    float f6;
    int32_t f7;
    std::vector<std::string> f8;
    std::string f9;
    uint64_t f10;
};

struct RawData_M32 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 38,
        E1_CONST_2 = 7,
        E1_CONST_3 = 72,
        E1_CONST_4 = 76,
        E1_CONST_5 = 47,
    };
    E1 f1;
    bool f2;
    int32_t f3;
    std::string f4;
};

struct RawData_M28 {
    int32_t f1;
};

struct RawData_M46 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 64,
        E1_CONST_2 = 66,
        E1_CONST_3 = 102,
        E1_CONST_4 = 24,
        E1_CONST_5 = 28,
    };
    int32_t f1;
    std::vector<E1> f2;
    int64_t f3;
};

struct RawData_M87 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 38,
        E1_CONST_2 = 18,
        E1_CONST_3 = 20,
        E1_CONST_4 = 25,
        E1_CONST_5 = 122,
    };
    E1 f1;
    std::string f2;
};

struct RawData_M11 {
    std::string f1;
    std::string f2;
};

struct RawData_M45 {
    int32_t f1;
};

struct RawData_M83 {
    int64_t f1;
    int32_t f2;
};

struct RawData_M71 {
    std::string f1;
    std::vector<int32_t> f2;
};

struct RawData_M63 {
    uint32_t f1;
};

struct RawData_M25 {
    int32_t f1;
};

struct RawData_M5 {
    int32_t f1;
};

struct RawData_M27 {
    std::vector<bool> f1;
};

struct RawData_M52 {
    std::string f1;
    int32_t f2;
    int32_t f3;
    float f4;
    RawData_M53 f5;
};

struct RawData_M14 {
    int32_t f1;
    RawData_M15 f2;
    bool f3;
    int32_t f4;
    std::string f5;
    float f6;
};

struct RawData_M59 {
    RawData_M60 f1;
    uint64_t f2;
};

struct RawData_M90 {
    RawData_M91 f1;
    float f2;
    std::vector<bool> f3;
    float f4;
};

struct RawData_M80 {
    RawData_M81 f1;
    std::string f2;
};

struct RawData_M88 {
    std::string f1;
    RawData_M89 f2;
};

struct RawData_M20 {
    RawData_M21 f1;
    int32_t f2;
};

struct RawData_M94 {
    int32_t f1;
    RawData_M95 f2;
};

struct RawData_M73 {
    RawData_M74 f1;
    RawData_M75 f2;
    std::string f3;
};

struct RawData_M57 {
    RawData_M58 f1;
    std::string f2;
};

struct RawData_M40 {
    int32_t f1;
    RawData_M41 f2;
};

struct RawData_M31 {
    int32_t f1;
    float f2;
    int32_t f3;
    int32_t f4;
    bool f5;
    std::string f6;
    RawData_M32 f7;
};

struct RawData_M86 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 68,
        E1_CONST_2 = 103,
        E1_CONST_3 = 73,
        E1_CONST_4 = 44,
        E1_CONST_5 = 91,
    };
    RawData_M87 f1;
    E1 f2;
    bool f3;
    int64_t f4;
    int32_t f5;
};

struct RawData_M10 {
    RawData_M11 f1;
    uint64_t f2;
};

struct RawData_M44 {
    std::string f1;
    RawData_M45 f2;
    RawData_M46 f3;
    RawData_M47 f4;
};

struct RawData_M70 {
    int32_t f1;
    RawData_M71 f2;
};

struct RawData_M62 {
    uint64_t f1;
    RawData_M63 f2;
};

struct RawData_M4 {
    RawData_M5 f1;
    uint64_t f2;
};

struct RawData_M24 {
    double f1;
    RawData_M25 f2;
    RawData_M26 f3;
    RawData_M27 f4;
    int32_t f5;
};

struct RawData_M51 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 102,
        E1_CONST_2 = 40,
        E1_CONST_3 = 82,
        E1_CONST_4 = 52,
        E1_CONST_5 = 24,
    };
    std::string f1;
    std::string f2;
    double f3;
    E1 f4;
    float f5;
    RawData_M52 f6;
    uint64_t f7;
    float f8;
    int32_t f9;
    std::string f10;
    std::vector<std::string> f11;
};

struct RawData_M13 {
    RawData_M14 f1;
    int32_t f2;
};

struct RawData_M79 {
    int32_t f1;
    RawData_M80 f2;
};

struct RawData_M19 {
    int32_t f1;
    RawData_M20 f2;
};

struct RawData_M92 {
    RawData_M93 f1;
    RawData_M94 f2;
    int32_t f3;
    int32_t f4;
};

struct RawData_M56 {
    int32_t f1;
    RawData_M57 f2;
};

struct RawData_M39 {
    std::string f1;
    RawData_M40 f2;
    int32_t f3;
};

struct RawData_M30 {
    RawData_M31 f1;
    uint64_t f2;
};

struct RawData_M85 {
    RawData_M86 f1;
    int32_t f2;
};

struct RawData_M9 {
    bool f1;
    RawData_M10 f2;
};

struct RawData_M69 {
    int64_t f1;
    std::string f2;
    int32_t f3;
    RawData_M70 f4;
    int32_t f5;
};

struct RawData_M2 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 35,
        E1_CONST_2 = 110,
        E1_CONST_3 = 80,
        E1_CONST_4 = 23,
        E1_CONST_5 = 123,
    };
    RawData_M3 f1;
    int32_t f2;
    float f3;
    E1 f4;
    float f5;
    float f6;
    int32_t f7;
    RawData_M4 f8;
    int32_t f9;
    std::string f10;
};

struct RawData_M50 {
    RawData_M51 f1;
    int64_t f2;
};

struct RawData_M78 {
    RawData_M79 f1;
    int32_t f2;
};

struct RawData_M18 {
    uint64_t f1;
    RawData_M19 f2;
};

struct RawData_M55 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 1,
        E1_CONST_2 = 41,
        E1_CONST_3 = 118,
        E1_CONST_4 = 61,
        E1_CONST_5 = 95,
    };
    float f1;
    E1 f2;
    RawData_M56 f3;
};

struct RawData_M38 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 99,
        E1_CONST_2 = 40,
        E1_CONST_3 = 104,
        E1_CONST_4 = 19,
        E1_CONST_5 = 115,
    };
    RawData_M39 f1;
    int32_t f2;
    int64_t f3;
    int32_t f4;
    int32_t f5;
    E1 f6;
    int32_t f7;
    int64_t f8;
};

struct RawData_M29 {
    int32_t f1;
    RawData_M30 f2;
    int32_t f3;
    RawData_M33 f4;
    float f5;
    std::string f6;
};

struct RawData_M84 {
    int32_t f1;
    RawData_M85 f2;
    std::string f3;
};

struct RawData_M6 {
    RawData_M7 f1;
    uint64_t f2;
    RawData_M8 f3;
    RawData_M9 f4;
};

struct RawData_M68 {
    RawData_M69 f1;
    std::string f2;
};

struct RawData_M48 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 5,
        E1_CONST_2 = 75,
        E1_CONST_3 = 107,
        E1_CONST_4 = 77,
        E1_CONST_5 = 78,
    };
    RawData_M49 f1;
    E1 f2;
    int32_t f3;
    float f4;
    float f5;
    std::string f6;
    uint64_t f7;
    std::string f8;
    double f9;
    RawData_M50 f10;
};

struct RawData_M72 {
    std::vector<uint64_t> f1;
    RawData_M73 f2;
    RawData_M76 f3;
    RawData_M77 f4;
    float f5;
    int64_t f6;
    float f7;
    int32_t f8;
    RawData_M78 f9;
    int32_t f10;
};

struct RawData_M17 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 96,
        E1_CONST_2 = 33,
        E1_CONST_3 = 98,
        E1_CONST_4 = 16,
        E1_CONST_5 = 61,
    };
    int64_t f1;
    E1 f2;
    int32_t f3;
    RawData_M18 f4;
    RawData_M22 f5;
    int32_t f6;
    int32_t f7;
};

struct RawData_M54 {
    std::vector<std::string> f1;
    RawData_M55 f2;
    std::string f3;
    RawData_M59 f4;
    std::string f5;
    std::vector<std::string> f6;
    RawData_M61 f7;
    int32_t f8;
    RawData_M62 f9;
};

struct RawData_M37 {
    float f1;
    float f2;
    RawData_M38 f3;
};

struct RawData_M23 {
    int32_t f1;
    RawData_M24 f2;
    int32_t f3;
    float f4;
    int32_t f5;
    RawData_M28 f6;
    RawData_M29 f7;
    int64_t f8;
    float f9;
    int32_t f10;
};

struct RawData_M82 {
    enum E1 {
        E1_CONST_1 = 0,
        E1_CONST_2 = 67,
        E1_CONST_3 = 43,
        E1_CONST_4 = 78,
        E1_CONST_5 = 92,
    };
    int32_t f1;
    double f2;
    int64_t f3;
    RawData_M83 f4;
    E1 f5;
    RawData_M84 f6;
    RawData_M88 f7;
    RawData_M90 f8;
    int32_t f9;
    int32_t f10;
    int32_t f11;
    int32_t f12;
};

struct RawData_M1 {
    enum E1 {
        E1_CONST_1 = 0,
        E1_CONST_2 = 65,
        E1_CONST_3 = 67,
        E1_CONST_4 = 16,
        E1_CONST_5 = 114,
    };
    int64_t f1;
    uint64_t f2;
    RawData_M2 f3;
    float f4;
    std::string f5;
    bool f6;
    std::string f7;
    std::string f8;
    E1 f9;
    uint32_t f10;
    RawData_M6 f11;
};

struct RawData_M64 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 49,
        E1_CONST_2 = 18,
        E1_CONST_3 = 85,
        E1_CONST_4 = 122,
        E1_CONST_5 = 94,
    };
    int32_t f1;
    RawData_M65 f2;
    RawData_M66 f3;
    std::string f4;
    E1 f5;
    RawData_M67 f6;
    RawData_M68 f7;
    uint64_t f8;
};

struct RawData_M43 {
    std::string f1;
    float f2;
    RawData_M44 f3;
    int32_t f4;
    int64_t f5;
    int32_t f6;
    int64_t f7;
    int32_t f8;
    int32_t f9;
    int32_t f10;
    uint64_t f11;
    RawData_M48 f12;
};

struct RawData_M12 {
    RawData_M13 f1;
    std::string f2;
    RawData_M16 f3;
    uint64_t f4;
    RawData_M17 f5;
    bool f6;
    std::string f7;
    int32_t f8;
    int32_t f9;
    uint64_t f10;
    uint64_t f11;
    std::string f12;
    int32_t f13;
};

struct RawData_M34 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 2,
        E1_CONST_2 = 50,
        E1_CONST_3 = 21,
        E1_CONST_4 = 55,
        E1_CONST_5 = 56,
    };
    enum E2 {
        E2_UNSPECIFIED = 0,
        E2_CONST_1 = 68,
        E2_CONST_2 = 43,
        E2_CONST_3 = 7214,
        E2_CONST_4 = 55,
        E2_CONST_5 = 56,
    };
    E1 f1;
    RawData_M35 f2;
    int32_t f3;
    std::string f4;
    int32_t f5;
    int32_t f6;
    int32_t f7;
    int64_t f8;
    E2 f9;
    RawData_M36 f10;
    RawData_M37 f11;
    int32_t f12;
    uint64_t f13;
    RawData_M42 f14;
};

RawData_M35 prepare_M35_data();
RawData_M53 prepare_M53_data();
RawData_M15 prepare_M15_data();
RawData_M93 prepare_M93_data();
RawData_M49 prepare_M49_data();
RawData_M60 prepare_M60_data();
RawData_M7 prepare_M7_data();
RawData_M67 prepare_M67_data();
RawData_M91 prepare_M91_data();
RawData_M16 prepare_M16_data();
RawData_M47 prepare_M47_data();
RawData_M61 prepare_M61_data();
RawData_M66 prepare_M66_data();
RawData_M81 prepare_M81_data();
RawData_M8 prepare_M8_data();
RawData_M76 prepare_M76_data();
RawData_M22 prepare_M22_data();
RawData_M89 prepare_M89_data();
RawData_M26 prepare_M26_data();
RawData_M36 prepare_M36_data();
RawData_M21 prepare_M21_data();
RawData_M77 prepare_M77_data();
RawData_M95 prepare_M95_data();
RawData_M65 prepare_M65_data();
RawData_M74 prepare_M74_data();
RawData_M42 prepare_M42_data();
RawData_M3 prepare_M3_data();
RawData_M75 prepare_M75_data();
RawData_M58 prepare_M58_data();
RawData_M33 prepare_M33_data();
RawData_M41 prepare_M41_data();
RawData_M32 prepare_M32_data();
RawData_M28 prepare_M28_data();
RawData_M46 prepare_M46_data();
RawData_M87 prepare_M87_data();
RawData_M11 prepare_M11_data();
RawData_M45 prepare_M45_data();
RawData_M83 prepare_M83_data();
RawData_M71 prepare_M71_data();
RawData_M63 prepare_M63_data();
RawData_M25 prepare_M25_data();
RawData_M5 prepare_M5_data();
RawData_M27 prepare_M27_data();
RawData_M52 prepare_M52_data();
RawData_M14 prepare_M14_data();
RawData_M59 prepare_M59_data();
RawData_M90 prepare_M90_data();
RawData_M80 prepare_M80_data();
RawData_M88 prepare_M88_data();
RawData_M20 prepare_M20_data();
RawData_M94 prepare_M94_data();
RawData_M73 prepare_M73_data();
RawData_M57 prepare_M57_data();
RawData_M40 prepare_M40_data();
RawData_M31 prepare_M31_data();
RawData_M86 prepare_M86_data();
RawData_M10 prepare_M10_data();
RawData_M44 prepare_M44_data();
RawData_M70 prepare_M70_data();
RawData_M62 prepare_M62_data();
RawData_M4 prepare_M4_data();
RawData_M24 prepare_M24_data();
RawData_M51 prepare_M51_data();
RawData_M13 prepare_M13_data();
RawData_M79 prepare_M79_data();
RawData_M19 prepare_M19_data();
RawData_M92 prepare_M92_data();
RawData_M56 prepare_M56_data();
RawData_M39 prepare_M39_data();
RawData_M30 prepare_M30_data();
RawData_M85 prepare_M85_data();
RawData_M9 prepare_M9_data();
RawData_M69 prepare_M69_data();
RawData_M2 prepare_M2_data();
RawData_M50 prepare_M50_data();
RawData_M78 prepare_M78_data();
RawData_M18 prepare_M18_data();
RawData_M55 prepare_M55_data();
RawData_M38 prepare_M38_data();
RawData_M29 prepare_M29_data();
RawData_M84 prepare_M84_data();
RawData_M6 prepare_M6_data();
RawData_M68 prepare_M68_data();
RawData_M48 prepare_M48_data();
RawData_M72 prepare_M72_data();
RawData_M17 prepare_M17_data();
RawData_M54 prepare_M54_data();
RawData_M37 prepare_M37_data();
RawData_M23 prepare_M23_data();
RawData_M82 prepare_M82_data();
RawData_M1 prepare_M1_data();
RawData_M64 prepare_M64_data();
RawData_M43 prepare_M43_data();
RawData_M12 prepare_M12_data();
RawData_M34 prepare_M34_data();

inline RawData_M35 prepare_M35_data() {
    RawData_M35 d;
    d.f1 = 1;
    return d;
}

inline RawData_M53 prepare_M53_data() {
    RawData_M53 d;
    d.f1 = 3.14;
    d.f2 = 1;
    return d;
}

inline RawData_M15 prepare_M15_data() {
    RawData_M15 d;
    d.f1 = 1;
    return d;
}

inline RawData_M93 prepare_M93_data() {
    RawData_M93 d;
    d.f1 = 1;
    return d;
}

inline RawData_M49 prepare_M49_data() {
    RawData_M49 d;
    d.f1 = "test_str";
    d.f2 = 1;
    return d;
}

inline RawData_M60 prepare_M60_data() {
    RawData_M60 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = 1;
    return d;
}

inline RawData_M7 prepare_M7_data() {
    RawData_M7 d;
    d.f1 = 3.14;
    return d;
}

inline RawData_M67 prepare_M67_data() {
    RawData_M67 d;
    d.f1 = 3.14;
    return d;
}

inline RawData_M91 prepare_M91_data() {
    RawData_M91 d;
    d.f1 = "test_str";
    return d;
}

inline RawData_M16 prepare_M16_data() {
    RawData_M16 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    return d;
}

inline RawData_M47 prepare_M47_data() {
    RawData_M47 d;
    d.f1 = 1;
    return d;
}

inline RawData_M61 prepare_M61_data() {
    RawData_M61 d;
    d.f1 = 1;
    d.f2.push_back(RawData_M61::E1_UNSPECIFIED);
    d.f2.push_back(RawData_M61::E1_UNSPECIFIED);
    d.f2.push_back(RawData_M61::E1_UNSPECIFIED);
    d.f2.push_back(RawData_M61::E1_UNSPECIFIED);
    return d;
}

inline RawData_M66 prepare_M66_data() {
    RawData_M66 d;
    d.f1 = 1;
    return d;
}

inline RawData_M81 prepare_M81_data() {
    RawData_M81 d;
    d.f1 = 1;
    return d;
}

inline RawData_M8 prepare_M8_data() {
    RawData_M8 d;
    d.f1 = true;
    d.f2 = 1;
    return d;
}

inline RawData_M76 prepare_M76_data() {
    RawData_M76 d;
    d.f1 = true;
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = RawData_M76::E1_UNSPECIFIED;
    return d;
}

inline RawData_M22 prepare_M22_data() {
    RawData_M22 d;
    d.f1 = 3.14;
    d.f2 = "test_str";
    d.f3 = 1;
    return d;
}

inline RawData_M89 prepare_M89_data() {
    RawData_M89 d;
    d.f1 = 1;
    d.f2 = 3.14;
    d.f3 = 1;
    return d;
}

inline RawData_M26 prepare_M26_data() {
    RawData_M26 d;
    d.f1 = "test_str";
    return d;
}

inline RawData_M36 prepare_M36_data() {
    RawData_M36 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    return d;
}

inline RawData_M21 prepare_M21_data() {
    RawData_M21 d;
    d.f1 = "test_str";
    d.f2 = RawData_M21::E1_UNSPECIFIED;
    return d;
}

inline RawData_M77 prepare_M77_data() {
    RawData_M77 d;
    d.f1 = RawData_M77::E1_UNSPECIFIED;
    d.f2 = 3.14;
    return d;
}

inline RawData_M95 prepare_M95_data() {
    RawData_M95 d;
    d.f1 = 1;
    return d;
}

inline RawData_M65 prepare_M65_data() {
    RawData_M65 d;
    d.f1 = 1;
    return d;
}

inline RawData_M74 prepare_M74_data() {
    RawData_M74 d;
    d.f1 = 3.14;
    return d;
}

inline RawData_M42 prepare_M42_data() {
    RawData_M42 d;
    d.f1 = 1;
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = 1;
    return d;
}

inline RawData_M75 prepare_M75_data() {
    RawData_M75 d;
    d.f1 = "test_str";
    d.f2 = 3.14;
    return d;
}

inline RawData_M58 prepare_M58_data() {
    RawData_M58 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = 1;
    return d;
}

inline RawData_M33 prepare_M33_data() {
    RawData_M33 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = "test_str";
    return d;
}

inline RawData_M41 prepare_M41_data() {
    RawData_M41 d;
    d.f1 = 3.14;
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = "test_str";
    d.f5 = "test_str";
    d.f6 = 3.14;
    d.f7 = 1;
    d.f8.push_back("test_str");
    d.f8.push_back("test_str");
    d.f8.push_back("test_str");
    d.f9 = "test_str";
    d.f10 = 1;
    return d;
}

inline RawData_M32 prepare_M32_data() {
    RawData_M32 d;
    d.f1 = RawData_M32::E1_UNSPECIFIED;
    d.f2 = true;
    d.f3 = 1;
    d.f4 = "test_str";
    return d;
}

inline RawData_M28 prepare_M28_data() {
    RawData_M28 d;
    d.f1 = 1;
    return d;
}

inline RawData_M46 prepare_M46_data() {
    RawData_M46 d;
    d.f1 = 1;
    d.f2.push_back(RawData_M46::E1_UNSPECIFIED);
    d.f2.push_back(RawData_M46::E1_UNSPECIFIED);
    d.f2.push_back(RawData_M46::E1_UNSPECIFIED);
    d.f3 = 1;
    return d;
}

inline RawData_M87 prepare_M87_data() {
    RawData_M87 d;
    d.f1 = RawData_M87::E1_UNSPECIFIED;
    d.f2 = "test_str";
    return d;
}

inline RawData_M11 prepare_M11_data() {
    RawData_M11 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    return d;
}

inline RawData_M45 prepare_M45_data() {
    RawData_M45 d;
    d.f1 = 1;
    return d;
}

inline RawData_M83 prepare_M83_data() {
    RawData_M83 d;
    d.f1 = 1;
    d.f2 = 1;
    return d;
}

inline RawData_M71 prepare_M71_data() {
    RawData_M71 d;
    d.f1 = "test_str";
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f2.push_back(1);
    return d;
}

inline RawData_M63 prepare_M63_data() {
    RawData_M63 d;
    d.f1 = 1;
    return d;
}

inline RawData_M25 prepare_M25_data() {
    RawData_M25 d;
    d.f1 = 1;
    return d;
}

inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.f1 = 1;
    return d;
}

inline RawData_M27 prepare_M27_data() {
    RawData_M27 d;
    d.f1.push_back(true);
    d.f1.push_back(true);
    return d;
}

inline RawData_M52 prepare_M52_data() {
    RawData_M52 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 3.14;
    d.f5 = prepare_M53_data();
    return d;
}

inline RawData_M14 prepare_M14_data() {
    RawData_M14 d;
    d.f1 = 1;
    d.f2 = prepare_M15_data();
    d.f3 = true;
    d.f4 = 1;
    d.f5 = "test_str";
    d.f6 = 3.14;
    return d;
}

inline RawData_M59 prepare_M59_data() {
    RawData_M59 d;
    d.f1 = prepare_M60_data();
    d.f2 = 1;
    return d;
}

inline RawData_M90 prepare_M90_data() {
    RawData_M90 d;
    d.f1 = prepare_M91_data();
    d.f2 = 3.14;
    d.f3.push_back(true);
    d.f3.push_back(true);
    d.f3.push_back(true);
    d.f3.push_back(true);
    d.f4 = 3.14;
    return d;
}

inline RawData_M80 prepare_M80_data() {
    RawData_M80 d;
    d.f1 = prepare_M81_data();
    d.f2 = "test_str";
    return d;
}

inline RawData_M88 prepare_M88_data() {
    RawData_M88 d;
    d.f1 = "test_str";
    d.f2 = prepare_M89_data();
    return d;
}

inline RawData_M20 prepare_M20_data() {
    RawData_M20 d;
    d.f1 = prepare_M21_data();
    d.f2 = 1;
    return d;
}

inline RawData_M94 prepare_M94_data() {
    RawData_M94 d;
    d.f1 = 1;
    d.f2 = prepare_M95_data();
    return d;
}

inline RawData_M73 prepare_M73_data() {
    RawData_M73 d;
    d.f1 = prepare_M74_data();
    d.f2 = prepare_M75_data();
    d.f3 = "test_str";
    return d;
}

inline RawData_M57 prepare_M57_data() {
    RawData_M57 d;
    d.f1 = prepare_M58_data();
    d.f2 = "test_str";
    return d;
}

inline RawData_M40 prepare_M40_data() {
    RawData_M40 d;
    d.f1 = 1;
    d.f2 = prepare_M41_data();
    return d;
}

inline RawData_M31 prepare_M31_data() {
    RawData_M31 d;
    d.f1 = 1;
    d.f2 = 3.14;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = true;
    d.f6 = "test_str";
    d.f7 = prepare_M32_data();
    return d;
}

inline RawData_M86 prepare_M86_data() {
    RawData_M86 d;
    d.f1 = prepare_M87_data();
    d.f2 = RawData_M86::E1_UNSPECIFIED;
    d.f3 = true;
    d.f4 = 1;
    d.f5 = 1;
    return d;
}

inline RawData_M10 prepare_M10_data() {
    RawData_M10 d;
    d.f1 = prepare_M11_data();
    d.f2 = 1;
    return d;
}

inline RawData_M44 prepare_M44_data() {
    RawData_M44 d;
    d.f1 = "test_str";
    d.f2 = prepare_M45_data();
    d.f3 = prepare_M46_data();
    d.f4 = prepare_M47_data();
    return d;
}

inline RawData_M70 prepare_M70_data() {
    RawData_M70 d;
    d.f1 = 1;
    d.f2 = prepare_M71_data();
    return d;
}

inline RawData_M62 prepare_M62_data() {
    RawData_M62 d;
    d.f1 = 1;
    d.f2 = prepare_M63_data();
    return d;
}

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = prepare_M5_data();
    d.f2 = 1;
    return d;
}

inline RawData_M24 prepare_M24_data() {
    RawData_M24 d;
    d.f1 = 3.14;
    d.f2 = prepare_M25_data();
    d.f3 = prepare_M26_data();
    d.f4 = prepare_M27_data();
    d.f5 = 1;
    return d;
}

inline RawData_M51 prepare_M51_data() {
    RawData_M51 d;
    d.f1 = "test_str";
    d.f2 = "test_str";
    d.f3 = 3.14;
    d.f4 = RawData_M51::E1_UNSPECIFIED;
    d.f5 = 3.14;
    d.f6 = prepare_M52_data();
    d.f7 = 1;
    d.f8 = 3.14;
    d.f9 = 1;
    d.f10 = "test_str";
    d.f11.push_back("test_str");
    d.f11.push_back("test_str");
    d.f11.push_back("test_str");
    d.f11.push_back("test_str");
    return d;
}

inline RawData_M13 prepare_M13_data() {
    RawData_M13 d;
    d.f1 = prepare_M14_data();
    d.f2 = 1;
    return d;
}

inline RawData_M79 prepare_M79_data() {
    RawData_M79 d;
    d.f1 = 1;
    d.f2 = prepare_M80_data();
    return d;
}

inline RawData_M19 prepare_M19_data() {
    RawData_M19 d;
    d.f1 = 1;
    d.f2 = prepare_M20_data();
    return d;
}

inline RawData_M92 prepare_M92_data() {
    RawData_M92 d;
    d.f1 = prepare_M93_data();
    d.f2 = prepare_M94_data();
    d.f3 = 1;
    d.f4 = 1;
    return d;
}

inline RawData_M56 prepare_M56_data() {
    RawData_M56 d;
    d.f1 = 1;
    d.f2 = prepare_M57_data();
    return d;
}

inline RawData_M39 prepare_M39_data() {
    RawData_M39 d;
    d.f1 = "test_str";
    d.f2 = prepare_M40_data();
    d.f3 = 1;
    return d;
}

inline RawData_M30 prepare_M30_data() {
    RawData_M30 d;
    d.f1 = prepare_M31_data();
    d.f2 = 1;
    return d;
}

inline RawData_M85 prepare_M85_data() {
    RawData_M85 d;
    d.f1 = prepare_M86_data();
    d.f2 = 1;
    return d;
}

inline RawData_M9 prepare_M9_data() {
    RawData_M9 d;
    d.f1 = true;
    d.f2 = prepare_M10_data();
    return d;
}

inline RawData_M69 prepare_M69_data() {
    RawData_M69 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = prepare_M70_data();
    d.f5 = 1;
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = prepare_M3_data();
    d.f2 = 1;
    d.f3 = 3.14;
    d.f4 = RawData_M2::E1_UNSPECIFIED;
    d.f5 = 3.14;
    d.f6 = 3.14;
    d.f7 = 1;
    d.f8 = prepare_M4_data();
    d.f9 = 1;
    d.f10 = "test_str";
    return d;
}

inline RawData_M50 prepare_M50_data() {
    RawData_M50 d;
    d.f1 = prepare_M51_data();
    d.f2 = 1;
    return d;
}

inline RawData_M78 prepare_M78_data() {
    RawData_M78 d;
    d.f1 = prepare_M79_data();
    d.f2 = 1;
    return d;
}

inline RawData_M18 prepare_M18_data() {
    RawData_M18 d;
    d.f1 = 1;
    d.f2 = prepare_M19_data();
    return d;
}

inline RawData_M55 prepare_M55_data() {
    RawData_M55 d;
    d.f1 = 3.14;
    d.f2 = RawData_M55::E1_UNSPECIFIED;
    d.f3 = prepare_M56_data();
    return d;
}

inline RawData_M38 prepare_M38_data() {
    RawData_M38 d;
    d.f1 = prepare_M39_data();
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = RawData_M38::E1_UNSPECIFIED;
    d.f7 = 1;
    d.f8 = 1;
    return d;
}

inline RawData_M29 prepare_M29_data() {
    RawData_M29 d;
    d.f1 = 1;
    d.f2 = prepare_M30_data();
    d.f3 = 1;
    d.f4 = prepare_M33_data();
    d.f5 = 3.14;
    d.f6 = "test_str";
    return d;
}

inline RawData_M84 prepare_M84_data() {
    RawData_M84 d;
    d.f1 = 1;
    d.f2 = prepare_M85_data();
    d.f3 = "test_str";
    return d;
}

inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.f1 = prepare_M7_data();
    d.f2 = 1;
    d.f3 = prepare_M8_data();
    d.f4 = prepare_M9_data();
    return d;
}

inline RawData_M68 prepare_M68_data() {
    RawData_M68 d;
    d.f1 = prepare_M69_data();
    d.f2 = "test_str";
    return d;
}

inline RawData_M48 prepare_M48_data() {
    RawData_M48 d;
    d.f1 = prepare_M49_data();
    d.f2 = RawData_M48::E1_UNSPECIFIED;
    d.f3 = 1;
    d.f4 = 3.14;
    d.f5 = 3.14;
    d.f6 = "test_str";
    d.f7 = 1;
    d.f8 = "test_str";
    d.f9 = 3.14;
    d.f10 = prepare_M50_data();
    return d;
}

inline RawData_M72 prepare_M72_data() {
    RawData_M72 d;
    d.f1.push_back(1);
    d.f1.push_back(1);
    d.f2 = prepare_M73_data();
    d.f3 = prepare_M76_data();
    d.f4 = prepare_M77_data();
    d.f5 = 3.14;
    d.f6 = 1;
    d.f7 = 3.14;
    d.f8 = 1;
    d.f9 = prepare_M78_data();
    d.f10 = 1;
    return d;
}

inline RawData_M17 prepare_M17_data() {
    RawData_M17 d;
    d.f1 = 1;
    d.f2 = RawData_M17::E1_UNSPECIFIED;
    d.f3 = 1;
    d.f4 = prepare_M18_data();
    d.f5 = prepare_M22_data();
    d.f6 = 1;
    d.f7 = 1;
    return d;
}

inline RawData_M54 prepare_M54_data() {
    RawData_M54 d;
    d.f1.push_back("test_str");
    d.f1.push_back("test_str");
    d.f1.push_back("test_str");
    d.f2 = prepare_M55_data();
    d.f3 = "test_str";
    d.f4 = prepare_M59_data();
    d.f5 = "test_str";
    d.f6.push_back("test_str");
    d.f6.push_back("test_str");
    d.f7 = prepare_M61_data();
    d.f8 = 1;
    d.f9 = prepare_M62_data();
    return d;
}

inline RawData_M37 prepare_M37_data() {
    RawData_M37 d;
    d.f1 = 3.14;
    d.f2 = 3.14;
    d.f3 = prepare_M38_data();
    return d;
}

inline RawData_M23 prepare_M23_data() {
    RawData_M23 d;
    d.f1 = 1;
    d.f2 = prepare_M24_data();
    d.f3 = 1;
    d.f4 = 3.14;
    d.f5 = 1;
    d.f6 = prepare_M28_data();
    d.f7 = prepare_M29_data();
    d.f8 = 1;
    d.f9 = 3.14;
    d.f10 = 1;
    return d;
}

inline RawData_M82 prepare_M82_data() {
    RawData_M82 d;
    d.f1 = 1;
    d.f2 = 3.14;
    d.f3 = 1;
    d.f4 = prepare_M83_data();
    d.f5 = RawData_M82::E1_CONST_1;
    d.f6 = prepare_M84_data();
    d.f7 = prepare_M88_data();
    d.f8 = prepare_M90_data();
    d.f9 = 1;
    d.f10 = 1;
    d.f11 = 1;
    d.f12 = 1;
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = prepare_M2_data();
    d.f4 = 3.14;
    d.f5 = "test_str";
    d.f6 = true;
    d.f7 = "test_str";
    d.f8 = "test_str";
    d.f9 = RawData_M1::E1_CONST_1;
    d.f10 = 1;
    d.f11 = prepare_M6_data();
    return d;
}

inline RawData_M64 prepare_M64_data() {
    RawData_M64 d;
    d.f1 = 1;
    d.f2 = prepare_M65_data();
    d.f3 = prepare_M66_data();
    d.f4 = "test_str";
    d.f5 = RawData_M64::E1_UNSPECIFIED;
    d.f6 = prepare_M67_data();
    d.f7 = prepare_M68_data();
    d.f8 = 1;
    return d;
}

inline RawData_M43 prepare_M43_data() {
    RawData_M43 d;
    d.f1 = "test_str";
    d.f2 = 3.14;
    d.f3 = prepare_M44_data();
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = 1;
    d.f11 = 1;
    d.f12 = prepare_M48_data();
    return d;
}

inline RawData_M12 prepare_M12_data() {
    RawData_M12 d;
    d.f1 = prepare_M13_data();
    d.f2 = "test_str";
    d.f3 = prepare_M16_data();
    d.f4 = 1;
    d.f5 = prepare_M17_data();
    d.f6 = true;
    d.f7 = "test_str";
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = 1;
    d.f11 = 1;
    d.f12 = "test_str";
    d.f13 = 1;
    return d;
}

inline RawData_M34 prepare_M34_data() {
    RawData_M34 d;
    d.f1 = RawData_M34::E1_UNSPECIFIED;
    d.f2 = prepare_M35_data();
    d.f3 = 1;
    d.f4 = "test_str";
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = 1;
    d.f8 = 1;
    d.f9 = RawData_M34::E2_UNSPECIFIED;
    d.f10 = prepare_M36_data();
    d.f11 = prepare_M37_data();
    d.f12 = 1;
    d.f13 = 1;
    d.f14 = prepare_M42_data();
    return d;
}

