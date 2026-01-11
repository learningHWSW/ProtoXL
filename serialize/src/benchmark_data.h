#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M2;
struct RawData_M1;

struct RawData_M2 {
    uint32_t f1;
    int32_t f2;
    int64_t f3;
    int64_t f4;
};

struct RawData_M1 {
    uint64_t f1;
    uint32_t f2;
    RawData_M2 f3;
    uint64_t f4;
};

RawData_M2 prepare_M2_data();
RawData_M1 prepare_M1_data();

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = 1234;
    d.f2 = 1234;
    d.f3 = 1234;
    d.f4 = 1234;
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = 1234;
    d.f2 = 1234;
    d.f3 = prepare_M2_data();
    d.f4 = 1234;
    return d;
}

