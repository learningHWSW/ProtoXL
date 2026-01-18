#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct RawData_M4;
struct RawData_M3;
struct RawData_M2;
struct RawData_M1;

struct RawData_M4 {
    std::string f1;
};

struct RawData_M3 {
    int64_t f1;
    uint32_t f2;
};

struct RawData_M2 {
    RawData_M3 f1;
    RawData_M4 f2;
    std::string f3;
};

struct RawData_M1 {
    std::string f1;
    int64_t f2;
    int32_t f3;
    RawData_M2 f4;
};

RawData_M4 prepare_M4_data();
RawData_M3 prepare_M3_data();
RawData_M2 prepare_M2_data();
RawData_M1 prepare_M1_data();

inline RawData_M4 prepare_M4_data() {
    RawData_M4 d;
    d.f1 = "test_str";
    return d;
}

inline RawData_M3 prepare_M3_data() {
    RawData_M3 d;
    d.f1 = 62;
    d.f2 = 55;
    return d;
}

inline RawData_M2 prepare_M2_data() {
    RawData_M2 d;
    d.f1 = prepare_M3_data();
    d.f2 = prepare_M4_data();
    d.f3 = "test_str";
    return d;
}

inline RawData_M1 prepare_M1_data() {
    RawData_M1 d;
    d.f1 = "test_str";
    d.f2 = 50;
    d.f3 = 67;
    d.f4 = prepare_M2_data();
    return d;
}

