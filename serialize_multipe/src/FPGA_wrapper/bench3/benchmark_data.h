#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M16;
struct RawData_M27;
struct RawData_M10;
struct RawData_M21;
struct RawData_M15;
struct RawData_M28;
struct RawData_M20;
struct RawData_M23;
struct RawData_M25;
struct RawData_M18;
struct RawData_M29;
struct RawData_M13;
struct RawData_M6;
struct RawData_M8;
struct RawData_M5;
struct RawData_M30;
struct RawData_M4;
struct RawData_M12;
struct RawData_M24;
struct RawData_M2;
struct RawData_M9;
struct RawData_M14;
struct RawData_M19;
struct RawData_M17;
struct RawData_M7;
struct RawData_M26;
struct RawData_M3;
struct RawData_M11;
struct RawData_M22;
struct RawData_M1;

struct RawData_M16 {
    int32_t f1;
    double f2;
};

struct RawData_M27 {
    int64_t f1;
    int32_t f2;
};

struct RawData_M10 {
    bool f1;
    int32_t f2;
    int32_t f3;
};

struct RawData_M21 {
    int32_t f1;
    bool f2;
};

struct RawData_M15 {
    std::vector<uint64_t> f1;
};

struct RawData_M28 {
    uint64_t f1;
};

struct RawData_M20 {
    int64_t f1;
    uint64_t f2;
};

struct RawData_M23 {
    int32_t f1;
    bool f2;
    uint64_t f3;
};

struct RawData_M25 {
    int32_t f1;
};

struct RawData_M18 {
    std::string f1;
    int64_t f2;
    int32_t f3;
    std::string f4;
    int64_t f5;
    int32_t f6;
    int32_t f7;
};

struct RawData_M29 {
    int64_t f1;
    int32_t f2;
};

struct RawData_M13 {
    uint64_t f1;
    uint64_t f2;
    std::string f3;
};

struct RawData_M6 {
    bool f1;
    bool f2;
    int64_t f3;
    int32_t f4;
    uint64_t f5;
};

struct RawData_M8 {
    int64_t f1;
    bool f2;
};

struct RawData_M5 {
    std::vector<int32_t> f1;
    int32_t f2;
};

struct RawData_M30 {
    int64_t f1;
};

struct RawData_M4 {
    int32_t f1;
    uint64_t f2;
};

struct RawData_M12 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 5,
        E1_CONST_2 = 78,
        E1_CONST_3 = 21,
        E1_CONST_4 = 121,
        E1_CONST_5 = 57,
    };
    int32_t f1;
    bool f2;
    E1 f3;
};

struct RawData_M24 {
    uint64_t f1;
};

struct RawData_M2 {
    int32_t f1;
    std::string f2;
    uint64_t f3;
    std::string f4;
    std::string f5;
    std::string f6;
    std::string f7;
};

struct RawData_M9 {
    int32_t f1;
    std::string f2;
    std::vector<int32_t> f3;
    RawData_M10 f4;
    int32_t f5;
    int64_t f6;
};

struct RawData_M14 {
    RawData_M15 f1;
    std::vector<int32_t> f2;
    RawData_M16 f3;
    std::string f4;
    int64_t f5;
};

struct RawData_M19 {
    uint32_t f1;
    RawData_M20 f2;
    int64_t f3;
    int64_t f4;
    uint64_t f5;
    int64_t f6;
    std::string f7;
    RawData_M21 f8;
};

struct RawData_M17 {
    RawData_M18 f1;
    std::vector<int32_t> f2;
    int64_t f3;
    double f4;
    std::string f5;
    int64_t f6;
    std::string f7;
    std::vector<int32_t> f8;
    int64_t f9;
    std::string f10;
    int32_t f11;
    std::string f12;
};

struct RawData_M7 {
    std::string f1;
    uint32_t f2;
    RawData_M8 f3;
};

struct RawData_M26 {
    int32_t f1;
    double f2;
    int32_t f3;
    int64_t f4;
    RawData_M27 f5;
    std::string f6;
    RawData_M28 f7;
    bool f8;
    RawData_M29 f9;
    int32_t f10;
    int64_t f11;
    double f12;
    RawData_M30 f13;
    std::vector<int32_t> f14;
};

struct RawData_M3 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 69,
        E1_CONST_2 = 122,
        E1_CONST_3 = 10,
        E1_CONST_4 = 9754,
        E1_CONST_5 = 27,
    };
    enum E2 {
        E2_UNSPECIFIED = 0,
        E2_CONST_1 = 9,
        E2_CONST_2 = 42,
        E2_CONST_3 = 81,
        E2_CONST_4 = 50,
        E2_CONST_5 = 31,
    };
    uint64_t f1;
    bool f2;
    E1 f3;
    std::string f4;
    std::string f5;
    RawData_M4 f6;
    std::string f7;
    E2 f8;
    int32_t f9;
    int32_t f10;
    RawData_M5 f11;
    int64_t f12;
    uint64_t f13;
    RawData_M6 f14;
};

struct RawData_M11 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 67,
        E1_CONST_2 = 100,
        E1_CONST_3 = 108,
        E1_CONST_4 = 88,
        E1_CONST_5 = 91,
    };
    enum E2 {
        E2_UNSPECIFIED = 0,
        E2_CONST_1 = 69,
        E2_CONST_2 = 10,
        E2_CONST_3 = 86,
        E2_CONST_4 = 126,
        E2_CONST_5 = 94,
    };
    int32_t f1;
    uint64_t f2;
    std::string f3;
    std::string f4;
    E1 f5;
    std::string f6;
    E2 f7;
    int32_t f8;
    int32_t f9;
    RawData_M12 f10;
    uint64_t f11;
    RawData_M13 f12;
};

struct RawData_M22 {
    int32_t f1;
    std::string f2;
    int64_t f3;
    RawData_M23 f4;
    std::string f5;
    uint64_t f6;
    RawData_M24 f7;
    RawData_M25 f8;
    int32_t f9;
    int32_t f10;
};

struct RawData_M1 {
    enum E1 {
        E1_UNSPECIFIED = 0,
        E1_CONST_1 = 35,
        E1_CONST_2 = 7,
        E1_CONST_3 = 77,
        E1_CONST_4 = 15,
        E1_CONST_5 = 53,
    };
    std::string f1;
    bool f2;
    std::string f3;
    bool f4;
    std::string f5;
    int32_t f6;
    RawData_M2 f7;
    int32_t f8;
    E1 f9;
    std::string f10;
    int64_t f11;
    std::string f12;
};

RawData_M16 prepare_M16_data();
RawData_M27 prepare_M27_data();
RawData_M10 prepare_M10_data();
RawData_M21 prepare_M21_data();
RawData_M15 prepare_M15_data();
RawData_M28 prepare_M28_data();
RawData_M20 prepare_M20_data();
RawData_M23 prepare_M23_data();
RawData_M25 prepare_M25_data();
RawData_M18 prepare_M18_data();
RawData_M29 prepare_M29_data();
RawData_M13 prepare_M13_data();
RawData_M6 prepare_M6_data();
RawData_M8 prepare_M8_data();
RawData_M5 prepare_M5_data();
RawData_M30 prepare_M30_data();
RawData_M4 prepare_M4_data();
RawData_M12 prepare_M12_data();
RawData_M24 prepare_M24_data();
RawData_M2 prepare_M2_data();
RawData_M9 prepare_M9_data();
RawData_M14 prepare_M14_data();
RawData_M19 prepare_M19_data();
RawData_M17 prepare_M17_data();
RawData_M7 prepare_M7_data();
RawData_M26 prepare_M26_data();
RawData_M3 prepare_M3_data();
RawData_M11 prepare_M11_data();
RawData_M22 prepare_M22_data();
RawData_M1 prepare_M1_data();

inline RawData_M16 prepare_M16_data() {
    RawData_M16 d;
    d.f1 = 1;
    d.f2 = 3.14;
    return d;
}

inline RawData_M27 prepare_M27_data() {
    RawData_M27 d;
    d.f1 = 1;
    d.f2 = 1;
    return d;
}

inline RawData_M10 prepare_M10_data() {
    RawData_M10 d;
    d.f1 = true;
    d.f2 = 1;
    d.f3 = 1;
    return d;
}

inline RawData_M21 prepare_M21_data() {
    RawData_M21 d;
    d.f1 = 1;
    d.f2 = true;
    return d;
}

inline RawData_M15 prepare_M15_data() {
    RawData_M15 d;
    d.f1.push_back(1);
    d.f1.push_back(1);
    d.f1.push_back(1);
    d.f1.push_back(1);
    return d;
}

inline RawData_M28 prepare_M28_data() {
    RawData_M28 d;
    d.f1 = 1;
    return d;
}

inline RawData_M20 prepare_M20_data() {
    RawData_M20 d;
    d.f1 = 1;
    d.f2 = 1;
    return d;
}

inline RawData_M23 prepare_M23_data() {
    RawData_M23 d;
    d.f1 = 1;
    d.f2 = true;
    d.f3 = 1;
    return d;
}

inline RawData_M25 prepare_M25_data() {
    RawData_M25 d;
    d.f1 = 1;
    return d;
}

inline RawData_M18 prepare_M18_data() {
    RawData_M18 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = 1;
    d.f4 = "test_str";
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = 1;
    return d;
}

inline RawData_M29 prepare_M29_data() {
    RawData_M29 d;
    d.f1 = 1;
    d.f2 = 1;
    return d;
}

inline RawData_M13 prepare_M13_data() {
    RawData_M13 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = "test_str";
    return d;
}

inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.f1 = true;
    d.f2 = true;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    return d;
}

inline RawData_M8 prepare_M8_data() {
    RawData_M8 d;
    d.f1 = 1;
    d.f2 = true;
    return d;
}

inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.f1.push_back(1);
    d.f1.push_back(1);
    d.f2 = 1;
    return d;
}

inline RawData_M30 prepare_M30_data() {
    RawData_M30 d;
    d.f1 = 1;
    return d;
}

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = 1;
    d.f2 = 1;
    return d;
}

inline RawData_M12 prepare_M12_data() {
    RawData_M12 d;
    d.f1 = 1;
    d.f2 = true;
    d.f3 = RawData_M12::E1_UNSPECIFIED;
    return d;
}

inline RawData_M24 prepare_M24_data() {
    RawData_M24 d;
    d.f1 = 1;
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = "test_str";
    d.f5 = "test_str";
    d.f6 = "test_str";
    d.f7 = "test_str";
    return d;
}

inline RawData_M9 prepare_M9_data() {
    RawData_M9 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3.push_back(1);
    d.f3.push_back(1);
    d.f3.push_back(1);
    d.f3.push_back(1);
    d.f4 = prepare_M10_data();
    d.f5 = 1;
    d.f6 = 1;
    return d;
}

inline RawData_M14 prepare_M14_data() {
    RawData_M14 d;
    d.f1 = prepare_M15_data();
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f3 = prepare_M16_data();
    d.f4 = "test_str";
    d.f5 = 1;
    return d;
}

inline RawData_M19 prepare_M19_data() {
    RawData_M19 d;
    d.f1 = 1;
    d.f2 = prepare_M20_data();
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = 1;
    d.f6 = 1;
    d.f7 = "test_str";
    d.f8 = prepare_M21_data();
    return d;
}

inline RawData_M17 prepare_M17_data() {
    RawData_M17 d;
    d.f1 = prepare_M18_data();
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f2.push_back(1);
    d.f3 = 1;
    d.f4 = 3.14;
    d.f5 = "test_str";
    d.f6 = 1;
    d.f7 = "test_str";
    d.f8.push_back(1);
    d.f8.push_back(1);
    d.f8.push_back(1);
    d.f9 = 1;
    d.f10 = "test_str";
    d.f11 = 1;
    d.f12 = "test_str";
    return d;
}

inline RawData_M7 prepare_M7_data() {
    RawData_M7 d;
    d.f1 = "test_str";
    d.f2 = 1;
    d.f3 = prepare_M8_data();
    return d;
}

inline RawData_M26 prepare_M26_data() {
    RawData_M26 d;
    d.f1 = 1;
    d.f2 = 3.14;
    d.f3 = 1;
    d.f4 = 1;
    d.f5 = prepare_M27_data();
    d.f6 = "test_str";
    d.f7 = prepare_M28_data();
    d.f8 = true;
    d.f9 = prepare_M29_data();
    d.f10 = 1;
    d.f11 = 1;
    d.f12 = 3.14;
    d.f13 = prepare_M30_data();
    d.f14.push_back(1);
    d.f14.push_back(1);
    d.f14.push_back(1);
    d.f14.push_back(1);
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = 1;
    d.f2 = true;
    d.f3 = RawData_M3::E1_UNSPECIFIED;
    d.f4 = "test_str";
    d.f5 = "test_str";
    d.f6 = prepare_M4_data();
    d.f7 = "test_str";
    d.f8 = RawData_M3::E2_UNSPECIFIED;
    d.f9 = 1;
    d.f10 = 1;
    d.f11 = prepare_M5_data();
    d.f12 = 1;
    d.f13 = 1;
    d.f14 = prepare_M6_data();
    return d;
}

inline RawData_M11 prepare_M11_data() {
    RawData_M11 d;
    d.f1 = 1;
    d.f2 = 1;
    d.f3 = "test_str";
    d.f4 = "test_str";
    d.f5 = RawData_M11::E1_UNSPECIFIED;
    d.f6 = "test_str";
    d.f7 = RawData_M11::E2_UNSPECIFIED;
    d.f8 = 1;
    d.f9 = 1;
    d.f10 = prepare_M12_data();
    d.f11 = 1;
    d.f12 = prepare_M13_data();
    return d;
}

inline RawData_M22 prepare_M22_data() {
    RawData_M22 d;
    d.f1 = 1;
    d.f2 = "test_str";
    d.f3 = 1;
    d.f4 = prepare_M23_data();
    d.f5 = "test_str";
    d.f6 = 1;
    d.f7 = prepare_M24_data();
    d.f8 = prepare_M25_data();
    d.f9 = 1;
    d.f10 = 1;
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = "test_str";
    d.f2 = true;
    d.f3 = "test_str";
    d.f4 = true;
    d.f5 = "test_str";
    d.f6 = 1;
    d.f7 = prepare_M2_data();
    d.f8 = 1;
    d.f9 = RawData_M1::E1_UNSPECIFIED;
    d.f10 = "test_str";
    d.f11 = 1;
    d.f12 = "test_str";
    return d;
}

