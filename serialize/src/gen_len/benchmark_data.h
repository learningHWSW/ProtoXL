#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M4;
struct RawData_M3;
struct RawData_M2;
struct RawData_M1;

struct RawData_M4 {
    uint32_t f1;
    int64_t f2;
};

struct RawData_M3 {
    RawData_M4 f1;
};

struct RawData_M2 {
    int64_t f1;
    RawData_M3 f2;
    int64_t f3;
    int32_t f4;
};

struct RawData_M1 {
    RawData_M2 f1;
    uint64_t f2;
};

RawData_M4 prepare_M4_data();
RawData_M3 prepare_M3_data();
RawData_M2 prepare_M2_data();
RawData_M1 prepare_M1_data();

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = 1234;
    d.f2 = 1234;
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = prepare_M4_data();
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = 1234;
    d.f2 = prepare_M3_data();
    d.f3 = 1234;
    d.f4 = 1234;
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = prepare_M2_data();
    d.f2 = 1234;
    return d;
}

