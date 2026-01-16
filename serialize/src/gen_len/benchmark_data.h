#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M3;
struct RawData_M6;
struct RawData_M5;
struct RawData_M4;
struct RawData_M2;
struct RawData_M1;

struct RawData_M3 {
    int32_t f1;
};

struct RawData_M6 {
    uint64_t f1;
    int64_t f2;
    int32_t f3;
    uint32_t f4;
    uint64_t f5;
};

struct RawData_M5 {
    int64_t f1;
};

struct RawData_M4 {
    uint64_t f1;
    RawData_M5 f2;
    int32_t f3;
    uint64_t f4;
    RawData_M6 f5;
};

struct RawData_M2 {
    uint64_t f1;
    RawData_M3 f2;
    uint32_t f3;
    RawData_M4 f4;
};

struct RawData_M1 {
    int64_t f1;
    uint64_t f2;
    int32_t f3;
    RawData_M2 f4;
};

RawData_M3 prepare_M3_data();
RawData_M6 prepare_M6_data();
RawData_M5 prepare_M5_data();
RawData_M4 prepare_M4_data();
RawData_M2 prepare_M2_data();
RawData_M1 prepare_M1_data();

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = 4;
    return d;
}

inline RawData_M6 prepare_M6_data() {
    RawData_M6 d;
    d.f1 = 1;
    d.f2 = 27;
    d.f3 = 53;
    d.f4 = 94;
    d.f5 = 81;
    return d;
}

inline RawData_M5 prepare_M5_data() {
    RawData_M5 d;
    d.f1 = 88;
    return d;
}

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = 43;
    d.f2 = prepare_M5_data();
    d.f3 = 96;
    d.f4 = 42;
    d.f5 = prepare_M6_data();
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = 81;
    d.f2 = prepare_M3_data();
    d.f3 = 100;
    d.f4 = prepare_M4_data();
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = 45;
    d.f2 = 80;
    d.f3 = 83;
    d.f4 = prepare_M2_data();
    return d;
}

