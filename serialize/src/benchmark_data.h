#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M5;
struct RawData_M4;
struct RawData_M6;
struct RawData_M7;
struct RawData_M3;
struct RawData_M2;
struct RawData_M1;

struct RawData_M5 {
    uint32_t f1;
    uint64_t f2;
};

struct RawData_M4 {
    uint32_t f1;
};

struct RawData_M6 {
    int64_t f1;
    uint32_t f2;
    uint64_t f3;
    uint64_t f4;
};

struct RawData_M7 {
    int32_t f1;
    int64_t f2;
    int32_t f3;
};

struct RawData_M3 {
    int64_t f1;
    RawData_M4 f2;
    RawData_M5 f3;
    RawData_M6 f4;
    RawData_M7 f5;
};

struct RawData_M2 {
    int64_t f1;
    RawData_M3 f2;
};

struct RawData_M1 {
    uint32_t f1;
    RawData_M2 f2;
};

RawData_M5 prepare_M5_data();
RawData_M4 prepare_M4_data();
RawData_M6 prepare_M6_data();
RawData_M7 prepare_M7_data();
RawData_M3 prepare_M3_data();
RawData_M2 prepare_M2_data();
RawData_M1 prepare_M1_data();

inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.f1 = 18;
    d.f2 = 42;
    return d;
}

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = 67;
    return d;
}

inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.f1 = 1;
    d.f2 = 74;
    d.f3 = 92;
    d.f4 = 17;
    return d;
}

inline RawData_M7 prepare_M7_data() {
    RawData_M7 d;
    d.f1 = 91;
    d.f2 = 6;
    d.f3 = 10;
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = 12;
    d.f2 = prepare_M4_data();
    d.f3 = prepare_M5_data();
    d.f4 = prepare_M6_data();
    d.f5 = prepare_M7_data();
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = 73;
    d.f2 = prepare_M3_data();
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = 99;
    d.f2 = prepare_M2_data();
    return d;
}

