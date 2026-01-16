#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M6;
struct RawData_M7;
struct RawData_M5;
struct RawData_M2;
struct RawData_M4;
struct RawData_M3;
struct RawData_M1;

struct RawData_M6 {
    int64_t f1;
};

struct RawData_M7 {
    uint64_t f1;
    int64_t f2;
};

struct RawData_M5 {
    int32_t f1;
    uint32_t f2;
    int64_t f3;
    uint32_t f4;
    uint32_t f5;
};

struct RawData_M2 {
    int64_t f1;
};

struct RawData_M4 {
    uint64_t f1;
    RawData_M5 f2;
    RawData_M6 f3;
    int32_t f4;
    RawData_M7 f5;
};

struct RawData_M3 {
    RawData_M4 f1;
};

struct RawData_M1 {
    RawData_M2 f1;
    RawData_M3 f2;
};

RawData_M6 prepare_M6_data();
RawData_M7 prepare_M7_data();
RawData_M5 prepare_M5_data();
RawData_M2 prepare_M2_data();
RawData_M4 prepare_M4_data();
RawData_M3 prepare_M3_data();
RawData_M1 prepare_M1_data();

inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.f1 = 47;
    return d;
}

inline RawData_M7 prepare_M7_data() {
    RawData_M7 d;
    d.f1 = 62;
    d.f2 = 78;
    return d;
}

inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.f1 = 50;
    d.f2 = 94;
    d.f3 = 71;
    d.f4 = 52;
    d.f5 = 52;
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = 100;
    return d;
}

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = 73;
    d.f2 = prepare_M5_data();
    d.f3 = prepare_M6_data();
    d.f4 = 70;
    d.f5 = prepare_M7_data();
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = prepare_M4_data();
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = prepare_M2_data();
    d.f2 = prepare_M3_data();
    return d;
}

