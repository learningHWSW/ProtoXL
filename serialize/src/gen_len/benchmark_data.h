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
    d.f1 = 71;
    d.f2 = 13;
    d.f3 = 46;
    d.f4 = 12;
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = 51;
    d.f2 = 7;
    d.f3 = prepare_M2_data();
    d.f4 = 58;
    return d;
}

