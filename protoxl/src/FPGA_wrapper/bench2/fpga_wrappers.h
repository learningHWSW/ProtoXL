
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <cstdlib>
#include <algorithm>
#include "../../workload.h"

#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x)   __builtin_expect(!!(x), 1)
    #define UNLIKELY(x) __builtin_expect(!!(x), 0)
    #define FORCE_INLINE __attribute__((always_inline)) inline
#else
    #define LIKELY(x)   (x)
    #define UNLIKELY(x) (x)
    #define FORCE_INLINE inline
#endif


class FPGA_Friendly_M7 {
public:
    static constexpr uint32_t header_for_f1 = 353U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M7() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M6() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 1313U;

    FPGA_Friendly_M6 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M5() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M4 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1281U;

    FPGA_Friendly_M5 shadow_f1;
    FPGA_Friendly_M7 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M4() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M214 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M214() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M213 {
public:
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 2401U;
    static constexpr uint32_t header_for_f3 = 2561U;

    FPGA_Friendly_M214 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M213() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M212 {
public:
    static constexpr uint32_t header_for_f1 = 2561U;
    static constexpr uint32_t header_for_f2 = 2821U;
    static constexpr uint32_t header_for_f3 = 3333U;
    static constexpr uint32_t header_start_f3 = 16780549U;
    static constexpr uint32_t header_end_f3   = 33557765U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M213 shadow_f3;

    FPGA_Friendly_M212() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M211 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1281U;
    static constexpr uint32_t header_for_f5 = 1537U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M212 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M211() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M210 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 2561U;

    FPGA_Friendly_M211 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M210() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M209 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_start_f2 = 16779525U;
    static constexpr uint32_t header_end_f2   = 33556741U;
    static constexpr uint32_t header_for_f3 = 2561U;
    static constexpr uint32_t header_for_f4 = 4129U;
    static constexpr uint32_t header_for_f5 = 4449U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M210 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M209() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M208 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 2081U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M209 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M208() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M207 {
public:
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_for_f3 = 1793U;

    FPGA_Friendly_M208 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M207() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M215 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_for_f4 = 1803U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2817U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_for_f8 = 3361U;
    static constexpr uint32_t header_for_f9 = 3889U;
    static constexpr uint32_t header_for_f10 = 4385U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M215() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, const std::string& s) {
        uint64_t h = header_f7;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int64_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M206 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_start_f3 = 16778757U;
    static constexpr uint32_t header_end_f3   = 33555973U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_start_f4 = 16779013U;
    static constexpr uint32_t header_end_f4   = 33556229U;
    static constexpr uint32_t header_for_f5 = 2561U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M207 shadow_f3;
    FPGA_Friendly_M215 shadow_f4;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M206() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M201 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 773U;

    uint64_t header_f1 = 0;
    std::vector<uint64_t> header_f2;

    FPGA_Friendly_M201() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2.assign(count, h);
    }
    inline void fill_f2(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f2[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M44 {
public:
    static constexpr uint32_t header_for_f1 = 817U;
    static constexpr uint32_t header_for_f2 = 1313U;
    static constexpr uint32_t header_for_f3 = 2145U;
    static constexpr uint32_t header_for_f4 = 2315U;
    static constexpr uint32_t header_for_f5 = 3329U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M44() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M154 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1291U;
    static constexpr uint32_t header_for_f3 = 1633U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M154() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M171 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M171() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M228 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1035U;
    static constexpr uint32_t header_for_f4 = 1633U;
    static constexpr uint32_t header_for_f5 = 1803U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M228() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M246 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 817U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 2081U;
    static constexpr uint32_t header_for_f5 = 4897U;
    static constexpr uint32_t header_for_f6 = 5377U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M246() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M245 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1291U;
    static constexpr uint32_t header_for_f4 = 1541U;

    FPGA_Friendly_M246 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M245() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M244 {
public:
    static constexpr uint32_t header_for_f1 = 1313U;
    static constexpr uint32_t header_for_f2 = 1793U;
    static constexpr uint32_t header_for_f3 = 2049U;
    static constexpr uint32_t header_for_f4 = 3589U;
    static constexpr uint32_t header_start_f4 = 16780805U;
    static constexpr uint32_t header_end_f4   = 33558021U;
    static constexpr uint32_t header_for_f5 = 3845U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M245 shadow_f4;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M244() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M243 {
public:
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1547U;
    static constexpr uint32_t header_for_f3 = 2305U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;
    static constexpr uint32_t header_for_f5 = 2849U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M244 shadow_f4;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M243() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M242 {
public:
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_start_f1 = 16778757U;
    static constexpr uint32_t header_end_f1   = 33555973U;
    static constexpr uint32_t header_for_f2 = 2305U;

    FPGA_Friendly_M243 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M242() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M241 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M242 shadow_f2;

    FPGA_Friendly_M241() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M247 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_packed_start_f3 = 83886881U;
    static constexpr uint32_t header_end_f3   = 100664097U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;

    FPGA_Friendly_M247() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f3(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f3; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f3; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M240 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1025U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M241 shadow_f2;
    FPGA_Friendly_M247 shadow_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M240() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M239 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 769U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M239() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M238 {
public:
    static constexpr uint32_t header_for_f1 = 523U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_start_f5 = 16779013U;
    static constexpr uint32_t header_end_f5   = 33556229U;
    static constexpr uint32_t header_for_f6 = 2593U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_for_f8 = 4097U;
    static constexpr uint32_t header_for_f9 = 4353U;
    static constexpr uint32_t header_for_f10 = 6401U;
    static constexpr uint32_t header_for_f11 = 6689U;
    static constexpr uint32_t header_for_f12 = 6917U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M239 shadow_f4;
    FPGA_Friendly_M240 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

    FPGA_Friendly_M238() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, const std::string& s) {
        uint64_t h = header_f7;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, uint32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, uint32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, const std::string& s) {
        uint64_t h = header_f12;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M237 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;

    FPGA_Friendly_M238 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M237() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M236 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1035U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;
    static constexpr uint32_t header_for_f6 = 2593U;
    static constexpr uint32_t header_for_f7 = 2817U;
    static constexpr uint32_t header_for_f8 = 3073U;
    static constexpr uint32_t header_for_f9 = 3425U;
    static constexpr uint32_t header_for_f10 = 3595U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M237 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M236() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, bool v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, float v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M235 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_packed_start_f1 = 83886347U;
    static constexpr uint32_t header_end_f1   = 100663563U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1025U;

    std::vector<uint64_t> header_f1;
    FPGA_Friendly_M236 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M235() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f1(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f1; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f1; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M296 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M296() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M309 {
public:
    static constexpr uint32_t header_for_f1 = 545U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M309() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M310 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 779U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1585U;
    static constexpr uint32_t header_for_f6 = 1825U;
    static constexpr uint32_t header_for_f7 = 2049U;
    static constexpr uint32_t header_for_f8 = 3083U;
    static constexpr uint32_t header_for_f9 = 3361U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M310() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, float v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M308 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1025U;

    FPGA_Friendly_M309 shadow_f1;
    FPGA_Friendly_M310 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M308() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M307 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1025U;

    FPGA_Friendly_M308 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M307() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M306 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M307 shadow_f3;

    FPGA_Friendly_M306() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M305 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;

    FPGA_Friendly_M306 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M305() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M304 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1313U;
    static constexpr uint32_t header_for_f6 = 1537U;
    static constexpr uint32_t header_for_f7 = 2081U;

    FPGA_Friendly_M305 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M304() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M303 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 2049U;
    static constexpr uint32_t header_for_f3 = 3585U;
    static constexpr uint32_t header_for_f4 = 3851U;
    static constexpr uint32_t header_for_f5 = 4129U;

    FPGA_Friendly_M304 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M303() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M302 {
public:
    static constexpr uint32_t header_for_f1 = 779U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_for_f3 = 2561U;
    static constexpr uint32_t header_packed_start_f3 = 83888641U;
    static constexpr uint32_t header_end_f3   = 100665857U;
    static constexpr uint32_t header_for_f4 = 2817U;
    static constexpr uint32_t header_for_f5 = 3845U;
    static constexpr uint32_t header_for_f6 = 4613U;
    static constexpr uint32_t header_start_f6 = 16781829U;
    static constexpr uint32_t header_end_f6   = 33559045U;
    static constexpr uint32_t header_for_f7 = 4865U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M303 shadow_f6;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M302() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f3(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f3; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f3; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M301 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_packed_start_f1 = 83886347U;
    static constexpr uint32_t header_end_f1   = 100663563U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_start_f3 = 16778757U;
    static constexpr uint32_t header_end_f3   = 33555973U;
    static constexpr uint32_t header_for_f4 = 1825U;

    std::vector<uint64_t> header_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M302 shadow_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M301() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f1(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f1; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f1; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M300 {
public:
    static constexpr uint32_t header_for_f1 = 523U;
    static constexpr uint32_t header_packed_start_f1 = 83886603U;
    static constexpr uint32_t header_end_f1   = 100663819U;

    std::vector<uint64_t> header_f1;

    FPGA_Friendly_M300() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_f1(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f1(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f1; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f1; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M299 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;

    uint64_t header_f1 = 0;
    std::vector<uint64_t> header_f2;

    FPGA_Friendly_M299() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2.assign(count, h);
    }
    inline void fill_f2(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f2[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M298 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_packed_start_f2 = 83886641U;
    static constexpr uint32_t header_end_f2   = 100663857U;
    static constexpr uint32_t header_for_f3 = 1537U;

    FPGA_Friendly_M299 shadow_f1;
    std::vector<uint64_t> header_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M298() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f2(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f2; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f2; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M297 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 515U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
    static constexpr uint32_t header_for_f5 = 1377U;
    static constexpr uint32_t header_for_f6 = 1541U;
    static constexpr uint32_t header_start_f6 = 16778757U;
    static constexpr uint32_t header_end_f6   = 33555973U;
    static constexpr uint32_t header_for_f7 = 1825U;
    static constexpr uint32_t header_for_f8 = 2097U;
    static constexpr uint32_t header_for_f9 = 4357U;
    static constexpr uint32_t header_start_f9 = 16781573U;
    static constexpr uint32_t header_end_f9   = 33558789U;
    static constexpr uint32_t header_for_f10 = 4657U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M298 shadow_f4;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M300 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M301 shadow_f9;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M297() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int64_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f9() { /* Handled automatically */ }
    inline void fill_start_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f9, 4);
        c.ptr += 16;
    }
    inline void fill_end_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f9, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int64_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M295 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_packed_start_f2 = 83886603U;
    static constexpr uint32_t header_end_f2   = 100663819U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1793U;

    uint64_t header_f1 = 0;
    std::vector<uint64_t> header_f2;
    FPGA_Friendly_M296 shadow_f3;
    FPGA_Friendly_M297 shadow_f4;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M295() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f2(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f2; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f2; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M294 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 513U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M294() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M293 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_start_f3 = 16778757U;
    static constexpr uint32_t header_end_f3   = 33555973U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M294 shadow_f2;
    FPGA_Friendly_M295 shadow_f3;

    FPGA_Friendly_M293() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M61 {
public:
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_for_f3 = 1585U;
    static constexpr uint32_t header_for_f4 = 2049U;
    static constexpr uint32_t header_for_f5 = 2565U;
    static constexpr uint32_t header_for_f6 = 2821U;
    static constexpr uint32_t header_for_f7 = 3329U;
    static constexpr uint32_t header_for_f8 = 3681U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    std::vector<uint64_t> header_f5;
    std::vector<uint64_t> header_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M61() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f7();
        reserve_f8();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5.assign(count, h);
    }
    inline void fill_f5(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f5[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f6(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6.assign(count, h);
    }
    inline void fill_f6(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f6[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, bool v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M60 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 2049U;
    static constexpr uint32_t header_for_f5 = 2305U;
    static constexpr uint32_t header_for_f6 = 2571U;
    static constexpr uint32_t header_for_f7 = 2827U;
    static constexpr uint32_t header_for_f8 = 3169U;
    static constexpr uint32_t header_for_f9 = 3339U;
    static constexpr uint32_t header_for_f10 = 3845U;
    static constexpr uint32_t header_for_f11 = 4101U;
    static constexpr uint32_t header_start_f11 = 16781317U;
    static constexpr uint32_t header_end_f11   = 33558533U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    FPGA_Friendly_M61 shadow_f11;

    FPGA_Friendly_M60() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, bool v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, const std::string& s) {
        uint64_t h = header_f10;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f11() { /* Handled automatically */ }
    inline void fill_start_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f11, 4);
        c.ptr += 16;
    }
    inline void fill_end_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f11, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M59 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M60 shadow_f3;

    FPGA_Friendly_M59() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M58 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1025U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M59 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M58() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M57 {
public:
    static constexpr uint32_t header_for_f1 = 779U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M58 shadow_f2;

    FPGA_Friendly_M57() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M56 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M57 shadow_f2;

    FPGA_Friendly_M56() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M55 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1793U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M55() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M54 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2305U;
    static constexpr uint32_t header_for_f7 = 2571U;
    static constexpr uint32_t header_packed_start_f7 = 83888651U;
    static constexpr uint32_t header_end_f7   = 100665867U;
    static constexpr uint32_t header_for_f8 = 2821U;
    static constexpr uint32_t header_start_f8 = 16780037U;
    static constexpr uint32_t header_end_f8   = 33557253U;
    static constexpr uint32_t header_for_f9 = 3073U;
    static constexpr uint32_t header_for_f10 = 3333U;
    static constexpr uint32_t header_start_f10 = 16780549U;
    static constexpr uint32_t header_end_f10   = 33557765U;
    static constexpr uint32_t header_for_f11 = 3633U;
    static constexpr uint32_t header_for_f12 = 4193U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    std::vector<uint64_t> header_f7;
    FPGA_Friendly_M55 shadow_f8;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M56 shadow_f10;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

    FPGA_Friendly_M54() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f7(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f7; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f7; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() { /* Handled automatically */ }
    inline void fill_start_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f10, 4);
        c.ptr += 16;
    }
    inline void fill_end_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f10, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int64_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, bool v) {
        uint64_t h = header_f12;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M250 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1825U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M250() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M249 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 769U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M250 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M249() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M170 {
public:
    static constexpr uint32_t header_for_f1 = 513U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M170() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M173 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M173() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M181 {
public:
    static constexpr uint32_t header_for_f1 = 261U;

    std::vector<uint64_t> header_f1;

    FPGA_Friendly_M181() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_f1(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1.assign(count, h);
    }
    inline void fill_f1(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f1[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M180 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M180() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M179 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 1569U;
    static constexpr uint32_t header_for_f6 = 1797U;
    static constexpr uint32_t header_for_f7 = 2059U;
    static constexpr uint32_t header_for_f8 = 2337U;
    static constexpr uint32_t header_for_f9 = 3083U;
    static constexpr uint32_t header_for_f10 = 3329U;
    static constexpr uint32_t header_for_f11 = 3873U;
    static constexpr uint32_t header_for_f12 = 4101U;
    static constexpr uint32_t header_start_f12 = 16781317U;
    static constexpr uint32_t header_end_f12   = 33558533U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M180 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    FPGA_Friendly_M181 shadow_f12;

    FPGA_Friendly_M179() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, const std::string& s) {
        uint64_t h = header_f6;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() { /* Handled automatically */ }
    inline void fill_start_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f12, 4);
        c.ptr += 16;
    }
    inline void fill_end_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f12, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M178 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;

    FPGA_Friendly_M179 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M178() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M177 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 779U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M177() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M176 {
public:
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1291U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_start_f4 = 16779013U;
    static constexpr uint32_t header_end_f4   = 33556229U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;
    static constexpr uint32_t header_for_f6 = 2305U;
    static constexpr uint32_t header_for_f7 = 2817U;
    static constexpr uint32_t header_for_f8 = 3841U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M177 shadow_f4;
    FPGA_Friendly_M178 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M176() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M175 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;

    FPGA_Friendly_M176 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M175() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M174 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M175 shadow_f2;

    FPGA_Friendly_M174() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M172 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_start_f4 = 16779269U;
    static constexpr uint32_t header_end_f4   = 33556485U;
    static constexpr uint32_t header_for_f5 = 2309U;
    static constexpr uint32_t header_start_f5 = 16779525U;
    static constexpr uint32_t header_end_f5   = 33556741U;
    static constexpr uint32_t header_for_f6 = 3105U;
    static constexpr uint32_t header_for_f7 = 3617U;
    static constexpr uint32_t header_for_f8 = 3841U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M173 shadow_f4;
    FPGA_Friendly_M174 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M172() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M169 {
public:
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 1803U;
    static constexpr uint32_t header_for_f3 = 2565U;
    static constexpr uint32_t header_start_f3 = 16779781U;
    static constexpr uint32_t header_end_f3   = 33556997U;
    static constexpr uint32_t header_for_f4 = 2865U;
    static constexpr uint32_t header_for_f5 = 3077U;
    static constexpr uint32_t header_start_f5 = 16780293U;
    static constexpr uint32_t header_end_f5   = 33557509U;
    static constexpr uint32_t header_for_f6 = 3339U;
    static constexpr uint32_t header_for_f7 = 3585U;
    static constexpr uint32_t header_for_f8 = 4865U;
    static constexpr uint32_t header_for_f9 = 5125U;
    static constexpr uint32_t header_start_f9 = 16782341U;
    static constexpr uint32_t header_end_f9   = 33559557U;
    static constexpr uint32_t header_for_f10 = 5633U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M170 shadow_f3;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M171 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M172 shadow_f9;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M169() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() { /* Handled automatically */ }
    inline void fill_start_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f9, 4);
        c.ptr += 16;
    }
    inline void fill_end_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f9, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, uint32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M168 {
public:
    static constexpr uint32_t header_for_f1 = 1793U;
    static constexpr uint32_t header_for_f2 = 2053U;
    static constexpr uint32_t header_start_f2 = 16779269U;
    static constexpr uint32_t header_end_f2   = 33556485U;
    static constexpr uint32_t header_for_f3 = 2401U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M169 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M168() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M182 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1291U;
    static constexpr uint32_t header_for_f3 = 1537U;
    static constexpr uint32_t header_for_f4 = 1841U;
    static constexpr uint32_t header_for_f5 = 2561U;
    static constexpr uint32_t header_for_f6 = 2817U;
    static constexpr uint32_t header_for_f7 = 4385U;
    static constexpr uint32_t header_for_f8 = 6411U;
    static constexpr uint32_t header_for_f9 = 7681U;
    static constexpr uint32_t header_for_f10 = 7937U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M182() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, float v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, uint32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M167 {
public:
    static constexpr uint32_t header_for_f1 = 523U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M168 shadow_f2;
    FPGA_Friendly_M182 shadow_f3;

    FPGA_Friendly_M167() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M75 {
public:
    static constexpr uint32_t header_for_f1 = 305U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M75() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M74 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1825U;
    static constexpr uint32_t header_for_f4 = 2097U;
    static constexpr uint32_t header_packed_start_f4 = 83888177U;
    static constexpr uint32_t header_end_f4   = 100665393U;

    FPGA_Friendly_M75 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    std::vector<uint64_t> header_f4;

    FPGA_Friendly_M74() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f4(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f4; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f4; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M73 {
public:
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M74 shadow_f2;

    FPGA_Friendly_M73() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M77 {
public:
    static constexpr uint32_t header_for_f1 = 2315U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M77() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M99 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 3169U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M99() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M96 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M96() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M95 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_for_f5 = 2145U;
    static constexpr uint32_t header_for_f6 = 3361U;
    static constexpr uint32_t header_for_f7 = 3585U;
    static constexpr uint32_t header_for_f8 = 3841U;
    static constexpr uint32_t header_for_f9 = 4875U;
    static constexpr uint32_t header_for_f10 = 5121U;
    static constexpr uint32_t header_for_f11 = 5409U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M96 shadow_f2;
    uint64_t header_f3 = 0;
    std::vector<uint64_t> header_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M95() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4.assign(count, h);
    }
    inline void fill_f4(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f4[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, uint32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M94 {
public:
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M95 shadow_f2;

    FPGA_Friendly_M94() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M98 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 1537U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M98() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M97 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1809U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M98 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M97() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M91 {
public:
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1025U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M91() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M93 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 545U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M93() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M92 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1025U;

    FPGA_Friendly_M93 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M92() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M90 {
public:
    static constexpr uint32_t header_for_f1 = 769U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M90() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M89 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 817U;
    static constexpr uint32_t header_for_f3 = 1121U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M89() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M88 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 523U;

    FPGA_Friendly_M89 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M88() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M87 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1541U;
    static constexpr uint32_t header_for_f6 = 1797U;
    static constexpr uint32_t header_start_f6 = 16779013U;
    static constexpr uint32_t header_end_f6   = 33556229U;
    static constexpr uint32_t header_for_f7 = 3585U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M88 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M90 shadow_f6;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M87() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M86 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 769U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M87 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M86() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M85 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 609U;

    FPGA_Friendly_M86 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M85() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M84 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 1547U;
    static constexpr uint32_t header_for_f6 = 1793U;
    static constexpr uint32_t header_for_f7 = 2565U;
    static constexpr uint32_t header_start_f7 = 16779781U;
    static constexpr uint32_t header_end_f7   = 33556997U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M85 shadow_f7;

    FPGA_Friendly_M84() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M83 {
public:
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 1073U;
    static constexpr uint32_t header_for_f3 = 1803U;

    FPGA_Friendly_M84 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M83() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M82 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1029U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M82() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M81 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
    static constexpr uint32_t header_for_f5 = 1285U;
    static constexpr uint32_t header_start_f5 = 16778501U;
    static constexpr uint32_t header_end_f5   = 33555717U;
    static constexpr uint32_t header_for_f6 = 1537U;
    static constexpr uint32_t header_for_f7 = 2309U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M82 shadow_f4;
    FPGA_Friendly_M83 shadow_f5;
    uint64_t header_f6 = 0;
    std::vector<uint64_t> header_f7;

    FPGA_Friendly_M81() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7.assign(count, h);
    }
    inline void fill_f7(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f7[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M80 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M81 shadow_f2;

    FPGA_Friendly_M80() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M79 {
public:
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_start_f1 = 16778245U;
    static constexpr uint32_t header_end_f1   = 33555461U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_for_f3 = 1569U;

    FPGA_Friendly_M80 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M79() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M78 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 2821U;
    static constexpr uint32_t header_start_f2 = 16780037U;
    static constexpr uint32_t header_end_f2   = 33557253U;
    static constexpr uint32_t header_for_f3 = 3077U;
    static constexpr uint32_t header_start_f3 = 16780293U;
    static constexpr uint32_t header_end_f3   = 33557509U;
    static constexpr uint32_t header_for_f4 = 3339U;
    static constexpr uint32_t header_for_f5 = 3585U;
    static constexpr uint32_t header_for_f6 = 3845U;
    static constexpr uint32_t header_start_f6 = 16781061U;
    static constexpr uint32_t header_end_f6   = 33558277U;
    static constexpr uint32_t header_for_f7 = 4613U;
    static constexpr uint32_t header_start_f7 = 16781829U;
    static constexpr uint32_t header_end_f7   = 33559045U;

    FPGA_Friendly_M79 shadow_f1;
    FPGA_Friendly_M91 shadow_f2;
    FPGA_Friendly_M92 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M94 shadow_f6;
    FPGA_Friendly_M97 shadow_f7;

    FPGA_Friendly_M78() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M76 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1803U;
    static constexpr uint32_t header_for_f3 = 2053U;
    static constexpr uint32_t header_start_f3 = 16779269U;
    static constexpr uint32_t header_end_f3   = 33556485U;
    static constexpr uint32_t header_for_f4 = 2309U;
    static constexpr uint32_t header_start_f4 = 16779525U;
    static constexpr uint32_t header_end_f4   = 33556741U;

    FPGA_Friendly_M77 shadow_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M78 shadow_f3;
    FPGA_Friendly_M99 shadow_f4;

    FPGA_Friendly_M76() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M72 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M73 shadow_f2;
    FPGA_Friendly_M76 shadow_f3;

    FPGA_Friendly_M72() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M102 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_packed_start_f1 = 83886385U;
    static constexpr uint32_t header_end_f1   = 100663601U;
    static constexpr uint32_t header_for_f2 = 513U;

    std::vector<uint64_t> header_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M102() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
    }

    void reserve_f1(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f1(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f1; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f1; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M101 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1537U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2315U;
    static constexpr uint32_t header_for_f6 = 2827U;
    static constexpr uint32_t header_for_f7 = 3329U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M102 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M101() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M100 {
public:
    static constexpr uint32_t header_for_f1 = 2913U;
    static constexpr uint32_t header_for_f2 = 3077U;
    static constexpr uint32_t header_start_f2 = 16780293U;
    static constexpr uint32_t header_end_f2   = 33557509U;
    static constexpr uint32_t header_for_f3 = 3329U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M101 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M100() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M69 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1541U;
    static constexpr uint32_t header_for_f6 = 1841U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    std::vector<uint64_t> header_f5;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M69() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5.assign(count, h);
    }
    inline void fill_f5(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f5[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int64_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M71 {
public:
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1281U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M71() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M70 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 1297U;
    static constexpr uint32_t header_for_f3 = 2305U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M71 shadow_f4;

    FPGA_Friendly_M70() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M103 {
public:
    static constexpr uint32_t header_for_f1 = 529U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M103() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M68 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 3361U;
    static constexpr uint32_t header_for_f6 = 3845U;
    static constexpr uint32_t header_start_f6 = 16781061U;
    static constexpr uint32_t header_end_f6   = 33558277U;
    static constexpr uint32_t header_for_f7 = 4193U;
    static constexpr uint32_t header_for_f8 = 4353U;
    static constexpr uint32_t header_for_f9 = 4613U;
    static constexpr uint32_t header_start_f9 = 16781829U;
    static constexpr uint32_t header_end_f9   = 33559045U;
    static constexpr uint32_t header_for_f10 = 4869U;
    static constexpr uint32_t header_for_f11 = 5125U;
    static constexpr uint32_t header_start_f11 = 16782341U;
    static constexpr uint32_t header_end_f11   = 33559557U;
    static constexpr uint32_t header_for_f12 = 5637U;
    static constexpr uint32_t header_start_f12 = 16782853U;
    static constexpr uint32_t header_end_f12   = 33560069U;
    static constexpr uint32_t header_for_f13 = 5893U;
    static constexpr uint32_t header_start_f13 = 16783109U;
    static constexpr uint32_t header_end_f13   = 33560325U;
    static constexpr uint32_t header_for_f14 = 6411U;
    static constexpr uint32_t header_packed_start_f14 = 83892491U;
    static constexpr uint32_t header_end_f14   = 100669707U;
    static constexpr uint32_t header_for_f15 = 6913U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M69 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M70 shadow_f9;
    uint64_t header_f10 = 0;
    FPGA_Friendly_M72 shadow_f11;
    FPGA_Friendly_M100 shadow_f12;
    FPGA_Friendly_M103 shadow_f13;
    std::vector<uint64_t> header_f14;
    uint64_t header_f15 = 0;

    FPGA_Friendly_M68() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
        reserve_f15();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, bool v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() { /* Handled automatically */ }
    inline void fill_start_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f9, 4);
        c.ptr += 16;
    }
    inline void fill_end_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f9, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, const std::string& s) {
        uint64_t h = header_f10;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f11() { /* Handled automatically */ }
    inline void fill_start_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f11, 4);
        c.ptr += 16;
    }
    inline void fill_end_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f11, 4);
        c.ptr += 16;
    }
    void reserve_f12() { /* Handled automatically */ }
    inline void fill_start_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f12, 4);
        c.ptr += 16;
    }
    inline void fill_end_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f12, 4);
        c.ptr += 16;
    }
    void reserve_f13() { /* Handled automatically */ }
    inline void fill_start_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f13, 4);
        c.ptr += 16;
    }
    inline void fill_end_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f13, 4);
        c.ptr += 16;
    }
    void reserve_f14(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f14(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f14; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f14; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f15() {
        uint64_t h = 0; uint32_t id = header_for_f15; std::memcpy(&h, &id, 4);
        header_f15 = h;
    }
    inline void fill_f15(Cursor& c, int32_t v) {
        uint64_t h = header_f15;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M218 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M218() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M276 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1537U;
    static constexpr uint32_t header_for_f3 = 1793U;
    static constexpr uint32_t header_for_f4 = 2059U;
    static constexpr uint32_t header_for_f5 = 2305U;
    static constexpr uint32_t header_for_f6 = 2657U;
    static constexpr uint32_t header_for_f7 = 2849U;
    static constexpr uint32_t header_for_f8 = 3077U;
    static constexpr uint32_t header_for_f9 = 3329U;
    static constexpr uint32_t header_for_f10 = 3889U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M276() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, bool v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, const std::string& s) {
        uint64_t h = header_f8;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int64_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M275 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_packed_start_f1 = 83886337U;
    static constexpr uint32_t header_end_f1   = 100663553U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1121U;
    static constexpr uint32_t header_for_f5 = 1291U;
    static constexpr uint32_t header_for_f6 = 1537U;
    static constexpr uint32_t header_for_f7 = 1793U;
    static constexpr uint32_t header_for_f8 = 2145U;
    static constexpr uint32_t header_for_f9 = 2571U;
    static constexpr uint32_t header_for_f10 = 2849U;
    static constexpr uint32_t header_for_f11 = 4129U;

    std::vector<uint64_t> header_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M276 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M275() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f1(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f1; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f1; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, bool v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M274 {
public:
    static constexpr uint32_t header_for_f1 = 1797U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_start_f2 = 16779525U;
    static constexpr uint32_t header_end_f2   = 33556741U;
    static constexpr uint32_t header_for_f3 = 2593U;

    std::vector<uint64_t> header_f1;
    FPGA_Friendly_M275 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M274() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1.assign(count, h);
    }
    inline void fill_f1(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f1[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M273 {
public:
    static constexpr uint32_t header_for_f1 = 1035U;
    static constexpr uint32_t header_for_f2 = 2657U;
    static constexpr uint32_t header_for_f3 = 2817U;
    static constexpr uint32_t header_for_f4 = 3329U;
    static constexpr uint32_t header_for_f5 = 3873U;
    static constexpr uint32_t header_for_f6 = 4101U;
    static constexpr uint32_t header_start_f6 = 16781317U;
    static constexpr uint32_t header_end_f6   = 33558533U;
    static constexpr uint32_t header_for_f7 = 4619U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M274 shadow_f6;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M273() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M272 {
public:
    static constexpr uint32_t header_for_f1 = 523U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 2315U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M273 shadow_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M272() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M195 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M195() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M194 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 769U;

    FPGA_Friendly_M195 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M194() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M126 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1025U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M126() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M125 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;

    FPGA_Friendly_M126 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M125() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M128 {
public:
    static constexpr uint32_t header_for_f1 = 769U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M128() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M127 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1797U;
    static constexpr uint32_t header_start_f2 = 16779013U;
    static constexpr uint32_t header_end_f2   = 33556229U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M128 shadow_f2;

    FPGA_Friendly_M127() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M124 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1377U;
    static constexpr uint32_t header_for_f5 = 1889U;
    static constexpr uint32_t header_for_f6 = 2561U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M125 shadow_f2;
    FPGA_Friendly_M127 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M124() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M123 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M124 shadow_f2;

    FPGA_Friendly_M123() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M251 {
public:
    static constexpr uint32_t header_for_f1 = 1841U;
    static constexpr uint32_t header_for_f2 = 2305U;
    static constexpr uint32_t header_for_f3 = 2561U;
    static constexpr uint32_t header_for_f4 = 2827U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M251() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M14() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M13 {
public:
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_for_f3 = 1537U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M13() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M13 shadow_f2;

    FPGA_Friendly_M12() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr uint32_t header_for_f1 = 2097U;
    static constexpr uint32_t header_for_f2 = 2561U;
    static constexpr uint32_t header_for_f3 = 2817U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M11() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 2049U;
    static constexpr uint32_t header_for_f7 = 2337U;
    static constexpr uint32_t header_for_f8 = 2565U;
    static constexpr uint32_t header_start_f8 = 16779781U;
    static constexpr uint32_t header_end_f8   = 33556997U;
    static constexpr uint32_t header_for_f9 = 3121U;
    static constexpr uint32_t header_for_f10 = 3361U;
    static constexpr uint32_t header_for_f11 = 3633U;

    FPGA_Friendly_M11 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M12 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M14 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M10() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int64_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int64_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr uint32_t header_for_f1 = 801U;
    static constexpr uint32_t header_for_f2 = 1121U;
    static constexpr uint32_t header_for_f3 = 1329U;
    static constexpr uint32_t header_for_f4 = 1537U;
    static constexpr uint32_t header_for_f5 = 1825U;
    static constexpr uint32_t header_for_f6 = 2561U;
    static constexpr uint32_t header_for_f7 = 2849U;
    static constexpr uint32_t header_for_f8 = 3105U;
    static constexpr uint32_t header_for_f9 = 3633U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M32() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int64_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M42 {
public:
    static constexpr uint32_t header_for_f1 = 513U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M42() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M53 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1073U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M54 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M53() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M52 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_for_f6 = 1825U;
    static constexpr uint32_t header_for_f7 = 2053U;
    static constexpr uint32_t header_for_f8 = 3169U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    std::vector<uint64_t> header_f7;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M52() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f8();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7.assign(count, h);
    }
    inline void fill_f7(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f7[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, bool v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M51 {
public:
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_start_f1 = 16778757U;
    static constexpr uint32_t header_end_f1   = 33555973U;
    static constexpr uint32_t header_for_f2 = 1793U;
    static constexpr uint32_t header_for_f3 = 2053U;
    static constexpr uint32_t header_start_f3 = 16779269U;
    static constexpr uint32_t header_end_f3   = 33556485U;

    FPGA_Friendly_M52 shadow_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M53 shadow_f3;

    FPGA_Friendly_M51() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M50 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 529U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1329U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M50() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M49 {
public:
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_start_f1 = 16778757U;
    static constexpr uint32_t header_end_f1   = 33555973U;
    static constexpr uint32_t header_for_f2 = 2059U;
    static constexpr uint32_t header_for_f3 = 2309U;
    static constexpr uint32_t header_start_f3 = 16779525U;
    static constexpr uint32_t header_end_f3   = 33556741U;

    FPGA_Friendly_M50 shadow_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M51 shadow_f3;

    FPGA_Friendly_M49() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M33 {
public:
    static constexpr uint32_t header_for_f1 = 267U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M33() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr uint32_t header_for_f1 = 545U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M31() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M30 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M31 shadow_f2;
    FPGA_Friendly_M32 shadow_f3;

    FPGA_Friendly_M30() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 1585U;

    FPGA_Friendly_M30 shadow_f1;
    FPGA_Friendly_M33 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M29() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M28 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1547U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2049U;
    static constexpr uint32_t header_for_f7 = 2571U;
    static constexpr uint32_t header_for_f8 = 3329U;
    static constexpr uint32_t header_for_f9 = 3595U;
    static constexpr uint32_t header_packed_start_f9 = 83889675U;
    static constexpr uint32_t header_end_f9   = 100666891U;
    static constexpr uint32_t header_for_f10 = 4613U;
    static constexpr uint32_t header_for_f11 = 4875U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M29 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    std::vector<uint64_t> header_f9;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M28() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f9(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f9; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f9; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, const std::string& s) {
        uint64_t h = header_f10;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, float v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 865U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_start_f4 = 16778501U;
    static constexpr uint32_t header_end_f4   = 33555717U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_for_f6 = 2305U;
    static constexpr uint32_t header_for_f7 = 2849U;
    static constexpr uint32_t header_for_f8 = 3169U;
    static constexpr uint32_t header_for_f9 = 3329U;
    static constexpr uint32_t header_for_f10 = 3585U;
    static constexpr uint32_t header_for_f11 = 3841U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M28 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M27() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, bool v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1291U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M27 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M26() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1633U;

    FPGA_Friendly_M26 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M25() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1285U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M25 shadow_f3;
    std::vector<uint64_t> header_f4;

    FPGA_Friendly_M24() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4.assign(count, h);
    }
    inline void fill_f4(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f4[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M24 shadow_f3;

    FPGA_Friendly_M23() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 865U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 2305U;
    static constexpr uint32_t header_for_f6 = 2817U;
    static constexpr uint32_t header_for_f7 = 3329U;
    static constexpr uint32_t header_for_f8 = 4129U;
    static constexpr uint32_t header_for_f9 = 4401U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M23 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M22() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int64_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M255 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1035U;
    static constexpr uint32_t header_for_f5 = 1547U;
    static constexpr uint32_t header_for_f6 = 1793U;
    static constexpr uint32_t header_for_f7 = 2097U;
    static constexpr uint32_t header_for_f8 = 2401U;
    static constexpr uint32_t header_for_f9 = 2561U;
    static constexpr uint32_t header_for_f10 = 2817U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M255() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int64_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, bool v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, uint32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M254 {
public:
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    static constexpr uint32_t header_for_f3 = 1585U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M255 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M254() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_for_f2 = 1633U;
    static constexpr uint32_t header_for_f3 = 2081U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M9() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M9 shadow_f2;

    FPGA_Friendly_M8() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M4 shadow_f2;
    FPGA_Friendly_M8 shadow_f3;

    FPGA_Friendly_M3() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M199 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 801U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M199() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M198 {
public:
    static constexpr uint32_t header_for_f1 = 1285U;
    static constexpr uint32_t header_for_f2 = 2053U;
    static constexpr uint32_t header_start_f2 = 16779269U;
    static constexpr uint32_t header_end_f2   = 33556485U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M199 shadow_f2;

    FPGA_Friendly_M198() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M202 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 513U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M202() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M200 {
public:
    static constexpr uint32_t header_for_f1 = 1313U;
    static constexpr uint32_t header_for_f2 = 1841U;
    static constexpr uint32_t header_for_f3 = 2053U;
    static constexpr uint32_t header_start_f3 = 16779269U;
    static constexpr uint32_t header_end_f3   = 33556485U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M201 shadow_f3;

    FPGA_Friendly_M200() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M205 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1073U;
    static constexpr uint32_t header_for_f5 = 1537U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M205() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M204 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1291U;
    static constexpr uint32_t header_for_f6 = 1541U;
    static constexpr uint32_t header_start_f6 = 16778757U;
    static constexpr uint32_t header_end_f6   = 33555973U;
    static constexpr uint32_t header_for_f7 = 1803U;
    static constexpr uint32_t header_for_f8 = 3873U;

    FPGA_Friendly_M205 shadow_f1;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M206 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M204() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3.assign(count, h);
    }
    inline void fill_f3(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f3[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M203 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1121U;

    FPGA_Friendly_M204 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M203() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M197 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 2053U;
    static constexpr uint32_t header_start_f3 = 16779269U;
    static constexpr uint32_t header_end_f3   = 33556485U;
    static constexpr uint32_t header_for_f4 = 2309U;
    static constexpr uint32_t header_start_f4 = 16779525U;
    static constexpr uint32_t header_end_f4   = 33556741U;
    static constexpr uint32_t header_for_f5 = 2821U;
    static constexpr uint32_t header_start_f5 = 16780037U;
    static constexpr uint32_t header_end_f5   = 33557253U;
    static constexpr uint32_t header_for_f6 = 3077U;
    static constexpr uint32_t header_start_f6 = 16780293U;
    static constexpr uint32_t header_end_f6   = 33557509U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M198 shadow_f3;
    FPGA_Friendly_M200 shadow_f4;
    FPGA_Friendly_M202 shadow_f5;
    FPGA_Friendly_M203 shadow_f6;

    FPGA_Friendly_M197() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M150 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1281U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M150() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M149 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 561U;

    FPGA_Friendly_M150 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M149() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M148 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1025U;

    FPGA_Friendly_M149 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M148() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M147 {
public:
    static constexpr uint32_t header_for_f1 = 2049U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_start_f2 = 16779525U;
    static constexpr uint32_t header_end_f2   = 33556741U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M148 shadow_f2;

    FPGA_Friendly_M147() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M229 {
public:
    static constexpr uint32_t header_for_f1 = 609U;
    static constexpr uint32_t header_for_f2 = 771U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M229() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, double v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M227 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1291U;
    static constexpr uint32_t header_for_f4 = 1569U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_start_f5 = 16779013U;
    static constexpr uint32_t header_end_f5   = 33556229U;
    static constexpr uint32_t header_for_f6 = 2049U;
    static constexpr uint32_t header_for_f7 = 3073U;
    static constexpr uint32_t header_for_f8 = 3333U;
    static constexpr uint32_t header_start_f8 = 16780549U;
    static constexpr uint32_t header_end_f8   = 33557765U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M228 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M229 shadow_f8;

    FPGA_Friendly_M227() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M289 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M289() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M288 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 1537U;
    static constexpr uint32_t header_for_f3 = 2059U;
    static constexpr uint32_t header_for_f4 = 2817U;
    static constexpr uint32_t header_for_f5 = 3377U;
    static constexpr uint32_t header_for_f6 = 3841U;
    static constexpr uint32_t header_for_f7 = 4097U;
    static constexpr uint32_t header_for_f8 = 4353U;
    static constexpr uint32_t header_for_f9 = 5131U;
    static constexpr uint32_t header_for_f10 = 5473U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M288() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, bool v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M287 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1281U;
    static constexpr uint32_t header_for_f5 = 1569U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M288 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M287() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M286 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1121U;

    FPGA_Friendly_M287 shadow_f1;
    FPGA_Friendly_M289 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M286() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M285 {
public:
    static constexpr uint32_t header_for_f1 = 273U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    FPGA_Friendly_M286 shadow_f4;

    FPGA_Friendly_M285() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3.assign(count, h);
    }
    inline void fill_f3(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f3[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M152 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M152() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M151 {
public:
    static constexpr uint32_t header_for_f1 = 353U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M151() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M146 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M146() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M145 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 769U;

    FPGA_Friendly_M146 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M145() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M144 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1793U;
    static constexpr uint32_t header_for_f4 = 2049U;
    static constexpr uint32_t header_for_f5 = 2401U;
    static constexpr uint32_t header_for_f6 = 2561U;
    static constexpr uint32_t header_for_f7 = 2821U;
    static constexpr uint32_t header_start_f7 = 16780037U;
    static constexpr uint32_t header_end_f7   = 33557253U;
    static constexpr uint32_t header_for_f8 = 3083U;
    static constexpr uint32_t header_for_f9 = 3425U;
    static constexpr uint32_t header_for_f10 = 3617U;
    static constexpr uint32_t header_for_f11 = 3841U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M145 shadow_f7;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M144() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, float v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, bool v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M143 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_packed_start_f5 = 83887617U;
    static constexpr uint32_t header_end_f5   = 100664833U;
    static constexpr uint32_t header_for_f6 = 1793U;
    static constexpr uint32_t header_for_f7 = 2059U;
    static constexpr uint32_t header_for_f8 = 2315U;
    static constexpr uint32_t header_for_f9 = 2565U;
    static constexpr uint32_t header_for_f10 = 3169U;
    static constexpr uint32_t header_for_f11 = 3329U;
    static constexpr uint32_t header_for_f12 = 3845U;
    static constexpr uint32_t header_start_f12 = 16781061U;
    static constexpr uint32_t header_end_f12   = 33558277U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M144 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    std::vector<uint64_t> header_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    FPGA_Friendly_M147 shadow_f12;

    FPGA_Friendly_M143() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f5(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f5; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f5; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, float v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, const std::string& s) {
        uint64_t h = header_f9;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, bool v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, uint32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() { /* Handled automatically */ }
    inline void fill_start_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f12, 4);
        c.ptr += 16;
    }
    inline void fill_end_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f12, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M142 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1795U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M143 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M142() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M141 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M142 shadow_f2;

    FPGA_Friendly_M141() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M140 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1035U;
    static constexpr uint32_t header_packed_start_f3 = 83887115U;
    static constexpr uint32_t header_end_f3   = 100664331U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2817U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_start_f7 = 16780293U;
    static constexpr uint32_t header_end_f7   = 33557509U;
    static constexpr uint32_t header_for_f8 = 3377U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M141 shadow_f2;
    std::vector<uint64_t> header_f3;
    FPGA_Friendly_M151 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M152 shadow_f7;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M140() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f3(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f3; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f3; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int64_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M34 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1793U;
    static constexpr uint32_t header_for_f5 = 2049U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M34() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M186 {
public:
    static constexpr uint32_t header_for_f1 = 513U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M186() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M184 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 2081U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M184() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M185 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 1803U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M185() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M183 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1537U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;
    static constexpr uint32_t header_for_f6 = 2315U;
    static constexpr uint32_t header_packed_start_f6 = 83888395U;
    static constexpr uint32_t header_end_f6   = 100665611U;

    FPGA_Friendly_M184 shadow_f1;
    FPGA_Friendly_M185 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M186 shadow_f5;
    std::vector<uint64_t> header_f6;

    FPGA_Friendly_M183() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f6(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f6; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f6; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M270 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1281U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M270() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M110 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1035U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1633U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M110() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M109 {
public:
    static constexpr uint32_t header_for_f1 = 1547U;
    static constexpr uint32_t header_for_f2 = 1825U;
    static constexpr uint32_t header_for_f3 = 2059U;
    static constexpr uint32_t header_for_f4 = 2309U;
    static constexpr uint32_t header_start_f4 = 16779525U;
    static constexpr uint32_t header_end_f4   = 33556741U;
    static constexpr uint32_t header_for_f5 = 2561U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M110 shadow_f4;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M109() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M108 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M109 shadow_f2;

    FPGA_Friendly_M108() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M67 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1073U;
    static constexpr uint32_t header_for_f4 = 1889U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2305U;

    std::vector<uint64_t> header_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M67() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1.assign(count, h);
    }
    inline void fill_f1(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f1[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2353U;
    static constexpr uint32_t header_for_f7 = 2561U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M20() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int64_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M21() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1035U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_start_f4 = 16779269U;
    static constexpr uint32_t header_end_f4   = 33556485U;
    static constexpr uint32_t header_for_f5 = 2309U;
    static constexpr uint32_t header_start_f5 = 16779525U;
    static constexpr uint32_t header_end_f5   = 33556741U;
    static constexpr uint32_t header_for_f6 = 3585U;
    static constexpr uint32_t header_for_f7 = 3841U;
    static constexpr uint32_t header_for_f8 = 4129U;
    static constexpr uint32_t header_for_f9 = 4641U;
    static constexpr uint32_t header_for_f10 = 4865U;
    static constexpr uint32_t header_for_f11 = 5125U;
    static constexpr uint32_t header_for_f12 = 5425U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M20 shadow_f4;
    FPGA_Friendly_M21 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

    FPGA_Friendly_M19() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, const std::string& s) {
        uint64_t h = header_f11;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, int64_t v) {
        uint64_t h = header_f12;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M230 {
public:
    static constexpr uint32_t header_for_f1 = 353U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M230() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M135 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 2081U;
    static constexpr uint32_t header_for_f7 = 3073U;
    static constexpr uint32_t header_for_f8 = 3329U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M135() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M192 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1025U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M192() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M191 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1793U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;
    static constexpr uint32_t header_for_f6 = 2305U;
    static constexpr uint32_t header_for_f7 = 3873U;
    static constexpr uint32_t header_for_f8 = 4353U;
    static constexpr uint32_t header_for_f9 = 5121U;
    static constexpr uint32_t header_for_f10 = 6155U;
    static constexpr uint32_t header_for_f11 = 6657U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M192 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M191() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, float v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M190 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1547U;
    static constexpr uint32_t header_for_f5 = 2049U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M191 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M190() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M189 {
public:
    static constexpr uint32_t header_for_f1 = 1281U;
    static constexpr uint32_t header_for_f2 = 1541U;
    static constexpr uint32_t header_start_f2 = 16778757U;
    static constexpr uint32_t header_end_f2   = 33555973U;
    static constexpr uint32_t header_for_f3 = 1825U;
    static constexpr uint32_t header_for_f4 = 2081U;
    static constexpr uint32_t header_for_f5 = 2353U;
    static constexpr uint32_t header_for_f6 = 2593U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M190 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M189() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M188 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M188() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M187 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1797U;
    static constexpr uint32_t header_start_f2 = 16779013U;
    static constexpr uint32_t header_end_f2   = 33556229U;
    static constexpr uint32_t header_for_f3 = 2571U;
    static constexpr uint32_t header_for_f4 = 2821U;
    static constexpr uint32_t header_start_f4 = 16780037U;
    static constexpr uint32_t header_end_f4   = 33557253U;
    static constexpr uint32_t header_for_f5 = 3121U;
    static constexpr uint32_t header_for_f6 = 4097U;
    static constexpr uint32_t header_for_f7 = 4897U;
    static constexpr uint32_t header_for_f8 = 5121U;
    static constexpr uint32_t header_for_f9 = 6401U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M188 shadow_f2;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M189 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M187() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, uint32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M134 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1035U;
    static constexpr uint32_t header_for_f4 = 1281U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M135 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M134() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M133 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_for_f4 = 3339U;
    static constexpr uint32_t header_for_f5 = 3589U;
    static constexpr uint32_t header_start_f5 = 16780805U;
    static constexpr uint32_t header_end_f5   = 33558021U;
    static constexpr uint32_t header_for_f6 = 4101U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M134 shadow_f5;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M133() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, const std::string& s) {
        uint64_t h = header_f6;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M64 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M64() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M253 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1121U;

    FPGA_Friendly_M254 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M253() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M121 {
public:
    static constexpr uint32_t header_for_f1 = 523U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M121() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M120 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 779U;

    std::vector<uint64_t> header_f1;
    std::vector<uint64_t> header_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M120() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f3();
    }

    void reserve_f1(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1.assign(count, h);
    }
    inline void fill_f1(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f1[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2.assign(count, h);
    }
    inline void fill_f2(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f2[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M119 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1841U;
    static constexpr uint32_t header_for_f4 = 2315U;
    static constexpr uint32_t header_for_f5 = 2561U;
    static constexpr uint32_t header_for_f6 = 3845U;
    static constexpr uint32_t header_start_f6 = 16781061U;
    static constexpr uint32_t header_end_f6   = 33558277U;
    static constexpr uint32_t header_for_f7 = 4097U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M120 shadow_f6;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M119() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M118 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M119 shadow_f2;

    FPGA_Friendly_M118() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M117 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M118 shadow_f2;

    FPGA_Friendly_M117() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M116 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;

    FPGA_Friendly_M117 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M116() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M115 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;

    FPGA_Friendly_M116 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M115() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M114 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1313U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M115 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M114() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M113 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;

    FPGA_Friendly_M114 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M113() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M112 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;

    FPGA_Friendly_M113 shadow_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M121 shadow_f3;

    FPGA_Friendly_M112() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M111 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 1569U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 2053U;
    static constexpr uint32_t header_for_f7 = 2561U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M112 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M111() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, const std::string& s) {
        uint64_t h = header_f6;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M66 {
public:
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_start_f1 = 16778245U;
    static constexpr uint32_t header_end_f1   = 33555461U;
    static constexpr uint32_t header_for_f2 = 1377U;
    static constexpr uint32_t header_for_f3 = 1569U;

    FPGA_Friendly_M67 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M66() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M63 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 817U;

    FPGA_Friendly_M64 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M63() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M271 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M272 shadow_f2;

    FPGA_Friendly_M271() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M269 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 3339U;
    static constexpr uint32_t header_for_f5 = 3589U;
    static constexpr uint32_t header_start_f5 = 16780805U;
    static constexpr uint32_t header_end_f5   = 33558021U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M270 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M271 shadow_f5;

    FPGA_Friendly_M269() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M257 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_packed_start_f2 = 83886625U;
    static constexpr uint32_t header_end_f2   = 100663841U;
    static constexpr uint32_t header_for_f3 = 1025U;

    uint64_t header_f1 = 0;
    std::vector<uint64_t> header_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M257() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f2(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f2; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f2; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M256 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 779U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2049U;
    static constexpr uint32_t header_packed_start_f6 = 83888129U;
    static constexpr uint32_t header_end_f6   = 100665345U;
    static constexpr uint32_t header_for_f7 = 2309U;
    static constexpr uint32_t header_start_f7 = 16779525U;
    static constexpr uint32_t header_end_f7   = 33556741U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    std::vector<uint64_t> header_f6;
    FPGA_Friendly_M257 shadow_f7;

    FPGA_Friendly_M256() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f6(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f6(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f6; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f6; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M262 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 769U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M262() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M261 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1281U;

    FPGA_Friendly_M262 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M261() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M266 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M266() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M265 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1793U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M266 shadow_f4;

    FPGA_Friendly_M265() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M264 {
public:
    static constexpr uint32_t header_for_f1 = 1797U;
    static constexpr uint32_t header_start_f1 = 16779013U;
    static constexpr uint32_t header_end_f1   = 33556229U;
    static constexpr uint32_t header_for_f2 = 2049U;
    static constexpr uint32_t header_for_f3 = 2315U;

    FPGA_Friendly_M265 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M264() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M268 {
public:
    static constexpr uint32_t header_for_f1 = 259U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 801U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M269 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M268() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M277 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1377U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M277() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M267 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1035U;

    FPGA_Friendly_M268 shadow_f1;
    FPGA_Friendly_M277 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M267() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M278 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M278() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M263 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1377U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_for_f6 = 2053U;
    static constexpr uint32_t header_start_f6 = 16779269U;
    static constexpr uint32_t header_end_f6   = 33556485U;
    static constexpr uint32_t header_for_f7 = 2305U;
    static constexpr uint32_t header_for_f8 = 2565U;
    static constexpr uint32_t header_start_f8 = 16779781U;
    static constexpr uint32_t header_end_f8   = 33556997U;
    static constexpr uint32_t header_for_f9 = 3361U;
    static constexpr uint32_t header_for_f10 = 3589U;
    static constexpr uint32_t header_start_f10 = 16780805U;
    static constexpr uint32_t header_end_f10   = 33558021U;
    static constexpr uint32_t header_for_f11 = 3841U;
    static constexpr uint32_t header_for_f12 = 4097U;
    static constexpr uint32_t header_for_f13 = 4609U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M264 shadow_f6;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M267 shadow_f8;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M278 shadow_f10;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    uint64_t header_f13 = 0;

    FPGA_Friendly_M263() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() { /* Handled automatically */ }
    inline void fill_start_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f10, 4);
        c.ptr += 16;
    }
    inline void fill_end_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f10, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, uint32_t v) {
        uint64_t h = header_f12;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, int32_t v) {
        uint64_t h = header_f13;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M260 {
public:
    static constexpr uint32_t header_for_f1 = 771U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1537U;
    static constexpr uint32_t header_for_f5 = 2593U;
    static constexpr uint32_t header_for_f6 = 2849U;
    static constexpr uint32_t header_for_f7 = 3083U;
    static constexpr uint32_t header_for_f8 = 3339U;
    static constexpr uint32_t header_for_f9 = 3589U;
    static constexpr uint32_t header_start_f9 = 16780805U;
    static constexpr uint32_t header_end_f9   = 33558021U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M261 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M263 shadow_f9;

    FPGA_Friendly_M260() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, float v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() { /* Handled automatically */ }
    inline void fill_start_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f9, 4);
        c.ptr += 16;
    }
    inline void fill_end_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f9, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M259 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 2145U;
    static constexpr uint32_t header_for_f5 = 2315U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M260 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M259() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M279 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M279() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M258 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_start_f4 = 16778501U;
    static constexpr uint32_t header_end_f4   = 33555717U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M259 shadow_f2;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M279 shadow_f4;

    FPGA_Friendly_M258() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M280 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1291U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M280() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M252 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_for_f5 = 1569U;
    static constexpr uint32_t header_for_f6 = 1803U;
    static constexpr uint32_t header_for_f7 = 2309U;
    static constexpr uint32_t header_start_f7 = 16779525U;
    static constexpr uint32_t header_end_f7   = 33556741U;
    static constexpr uint32_t header_for_f8 = 2565U;
    static constexpr uint32_t header_start_f8 = 16779781U;
    static constexpr uint32_t header_end_f8   = 33556997U;
    static constexpr uint32_t header_for_f9 = 2827U;
    static constexpr uint32_t header_for_f10 = 3077U;
    static constexpr uint32_t header_start_f10 = 16780293U;
    static constexpr uint32_t header_end_f10   = 33557509U;
    static constexpr uint32_t header_for_f11 = 3361U;
    static constexpr uint32_t header_for_f12 = 3681U;
    static constexpr uint32_t header_for_f13 = 4357U;
    static constexpr uint32_t header_start_f13 = 16781573U;
    static constexpr uint32_t header_end_f13   = 33558789U;
    static constexpr uint32_t header_for_f14 = 4609U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M253 shadow_f7;
    FPGA_Friendly_M256 shadow_f8;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M258 shadow_f10;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    FPGA_Friendly_M280 shadow_f13;
    uint64_t header_f14 = 0;

    FPGA_Friendly_M252() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
        reserve_f14();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() { /* Handled automatically */ }
    inline void fill_start_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f10, 4);
        c.ptr += 16;
    }
    inline void fill_end_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f10, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, bool v) {
        uint64_t h = header_f12;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f13() { /* Handled automatically */ }
    inline void fill_start_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f13, 4);
        c.ptr += 16;
    }
    inline void fill_end_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f13, 4);
        c.ptr += 16;
    }
    void reserve_f14() {
        uint64_t h = 0; uint32_t id = header_for_f14; std::memcpy(&h, &id, 4);
        header_f14 = h;
    }
    inline void fill_f14(Cursor& c, int32_t v) {
        uint64_t h = header_f14;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M65 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 1281U;
    static constexpr uint32_t header_for_f6 = 1547U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M65() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M45 {
public:
    static constexpr uint32_t header_for_f1 = 545U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M45() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M41 {
public:
    static constexpr uint32_t header_for_f1 = 1281U;
    static constexpr uint32_t header_for_f2 = 1569U;
    static constexpr uint32_t header_for_f3 = 1793U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_start_f4 = 16779269U;
    static constexpr uint32_t header_end_f4   = 33556485U;
    static constexpr uint32_t header_for_f5 = 2353U;
    static constexpr uint32_t header_for_f6 = 2827U;
    static constexpr uint32_t header_for_f7 = 3329U;
    static constexpr uint32_t header_for_f8 = 3585U;
    static constexpr uint32_t header_for_f9 = 3841U;
    static constexpr uint32_t header_for_f10 = 4101U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M42 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M41() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, uint32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, const std::string& s) {
        uint64_t h = header_f10;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M40 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_start_f4 = 16778501U;
    static constexpr uint32_t header_end_f4   = 33555717U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 3329U;
    static constexpr uint32_t header_for_f7 = 3585U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M41 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M40() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M39 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 801U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M39() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M38 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 785U;
    static constexpr uint32_t header_for_f3 = 2561U;
    static constexpr uint32_t header_for_f4 = 2821U;
    static constexpr uint32_t header_start_f4 = 16780037U;
    static constexpr uint32_t header_end_f4   = 33557253U;
    static constexpr uint32_t header_for_f5 = 3077U;
    static constexpr uint32_t header_start_f5 = 16780293U;
    static constexpr uint32_t header_end_f5   = 33557509U;
    static constexpr uint32_t header_for_f6 = 3329U;
    static constexpr uint32_t header_for_f7 = 3585U;
    static constexpr uint32_t header_for_f8 = 4097U;
    static constexpr uint32_t header_for_f9 = 4609U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M39 shadow_f4;
    FPGA_Friendly_M40 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M38() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M37 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1121U;

    FPGA_Friendly_M38 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M37() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M48 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 779U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M48() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M62 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M62() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M47 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 2053U;
    static constexpr uint32_t header_start_f3 = 16779269U;
    static constexpr uint32_t header_end_f3   = 33556485U;
    static constexpr uint32_t header_for_f4 = 2305U;

    FPGA_Friendly_M48 shadow_f1;
    FPGA_Friendly_M49 shadow_f2;
    FPGA_Friendly_M62 shadow_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M47() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M46 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_for_f4 = 3077U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M47 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M46() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M43 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 561U;

    FPGA_Friendly_M44 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M43() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M36 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_start_f4 = 16778501U;
    static constexpr uint32_t header_end_f4   = 33555717U;
    static constexpr uint32_t header_for_f5 = 1585U;
    static constexpr uint32_t header_for_f6 = 1889U;
    static constexpr uint32_t header_for_f7 = 2053U;
    static constexpr uint32_t header_start_f7 = 16779269U;
    static constexpr uint32_t header_end_f7   = 33556485U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M37 shadow_f2;
    FPGA_Friendly_M43 shadow_f3;
    FPGA_Friendly_M45 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M46 shadow_f7;

    FPGA_Friendly_M36() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, bool v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M35 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1797U;
    static constexpr uint32_t header_start_f3 = 16779013U;
    static constexpr uint32_t header_end_f3   = 33556229U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_start_f4 = 16779269U;
    static constexpr uint32_t header_end_f4   = 33556485U;
    static constexpr uint32_t header_for_f5 = 2593U;
    static constexpr uint32_t header_for_f6 = 2827U;
    static constexpr uint32_t header_for_f7 = 3089U;
    static constexpr uint32_t header_for_f8 = 3329U;
    static constexpr uint32_t header_for_f9 = 3585U;
    static constexpr uint32_t header_for_f10 = 4641U;
    static constexpr uint32_t header_for_f11 = 5153U;
    static constexpr uint32_t header_for_f12 = 5665U;
    static constexpr uint32_t header_for_f13 = 5893U;
    static constexpr uint32_t header_start_f13 = 16783109U;
    static constexpr uint32_t header_end_f13   = 33560325U;
    static constexpr uint32_t header_for_f14 = 6145U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M36 shadow_f2;
    FPGA_Friendly_M63 shadow_f3;
    FPGA_Friendly_M65 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    FPGA_Friendly_M66 shadow_f13;
    uint64_t header_f14 = 0;

    FPGA_Friendly_M35() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
        reserve_f14();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint64_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, int32_t v) {
        uint64_t h = header_f12;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f13() { /* Handled automatically */ }
    inline void fill_start_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f13, 4);
        c.ptr += 16;
    }
    inline void fill_end_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f13, 4);
        c.ptr += 16;
    }
    void reserve_f14() {
        uint64_t h = 0; uint32_t id = header_for_f14; std::memcpy(&h, &id, 4);
        header_f14 = h;
    }
    inline void fill_f14(Cursor& c, uint32_t v) {
        uint64_t h = header_f14;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M222 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_for_f6 = 1797U;
    static constexpr uint32_t header_for_f7 = 2097U;
    static constexpr uint32_t header_for_f8 = 2305U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M222() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, const std::string& s) {
        uint64_t h = header_f6;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int64_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M138 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 769U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M138() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1841U;
    static constexpr uint32_t header_for_f5 = 2097U;
    static constexpr uint32_t header_for_f6 = 2305U;
    static constexpr uint32_t header_for_f7 = 2561U;
    static constexpr uint32_t header_for_f8 = 2821U;
    static constexpr uint32_t header_start_f8 = 16780037U;
    static constexpr uint32_t header_end_f8   = 33557253U;
    static constexpr uint32_t header_for_f9 = 3073U;
    static constexpr uint32_t header_for_f10 = 3361U;
    static constexpr uint32_t header_for_f11 = 3617U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M19 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M18() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, uint32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M153 {
public:
    static constexpr uint32_t header_for_f1 = 513U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M153() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M139 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;
    static constexpr uint32_t header_for_f4 = 1569U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2305U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M140 shadow_f2;
    FPGA_Friendly_M153 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M139() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M137 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M138 shadow_f3;
    FPGA_Friendly_M139 shadow_f4;

    FPGA_Friendly_M137() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1291U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M18 shadow_f2;
    FPGA_Friendly_M22 shadow_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M17() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr uint32_t header_for_f1 = 1285U;
    static constexpr uint32_t header_start_f1 = 16778501U;
    static constexpr uint32_t header_end_f1   = 33555717U;
    static constexpr uint32_t header_for_f2 = 1569U;

    FPGA_Friendly_M17 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M16() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 2401U;

    FPGA_Friendly_M16 shadow_f1;
    FPGA_Friendly_M34 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M15() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M2 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_packed_start_f2 = 83886849U;
    static constexpr uint32_t header_end_f2   = 100664065U;

    uint64_t header_f1 = 0;
    std::vector<uint64_t> header_f2;

    FPGA_Friendly_M2() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f2(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f2; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f2; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M1 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_for_f4 = 1329U;
    static constexpr uint32_t header_for_f5 = 2821U;
    static constexpr uint32_t header_start_f5 = 16780037U;
    static constexpr uint32_t header_end_f5   = 33557253U;
    static constexpr uint32_t header_for_f6 = 3077U;
    static constexpr uint32_t header_start_f6 = 16780293U;
    static constexpr uint32_t header_end_f6   = 33557509U;
    static constexpr uint32_t header_for_f7 = 3595U;
    static constexpr uint32_t header_for_f8 = 3845U;
    static constexpr uint32_t header_start_f8 = 16781061U;
    static constexpr uint32_t header_end_f8   = 33558277U;
    static constexpr uint32_t header_for_f9 = 4193U;
    static constexpr uint32_t header_for_f10 = 4619U;
    static constexpr uint32_t header_for_f11 = 4875U;
    static constexpr uint32_t header_for_f12 = 5153U;
    static constexpr uint32_t header_for_f13 = 5377U;
    static constexpr uint32_t header_for_f14 = 5665U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M2 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M3 shadow_f5;
    FPGA_Friendly_M10 shadow_f6;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M15 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    uint64_t header_f13 = 0;
    uint64_t header_f14 = 0;

    FPGA_Friendly_M1() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
        reserve_f14();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, bool v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, float v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, float v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, int32_t v) {
        uint64_t h = header_f12;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, int32_t v) {
        uint64_t h = header_f13;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f14() {
        uint64_t h = 0; uint32_t id = header_for_f14; std::memcpy(&h, &id, 4);
        header_f14 = h;
    }
    inline void fill_f14(Cursor& c, int32_t v) {
        uint64_t h = header_f14;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M156 {
public:
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1537U;
    static constexpr uint32_t header_for_f3 = 1841U;
    static constexpr uint32_t header_for_f4 = 2561U;
    static constexpr uint32_t header_for_f5 = 2827U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M156() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M155 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M155() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M136 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_for_f6 = 1797U;
    static constexpr uint32_t header_start_f6 = 16779013U;
    static constexpr uint32_t header_end_f6   = 33556229U;
    static constexpr uint32_t header_for_f7 = 2821U;
    static constexpr uint32_t header_start_f7 = 16780037U;
    static constexpr uint32_t header_end_f7   = 33557253U;
    static constexpr uint32_t header_for_f8 = 3083U;
    static constexpr uint32_t header_for_f9 = 3339U;
    static constexpr uint32_t header_for_f10 = 7429U;
    static constexpr uint32_t header_start_f10 = 16784645U;
    static constexpr uint32_t header_end_f10   = 33561861U;
    static constexpr uint32_t header_for_f11 = 7681U;

    FPGA_Friendly_M137 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M154 shadow_f6;
    FPGA_Friendly_M155 shadow_f7;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M156 shadow_f10;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M136() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, float v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() { /* Handled automatically */ }
    inline void fill_start_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f10, 4);
        c.ptr += 16;
    }
    inline void fill_end_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f10, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M132 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1281U;

    FPGA_Friendly_M133 shadow_f1;
    FPGA_Friendly_M136 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M132() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M217 {
public:
    static constexpr uint32_t header_for_f1 = 513U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M217() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M221 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1537U;
    static constexpr uint32_t header_for_f5 = 1825U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M221() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M220 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1025U;

    FPGA_Friendly_M221 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M220() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M219 {
public:
    static constexpr uint32_t header_for_f1 = 267U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M219() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M216 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;
    static constexpr uint32_t header_for_f4 = 1803U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;

    FPGA_Friendly_M217 shadow_f1;
    FPGA_Friendly_M218 shadow_f2;
    FPGA_Friendly_M219 shadow_f3;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M220 shadow_f5;

    FPGA_Friendly_M216() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M107 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1825U;
    static constexpr uint32_t header_for_f6 = 2059U;

    FPGA_Friendly_M108 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M111 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M107() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M291 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 785U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 1291U;
    static constexpr uint32_t header_for_f6 = 1541U;
    static constexpr uint32_t header_for_f7 = 1793U;
    static constexpr uint32_t header_for_f8 = 2049U;
    static constexpr uint32_t header_for_f9 = 2827U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    std::vector<uint64_t> header_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M291() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6.assign(count, h);
    }
    inline void fill_f6(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f6[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M122 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1541U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M122() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M106 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1035U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M107 shadow_f2;
    FPGA_Friendly_M122 shadow_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M106() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M158 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 779U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M158() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M162 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M162() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M226 {
public:
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1291U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2065U;

    std::vector<uint64_t> header_f1;
    FPGA_Friendly_M227 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M226() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1.assign(count, h);
    }
    inline void fill_f1(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f1[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M225 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 523U;

    FPGA_Friendly_M226 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M225() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M224 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1025U;

    FPGA_Friendly_M225 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M224() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M130 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1377U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M130() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M161 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2081U;
    static constexpr uint32_t header_for_f6 = 2657U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M161() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, bool v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M160 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;
    static constexpr uint32_t header_for_f4 = 1547U;

    FPGA_Friendly_M161 shadow_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M162 shadow_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M160() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M159 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M159() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M157 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1797U;
    static constexpr uint32_t header_start_f2 = 16779013U;
    static constexpr uint32_t header_end_f2   = 33556229U;
    static constexpr uint32_t header_for_f3 = 2049U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M158 shadow_f2;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M159 shadow_f4;

    FPGA_Friendly_M157() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M248 {
public:
    static constexpr uint32_t header_for_f1 = 1057U;
    static constexpr uint32_t header_for_f2 = 1291U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M248() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M231 {
public:
    static constexpr uint32_t header_for_f1 = 259U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M231() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, double v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M233 {
public:
    static constexpr uint32_t header_for_f1 = 779U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M233() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M234 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 2821U;
    static constexpr uint32_t header_for_f4 = 3077U;
    static constexpr uint32_t header_start_f4 = 16780293U;
    static constexpr uint32_t header_end_f4   = 33557509U;
    static constexpr uint32_t header_for_f5 = 3425U;
    static constexpr uint32_t header_for_f6 = 3589U;
    static constexpr uint32_t header_start_f6 = 16780805U;
    static constexpr uint32_t header_end_f6   = 33558021U;
    static constexpr uint32_t header_for_f7 = 3841U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    FPGA_Friendly_M235 shadow_f4;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M248 shadow_f6;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M234() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3.assign(count, h);
    }
    inline void fill_f3(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f3[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M232 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1377U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 2353U;

    FPGA_Friendly_M233 shadow_f1;
    FPGA_Friendly_M234 shadow_f2;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M249 shadow_f4;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M232() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M223 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1797U;
    static constexpr uint32_t header_start_f3 = 16779013U;
    static constexpr uint32_t header_end_f3   = 33556229U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_for_f5 = 2821U;
    static constexpr uint32_t header_for_f6 = 3073U;
    static constexpr uint32_t header_for_f7 = 4097U;
    static constexpr uint32_t header_for_f8 = 4609U;
    static constexpr uint32_t header_for_f9 = 5633U;
    static constexpr uint32_t header_for_f10 = 6149U;
    static constexpr uint32_t header_start_f10 = 16783365U;
    static constexpr uint32_t header_end_f10   = 33560581U;
    static constexpr uint32_t header_for_f11 = 6405U;
    static constexpr uint32_t header_start_f11 = 16783621U;
    static constexpr uint32_t header_end_f11   = 33560837U;
    static constexpr uint32_t header_for_f12 = 6661U;
    static constexpr uint32_t header_start_f12 = 16783877U;
    static constexpr uint32_t header_end_f12   = 33561093U;
    static constexpr uint32_t header_for_f13 = 6917U;
    static constexpr uint32_t header_start_f13 = 16784133U;
    static constexpr uint32_t header_end_f13   = 33561349U;
    static constexpr uint32_t header_for_f14 = 7265U;
    static constexpr uint32_t header_for_f15 = 7429U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M224 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M230 shadow_f10;
    FPGA_Friendly_M231 shadow_f11;
    FPGA_Friendly_M232 shadow_f12;
    FPGA_Friendly_M251 shadow_f13;
    uint64_t header_f14 = 0;
    uint64_t header_f15 = 0;

    FPGA_Friendly_M223() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
        reserve_f14();
        reserve_f15();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);
        c.ptr += 16;
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, uint32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() { /* Handled automatically */ }
    inline void fill_start_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f10, 4);
        c.ptr += 16;
    }
    inline void fill_end_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f10, 4);
        c.ptr += 16;
    }
    void reserve_f11() { /* Handled automatically */ }
    inline void fill_start_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f11, 4);
        c.ptr += 16;
    }
    inline void fill_end_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f11, 4);
        c.ptr += 16;
    }
    void reserve_f12() { /* Handled automatically */ }
    inline void fill_start_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f12, 4);
        c.ptr += 16;
    }
    inline void fill_end_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f12, 4);
        c.ptr += 16;
    }
    void reserve_f13() { /* Handled automatically */ }
    inline void fill_start_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f13, 4);
        c.ptr += 16;
    }
    inline void fill_end_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f13, 4);
        c.ptr += 16;
    }
    void reserve_f14() {
        uint64_t h = 0; uint32_t id = header_for_f14; std::memcpy(&h, &id, 4);
        header_f14 = h;
    }
    inline void fill_f14(Cursor& c, bool v) {
        uint64_t h = header_f14;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f15() {
        uint64_t h = 0; uint32_t id = header_for_f15; std::memcpy(&h, &id, 4);
        header_f15 = h;
    }
    inline void fill_f15(Cursor& c, const std::string& s) {
        uint64_t h = header_f15;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
};
class FPGA_Friendly_M284 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1537U;
    static constexpr uint32_t header_for_f3 = 3361U;
    static constexpr uint32_t header_for_f4 = 3889U;
    static constexpr uint32_t header_for_f5 = 4097U;
    static constexpr uint32_t header_for_f6 = 5889U;
    static constexpr uint32_t header_for_f7 = 6145U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M284() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M283 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M284 shadow_f2;

    FPGA_Friendly_M283() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M282 {
public:
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 1025U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_for_f4 = 1793U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2309U;
    static constexpr uint32_t header_start_f6 = 16779525U;
    static constexpr uint32_t header_end_f6   = 33556741U;

    FPGA_Friendly_M283 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M285 shadow_f6;

    FPGA_Friendly_M282() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M196 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M197 shadow_f2;

    FPGA_Friendly_M196() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M193 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_for_f4 = 1793U;
    static constexpr uint32_t header_for_f5 = 2081U;
    static constexpr uint32_t header_for_f6 = 2593U;
    static constexpr uint32_t header_for_f7 = 3425U;
    static constexpr uint32_t header_for_f8 = 3589U;
    static constexpr uint32_t header_start_f8 = 16780805U;
    static constexpr uint32_t header_end_f8   = 33558021U;
    static constexpr uint32_t header_for_f9 = 3841U;
    static constexpr uint32_t header_for_f10 = 4107U;
    static constexpr uint32_t header_for_f11 = 4869U;
    static constexpr uint32_t header_start_f11 = 16782085U;
    static constexpr uint32_t header_end_f11   = 33559301U;
    static constexpr uint32_t header_for_f12 = 5125U;
    static constexpr uint32_t header_start_f12 = 16782341U;
    static constexpr uint32_t header_end_f12   = 33559557U;
    static constexpr uint32_t header_for_f13 = 5377U;
    static constexpr uint32_t header_for_f14 = 5637U;
    static constexpr uint32_t header_start_f14 = 16782853U;
    static constexpr uint32_t header_end_f14   = 33560069U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M194 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    FPGA_Friendly_M196 shadow_f11;
    FPGA_Friendly_M216 shadow_f12;
    uint64_t header_f13 = 0;
    FPGA_Friendly_M222 shadow_f14;

    FPGA_Friendly_M193() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
        reserve_f14();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, bool v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, uint32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, float v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() { /* Handled automatically */ }
    inline void fill_start_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f11, 4);
        c.ptr += 16;
    }
    inline void fill_end_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f11, 4);
        c.ptr += 16;
    }
    void reserve_f12() { /* Handled automatically */ }
    inline void fill_start_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f12, 4);
        c.ptr += 16;
    }
    inline void fill_end_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f12, 4);
        c.ptr += 16;
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, int32_t v) {
        uint64_t h = header_f13;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f14() { /* Handled automatically */ }
    inline void fill_start_f14(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f14, 4);
        c.ptr += 16;
    }
    inline void fill_end_f14(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f14, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M131 {
public:
    static constexpr uint32_t header_for_f1 = 273U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1291U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_start_f4 = 16779013U;
    static constexpr uint32_t header_end_f4   = 33556229U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M132 shadow_f4;

    FPGA_Friendly_M131() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M129 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1291U;
    static constexpr uint32_t header_for_f3 = 1803U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_for_f5 = 3105U;
    static constexpr uint32_t header_for_f6 = 3841U;
    static constexpr uint32_t header_for_f7 = 4357U;
    static constexpr uint32_t header_start_f7 = 16781573U;
    static constexpr uint32_t header_end_f7   = 33558789U;
    static constexpr uint32_t header_for_f8 = 5125U;
    static constexpr uint32_t header_start_f8 = 16782341U;
    static constexpr uint32_t header_end_f8   = 33559557U;
    static constexpr uint32_t header_for_f9 = 5377U;
    static constexpr uint32_t header_for_f10 = 5643U;
    static constexpr uint32_t header_for_f11 = 5899U;
    static constexpr uint32_t header_for_f12 = 6149U;
    static constexpr uint32_t header_start_f12 = 16783365U;
    static constexpr uint32_t header_end_f12   = 33560581U;
    static constexpr uint32_t header_for_f13 = 6401U;
    static constexpr uint32_t header_for_f14 = 6689U;

    FPGA_Friendly_M130 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M131 shadow_f7;
    FPGA_Friendly_M157 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    FPGA_Friendly_M160 shadow_f12;
    uint64_t header_f13 = 0;
    uint64_t header_f14 = 0;

    FPGA_Friendly_M129() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
        reserve_f14();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);
        c.ptr += 16;
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);
        c.ptr += 16;
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);
        c.ptr += 16;
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, uint32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, float v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, float v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() { /* Handled automatically */ }
    inline void fill_start_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f12, 4);
        c.ptr += 16;
    }
    inline void fill_end_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f12, 4);
        c.ptr += 16;
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, uint32_t v) {
        uint64_t h = header_f13;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f14() {
        uint64_t h = 0; uint32_t id = header_for_f14; std::memcpy(&h, &id, 4);
        header_f14 = h;
    }
    inline void fill_f14(Cursor& c, int32_t v) {
        uint64_t h = header_f14;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M166 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 779U;
    static constexpr uint32_t header_packed_start_f3 = 83886859U;
    static constexpr uint32_t header_end_f3   = 100664075U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M167 shadow_f2;
    std::vector<uint64_t> header_f3;

    FPGA_Friendly_M166() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f3(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f3; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            float tmp_a = static_cast<float>(arr[i]);
            float tmp_b = static_cast<float>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(&val_b, &tmp_b, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            float tmp_a = static_cast<float>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(float));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f3; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M165 {
public:
    static constexpr uint32_t header_for_f1 = 2565U;
    static constexpr uint32_t header_start_f1 = 16779781U;
    static constexpr uint32_t header_end_f1   = 33556997U;
    static constexpr uint32_t header_for_f2 = 3329U;

    FPGA_Friendly_M166 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M165() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M164 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 1793U;
    static constexpr uint32_t header_for_f5 = 2593U;
    static constexpr uint32_t header_for_f6 = 2821U;
    static constexpr uint32_t header_start_f6 = 16780037U;
    static constexpr uint32_t header_end_f6   = 33557253U;

    FPGA_Friendly_M165 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M183 shadow_f6;

    FPGA_Friendly_M164() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M163 {
public:
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1585U;
    static constexpr uint32_t header_for_f3 = 2571U;
    static constexpr uint32_t header_for_f4 = 2821U;
    static constexpr uint32_t header_start_f4 = 16780037U;
    static constexpr uint32_t header_end_f4   = 33557253U;
    static constexpr uint32_t header_for_f5 = 3077U;
    static constexpr uint32_t header_start_f5 = 16780293U;
    static constexpr uint32_t header_end_f5   = 33557509U;
    static constexpr uint32_t header_for_f6 = 3339U;
    static constexpr uint32_t header_for_f7 = 3937U;
    static constexpr uint32_t header_for_f8 = 4129U;
    static constexpr uint32_t header_packed_start_f8 = 83890209U;
    static constexpr uint32_t header_end_f8   = 100667425U;
    static constexpr uint32_t header_for_f9 = 4353U;
    static constexpr uint32_t header_for_f10 = 4609U;
    static constexpr uint32_t header_for_f11 = 4897U;
    static constexpr uint32_t header_for_f12 = 5387U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M164 shadow_f4;
    FPGA_Friendly_M187 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    std::vector<uint64_t> header_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

    FPGA_Friendly_M163() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, bool v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f8(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f8(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f8; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f8; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, uint32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, float v) {
        uint64_t h = header_f12;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M292 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1035U;

    FPGA_Friendly_M293 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M292() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M105 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 3589U;
    static constexpr uint32_t header_for_f4 = 3841U;
    static constexpr uint32_t header_for_f5 = 4357U;
    static constexpr uint32_t header_start_f5 = 16781573U;
    static constexpr uint32_t header_end_f5   = 33558789U;
    static constexpr uint32_t header_for_f6 = 4913U;
    static constexpr uint32_t header_for_f7 = 5121U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M106 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M105() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3.assign(count, h);
    }
    inline void fill_f3(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f3[idx];
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);
        c.ptr += 16;
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int64_t v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M104 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 2097U;
    static constexpr uint32_t header_for_f6 = 3873U;
    static constexpr uint32_t header_packed_start_f6 = 83889953U;
    static constexpr uint32_t header_end_f6   = 100667169U;
    static constexpr uint32_t header_for_f7 = 4613U;
    static constexpr uint32_t header_for_f8 = 4865U;
    static constexpr uint32_t header_for_f9 = 5121U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M105 shadow_f2;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M123 shadow_f4;
    uint64_t header_f5 = 0;
    std::vector<uint64_t> header_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M104() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);
        c.ptr += 16;
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);
        c.ptr += 16;
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6(size_t count) { /* Packed */ }
    template <typename T>
    inline void fill_packed_f6(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // 1. Packed Header (16B)
        uint64_t h = 0; uint32_t id = header_packed_start_f6; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        c.ptr += 16;
        // 2. Data Chunks [8B + 8B]
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);
            c.ptr += 16;
        }
        if (i < arr.size()) { 
            //std::memset(c.ptr, 0, 16);
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            c.ptr += 16;
        }
        // 3. End Marker (16B)
        uint64_t end_h = 0; uint32_t end_id = header_end_f6; std::memcpy(&end_h, &end_id, 4);
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &end_h, 8);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, const std::string& s) {
        uint64_t h = header_f7;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M290 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1121U;
    static constexpr uint32_t header_for_f5 = 1329U;
    static constexpr uint32_t header_for_f6 = 1633U;
    static constexpr uint32_t header_for_f7 = 1803U;
    static constexpr uint32_t header_for_f8 = 2049U;
    static constexpr uint32_t header_for_f9 = 2565U;
    static constexpr uint32_t header_start_f9 = 16779781U;
    static constexpr uint32_t header_end_f9   = 33556997U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M291 shadow_f9;

    FPGA_Friendly_M290() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, bool v) {
        uint64_t h = header_f1;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);
        c.ptr += 16;
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, bool v) {
        uint64_t h = header_f6;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() { /* Handled automatically */ }
    inline void fill_start_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f9, 4);
        c.ptr += 16;
    }
    inline void fill_end_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f9, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M281 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 1569U;
    static constexpr uint32_t header_for_f6 = 1797U;
    static constexpr uint32_t header_start_f6 = 16779013U;
    static constexpr uint32_t header_end_f6   = 33556229U;
    static constexpr uint32_t header_for_f7 = 2309U;
    static constexpr uint32_t header_for_f8 = 2593U;
    static constexpr uint32_t header_for_f9 = 2913U;
    static constexpr uint32_t header_for_f10 = 3077U;
    static constexpr uint32_t header_start_f10 = 16780293U;
    static constexpr uint32_t header_end_f10   = 33557509U;
    static constexpr uint32_t header_for_f11 = 3595U;
    static constexpr uint32_t header_for_f12 = 3851U;
    static constexpr uint32_t header_for_f13 = 4363U;

    FPGA_Friendly_M282 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M290 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M292 shadow_f10;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    uint64_t header_f13 = 0;

    FPGA_Friendly_M281() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f6();
        reserve_f7();
        reserve_f8();
        reserve_f9();
        reserve_f10();
        reserve_f11();
        reserve_f12();
        reserve_f13();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);
        c.ptr += 16;
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);
        c.ptr += 16;
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);
        c.ptr += 16;
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);
        c.ptr += 16;
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, const std::string& s) {
        uint64_t h = header_f7;
        size_t len = s.size(); size_t align = (len==0)?0:((len+15)/16)*16;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);
        c.ptr += 16;
        if (len > 0) { std::memcpy(c.ptr, s.data(), len); c.ptr += align; }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, bool v) {
        uint64_t h = header_f9;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);
        c.ptr += 16;
    }
    void reserve_f10() { /* Handled automatically */ }
    inline void fill_start_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f10, 4);
        c.ptr += 16;
    }
    inline void fill_end_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f10, 4);
        c.ptr += 16;
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, float v) {
        uint64_t h = header_f11;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, float v) {
        uint64_t h = header_f12;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, float v) {
        uint64_t h = header_f13;
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};

// --------------------------------------------------------
// Auto-generated Setters (Appended)
// --------------------------------------------------------
#include "benchmark_data.h"

void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw);
void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw);
void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw);
void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw);
void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw);
void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw);
void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw);
void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw);
void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw);
void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw);
void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw);
void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw);
void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw);
void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw);
void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw);
void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw);
void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw);
void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw);
void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw);
void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw);
void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw);
void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw);
void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw);
void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw);
void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw);
void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw);
void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw);
void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw);
void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw);
void run_fill_M33(Cursor& c, FPGA_Friendly_M33& wrapper, const RawData_M33& raw);
void run_fill_M34(Cursor& c, FPGA_Friendly_M34& wrapper, const RawData_M34& raw);
void run_fill_M35(Cursor& c, FPGA_Friendly_M35& wrapper, const RawData_M35& raw);
void run_fill_M36(Cursor& c, FPGA_Friendly_M36& wrapper, const RawData_M36& raw);
void run_fill_M37(Cursor& c, FPGA_Friendly_M37& wrapper, const RawData_M37& raw);
void run_fill_M38(Cursor& c, FPGA_Friendly_M38& wrapper, const RawData_M38& raw);
void run_fill_M39(Cursor& c, FPGA_Friendly_M39& wrapper, const RawData_M39& raw);
void run_fill_M40(Cursor& c, FPGA_Friendly_M40& wrapper, const RawData_M40& raw);
void run_fill_M41(Cursor& c, FPGA_Friendly_M41& wrapper, const RawData_M41& raw);
void run_fill_M42(Cursor& c, FPGA_Friendly_M42& wrapper, const RawData_M42& raw);
void run_fill_M43(Cursor& c, FPGA_Friendly_M43& wrapper, const RawData_M43& raw);
void run_fill_M44(Cursor& c, FPGA_Friendly_M44& wrapper, const RawData_M44& raw);
void run_fill_M45(Cursor& c, FPGA_Friendly_M45& wrapper, const RawData_M45& raw);
void run_fill_M46(Cursor& c, FPGA_Friendly_M46& wrapper, const RawData_M46& raw);
void run_fill_M47(Cursor& c, FPGA_Friendly_M47& wrapper, const RawData_M47& raw);
void run_fill_M48(Cursor& c, FPGA_Friendly_M48& wrapper, const RawData_M48& raw);
void run_fill_M49(Cursor& c, FPGA_Friendly_M49& wrapper, const RawData_M49& raw);
void run_fill_M50(Cursor& c, FPGA_Friendly_M50& wrapper, const RawData_M50& raw);
void run_fill_M51(Cursor& c, FPGA_Friendly_M51& wrapper, const RawData_M51& raw);
void run_fill_M52(Cursor& c, FPGA_Friendly_M52& wrapper, const RawData_M52& raw);
void run_fill_M53(Cursor& c, FPGA_Friendly_M53& wrapper, const RawData_M53& raw);
void run_fill_M54(Cursor& c, FPGA_Friendly_M54& wrapper, const RawData_M54& raw);
void run_fill_M55(Cursor& c, FPGA_Friendly_M55& wrapper, const RawData_M55& raw);
void run_fill_M56(Cursor& c, FPGA_Friendly_M56& wrapper, const RawData_M56& raw);
void run_fill_M57(Cursor& c, FPGA_Friendly_M57& wrapper, const RawData_M57& raw);
void run_fill_M58(Cursor& c, FPGA_Friendly_M58& wrapper, const RawData_M58& raw);
void run_fill_M59(Cursor& c, FPGA_Friendly_M59& wrapper, const RawData_M59& raw);
void run_fill_M60(Cursor& c, FPGA_Friendly_M60& wrapper, const RawData_M60& raw);
void run_fill_M61(Cursor& c, FPGA_Friendly_M61& wrapper, const RawData_M61& raw);
void run_fill_M62(Cursor& c, FPGA_Friendly_M62& wrapper, const RawData_M62& raw);
void run_fill_M63(Cursor& c, FPGA_Friendly_M63& wrapper, const RawData_M63& raw);
void run_fill_M64(Cursor& c, FPGA_Friendly_M64& wrapper, const RawData_M64& raw);
void run_fill_M65(Cursor& c, FPGA_Friendly_M65& wrapper, const RawData_M65& raw);
void run_fill_M66(Cursor& c, FPGA_Friendly_M66& wrapper, const RawData_M66& raw);
void run_fill_M67(Cursor& c, FPGA_Friendly_M67& wrapper, const RawData_M67& raw);
void run_fill_M68(Cursor& c, FPGA_Friendly_M68& wrapper, const RawData_M68& raw);
void run_fill_M69(Cursor& c, FPGA_Friendly_M69& wrapper, const RawData_M69& raw);
void run_fill_M70(Cursor& c, FPGA_Friendly_M70& wrapper, const RawData_M70& raw);
void run_fill_M71(Cursor& c, FPGA_Friendly_M71& wrapper, const RawData_M71& raw);
void run_fill_M72(Cursor& c, FPGA_Friendly_M72& wrapper, const RawData_M72& raw);
void run_fill_M73(Cursor& c, FPGA_Friendly_M73& wrapper, const RawData_M73& raw);
void run_fill_M74(Cursor& c, FPGA_Friendly_M74& wrapper, const RawData_M74& raw);
void run_fill_M75(Cursor& c, FPGA_Friendly_M75& wrapper, const RawData_M75& raw);
void run_fill_M76(Cursor& c, FPGA_Friendly_M76& wrapper, const RawData_M76& raw);
void run_fill_M77(Cursor& c, FPGA_Friendly_M77& wrapper, const RawData_M77& raw);
void run_fill_M78(Cursor& c, FPGA_Friendly_M78& wrapper, const RawData_M78& raw);
void run_fill_M79(Cursor& c, FPGA_Friendly_M79& wrapper, const RawData_M79& raw);
void run_fill_M80(Cursor& c, FPGA_Friendly_M80& wrapper, const RawData_M80& raw);
void run_fill_M81(Cursor& c, FPGA_Friendly_M81& wrapper, const RawData_M81& raw);
void run_fill_M82(Cursor& c, FPGA_Friendly_M82& wrapper, const RawData_M82& raw);
void run_fill_M83(Cursor& c, FPGA_Friendly_M83& wrapper, const RawData_M83& raw);
void run_fill_M84(Cursor& c, FPGA_Friendly_M84& wrapper, const RawData_M84& raw);
void run_fill_M85(Cursor& c, FPGA_Friendly_M85& wrapper, const RawData_M85& raw);
void run_fill_M86(Cursor& c, FPGA_Friendly_M86& wrapper, const RawData_M86& raw);
void run_fill_M87(Cursor& c, FPGA_Friendly_M87& wrapper, const RawData_M87& raw);
void run_fill_M88(Cursor& c, FPGA_Friendly_M88& wrapper, const RawData_M88& raw);
void run_fill_M89(Cursor& c, FPGA_Friendly_M89& wrapper, const RawData_M89& raw);
void run_fill_M90(Cursor& c, FPGA_Friendly_M90& wrapper, const RawData_M90& raw);
void run_fill_M91(Cursor& c, FPGA_Friendly_M91& wrapper, const RawData_M91& raw);
void run_fill_M92(Cursor& c, FPGA_Friendly_M92& wrapper, const RawData_M92& raw);
void run_fill_M93(Cursor& c, FPGA_Friendly_M93& wrapper, const RawData_M93& raw);
void run_fill_M94(Cursor& c, FPGA_Friendly_M94& wrapper, const RawData_M94& raw);
void run_fill_M95(Cursor& c, FPGA_Friendly_M95& wrapper, const RawData_M95& raw);
void run_fill_M96(Cursor& c, FPGA_Friendly_M96& wrapper, const RawData_M96& raw);
void run_fill_M97(Cursor& c, FPGA_Friendly_M97& wrapper, const RawData_M97& raw);
void run_fill_M98(Cursor& c, FPGA_Friendly_M98& wrapper, const RawData_M98& raw);
void run_fill_M99(Cursor& c, FPGA_Friendly_M99& wrapper, const RawData_M99& raw);
void run_fill_M100(Cursor& c, FPGA_Friendly_M100& wrapper, const RawData_M100& raw);
void run_fill_M101(Cursor& c, FPGA_Friendly_M101& wrapper, const RawData_M101& raw);
void run_fill_M102(Cursor& c, FPGA_Friendly_M102& wrapper, const RawData_M102& raw);
void run_fill_M103(Cursor& c, FPGA_Friendly_M103& wrapper, const RawData_M103& raw);
void run_fill_M104(Cursor& c, FPGA_Friendly_M104& wrapper, const RawData_M104& raw);
void run_fill_M105(Cursor& c, FPGA_Friendly_M105& wrapper, const RawData_M105& raw);
void run_fill_M106(Cursor& c, FPGA_Friendly_M106& wrapper, const RawData_M106& raw);
void run_fill_M107(Cursor& c, FPGA_Friendly_M107& wrapper, const RawData_M107& raw);
void run_fill_M108(Cursor& c, FPGA_Friendly_M108& wrapper, const RawData_M108& raw);
void run_fill_M109(Cursor& c, FPGA_Friendly_M109& wrapper, const RawData_M109& raw);
void run_fill_M110(Cursor& c, FPGA_Friendly_M110& wrapper, const RawData_M110& raw);
void run_fill_M111(Cursor& c, FPGA_Friendly_M111& wrapper, const RawData_M111& raw);
void run_fill_M112(Cursor& c, FPGA_Friendly_M112& wrapper, const RawData_M112& raw);
void run_fill_M113(Cursor& c, FPGA_Friendly_M113& wrapper, const RawData_M113& raw);
void run_fill_M114(Cursor& c, FPGA_Friendly_M114& wrapper, const RawData_M114& raw);
void run_fill_M115(Cursor& c, FPGA_Friendly_M115& wrapper, const RawData_M115& raw);
void run_fill_M116(Cursor& c, FPGA_Friendly_M116& wrapper, const RawData_M116& raw);
void run_fill_M117(Cursor& c, FPGA_Friendly_M117& wrapper, const RawData_M117& raw);
void run_fill_M118(Cursor& c, FPGA_Friendly_M118& wrapper, const RawData_M118& raw);
void run_fill_M119(Cursor& c, FPGA_Friendly_M119& wrapper, const RawData_M119& raw);
void run_fill_M120(Cursor& c, FPGA_Friendly_M120& wrapper, const RawData_M120& raw);
void run_fill_M121(Cursor& c, FPGA_Friendly_M121& wrapper, const RawData_M121& raw);
void run_fill_M122(Cursor& c, FPGA_Friendly_M122& wrapper, const RawData_M122& raw);
void run_fill_M123(Cursor& c, FPGA_Friendly_M123& wrapper, const RawData_M123& raw);
void run_fill_M124(Cursor& c, FPGA_Friendly_M124& wrapper, const RawData_M124& raw);
void run_fill_M125(Cursor& c, FPGA_Friendly_M125& wrapper, const RawData_M125& raw);
void run_fill_M126(Cursor& c, FPGA_Friendly_M126& wrapper, const RawData_M126& raw);
void run_fill_M127(Cursor& c, FPGA_Friendly_M127& wrapper, const RawData_M127& raw);
void run_fill_M128(Cursor& c, FPGA_Friendly_M128& wrapper, const RawData_M128& raw);
void run_fill_M129(Cursor& c, FPGA_Friendly_M129& wrapper, const RawData_M129& raw);
void run_fill_M130(Cursor& c, FPGA_Friendly_M130& wrapper, const RawData_M130& raw);
void run_fill_M131(Cursor& c, FPGA_Friendly_M131& wrapper, const RawData_M131& raw);
void run_fill_M132(Cursor& c, FPGA_Friendly_M132& wrapper, const RawData_M132& raw);
void run_fill_M133(Cursor& c, FPGA_Friendly_M133& wrapper, const RawData_M133& raw);
void run_fill_M134(Cursor& c, FPGA_Friendly_M134& wrapper, const RawData_M134& raw);
void run_fill_M135(Cursor& c, FPGA_Friendly_M135& wrapper, const RawData_M135& raw);
void run_fill_M136(Cursor& c, FPGA_Friendly_M136& wrapper, const RawData_M136& raw);
void run_fill_M137(Cursor& c, FPGA_Friendly_M137& wrapper, const RawData_M137& raw);
void run_fill_M138(Cursor& c, FPGA_Friendly_M138& wrapper, const RawData_M138& raw);
void run_fill_M139(Cursor& c, FPGA_Friendly_M139& wrapper, const RawData_M139& raw);
void run_fill_M140(Cursor& c, FPGA_Friendly_M140& wrapper, const RawData_M140& raw);
void run_fill_M141(Cursor& c, FPGA_Friendly_M141& wrapper, const RawData_M141& raw);
void run_fill_M142(Cursor& c, FPGA_Friendly_M142& wrapper, const RawData_M142& raw);
void run_fill_M143(Cursor& c, FPGA_Friendly_M143& wrapper, const RawData_M143& raw);
void run_fill_M144(Cursor& c, FPGA_Friendly_M144& wrapper, const RawData_M144& raw);
void run_fill_M145(Cursor& c, FPGA_Friendly_M145& wrapper, const RawData_M145& raw);
void run_fill_M146(Cursor& c, FPGA_Friendly_M146& wrapper, const RawData_M146& raw);
void run_fill_M147(Cursor& c, FPGA_Friendly_M147& wrapper, const RawData_M147& raw);
void run_fill_M148(Cursor& c, FPGA_Friendly_M148& wrapper, const RawData_M148& raw);
void run_fill_M149(Cursor& c, FPGA_Friendly_M149& wrapper, const RawData_M149& raw);
void run_fill_M150(Cursor& c, FPGA_Friendly_M150& wrapper, const RawData_M150& raw);
void run_fill_M151(Cursor& c, FPGA_Friendly_M151& wrapper, const RawData_M151& raw);
void run_fill_M152(Cursor& c, FPGA_Friendly_M152& wrapper, const RawData_M152& raw);
void run_fill_M153(Cursor& c, FPGA_Friendly_M153& wrapper, const RawData_M153& raw);
void run_fill_M154(Cursor& c, FPGA_Friendly_M154& wrapper, const RawData_M154& raw);
void run_fill_M155(Cursor& c, FPGA_Friendly_M155& wrapper, const RawData_M155& raw);
void run_fill_M156(Cursor& c, FPGA_Friendly_M156& wrapper, const RawData_M156& raw);
void run_fill_M157(Cursor& c, FPGA_Friendly_M157& wrapper, const RawData_M157& raw);
void run_fill_M158(Cursor& c, FPGA_Friendly_M158& wrapper, const RawData_M158& raw);
void run_fill_M159(Cursor& c, FPGA_Friendly_M159& wrapper, const RawData_M159& raw);
void run_fill_M160(Cursor& c, FPGA_Friendly_M160& wrapper, const RawData_M160& raw);
void run_fill_M161(Cursor& c, FPGA_Friendly_M161& wrapper, const RawData_M161& raw);
void run_fill_M162(Cursor& c, FPGA_Friendly_M162& wrapper, const RawData_M162& raw);
void run_fill_M163(Cursor& c, FPGA_Friendly_M163& wrapper, const RawData_M163& raw);
void run_fill_M164(Cursor& c, FPGA_Friendly_M164& wrapper, const RawData_M164& raw);
void run_fill_M165(Cursor& c, FPGA_Friendly_M165& wrapper, const RawData_M165& raw);
void run_fill_M166(Cursor& c, FPGA_Friendly_M166& wrapper, const RawData_M166& raw);
void run_fill_M167(Cursor& c, FPGA_Friendly_M167& wrapper, const RawData_M167& raw);
void run_fill_M168(Cursor& c, FPGA_Friendly_M168& wrapper, const RawData_M168& raw);
void run_fill_M169(Cursor& c, FPGA_Friendly_M169& wrapper, const RawData_M169& raw);
void run_fill_M170(Cursor& c, FPGA_Friendly_M170& wrapper, const RawData_M170& raw);
void run_fill_M171(Cursor& c, FPGA_Friendly_M171& wrapper, const RawData_M171& raw);
void run_fill_M172(Cursor& c, FPGA_Friendly_M172& wrapper, const RawData_M172& raw);
void run_fill_M173(Cursor& c, FPGA_Friendly_M173& wrapper, const RawData_M173& raw);
void run_fill_M174(Cursor& c, FPGA_Friendly_M174& wrapper, const RawData_M174& raw);
void run_fill_M175(Cursor& c, FPGA_Friendly_M175& wrapper, const RawData_M175& raw);
void run_fill_M176(Cursor& c, FPGA_Friendly_M176& wrapper, const RawData_M176& raw);
void run_fill_M177(Cursor& c, FPGA_Friendly_M177& wrapper, const RawData_M177& raw);
void run_fill_M178(Cursor& c, FPGA_Friendly_M178& wrapper, const RawData_M178& raw);
void run_fill_M179(Cursor& c, FPGA_Friendly_M179& wrapper, const RawData_M179& raw);
void run_fill_M180(Cursor& c, FPGA_Friendly_M180& wrapper, const RawData_M180& raw);
void run_fill_M181(Cursor& c, FPGA_Friendly_M181& wrapper, const RawData_M181& raw);
void run_fill_M182(Cursor& c, FPGA_Friendly_M182& wrapper, const RawData_M182& raw);
void run_fill_M183(Cursor& c, FPGA_Friendly_M183& wrapper, const RawData_M183& raw);
void run_fill_M184(Cursor& c, FPGA_Friendly_M184& wrapper, const RawData_M184& raw);
void run_fill_M185(Cursor& c, FPGA_Friendly_M185& wrapper, const RawData_M185& raw);
void run_fill_M186(Cursor& c, FPGA_Friendly_M186& wrapper, const RawData_M186& raw);
void run_fill_M187(Cursor& c, FPGA_Friendly_M187& wrapper, const RawData_M187& raw);
void run_fill_M188(Cursor& c, FPGA_Friendly_M188& wrapper, const RawData_M188& raw);
void run_fill_M189(Cursor& c, FPGA_Friendly_M189& wrapper, const RawData_M189& raw);
void run_fill_M190(Cursor& c, FPGA_Friendly_M190& wrapper, const RawData_M190& raw);
void run_fill_M191(Cursor& c, FPGA_Friendly_M191& wrapper, const RawData_M191& raw);
void run_fill_M192(Cursor& c, FPGA_Friendly_M192& wrapper, const RawData_M192& raw);
void run_fill_M193(Cursor& c, FPGA_Friendly_M193& wrapper, const RawData_M193& raw);
void run_fill_M194(Cursor& c, FPGA_Friendly_M194& wrapper, const RawData_M194& raw);
void run_fill_M195(Cursor& c, FPGA_Friendly_M195& wrapper, const RawData_M195& raw);
void run_fill_M196(Cursor& c, FPGA_Friendly_M196& wrapper, const RawData_M196& raw);
void run_fill_M197(Cursor& c, FPGA_Friendly_M197& wrapper, const RawData_M197& raw);
void run_fill_M198(Cursor& c, FPGA_Friendly_M198& wrapper, const RawData_M198& raw);
void run_fill_M199(Cursor& c, FPGA_Friendly_M199& wrapper, const RawData_M199& raw);
void run_fill_M200(Cursor& c, FPGA_Friendly_M200& wrapper, const RawData_M200& raw);
void run_fill_M201(Cursor& c, FPGA_Friendly_M201& wrapper, const RawData_M201& raw);
void run_fill_M202(Cursor& c, FPGA_Friendly_M202& wrapper, const RawData_M202& raw);
void run_fill_M203(Cursor& c, FPGA_Friendly_M203& wrapper, const RawData_M203& raw);
void run_fill_M204(Cursor& c, FPGA_Friendly_M204& wrapper, const RawData_M204& raw);
void run_fill_M205(Cursor& c, FPGA_Friendly_M205& wrapper, const RawData_M205& raw);
void run_fill_M206(Cursor& c, FPGA_Friendly_M206& wrapper, const RawData_M206& raw);
void run_fill_M207(Cursor& c, FPGA_Friendly_M207& wrapper, const RawData_M207& raw);
void run_fill_M208(Cursor& c, FPGA_Friendly_M208& wrapper, const RawData_M208& raw);
void run_fill_M209(Cursor& c, FPGA_Friendly_M209& wrapper, const RawData_M209& raw);
void run_fill_M210(Cursor& c, FPGA_Friendly_M210& wrapper, const RawData_M210& raw);
void run_fill_M211(Cursor& c, FPGA_Friendly_M211& wrapper, const RawData_M211& raw);
void run_fill_M212(Cursor& c, FPGA_Friendly_M212& wrapper, const RawData_M212& raw);
void run_fill_M213(Cursor& c, FPGA_Friendly_M213& wrapper, const RawData_M213& raw);
void run_fill_M214(Cursor& c, FPGA_Friendly_M214& wrapper, const RawData_M214& raw);
void run_fill_M215(Cursor& c, FPGA_Friendly_M215& wrapper, const RawData_M215& raw);
void run_fill_M216(Cursor& c, FPGA_Friendly_M216& wrapper, const RawData_M216& raw);
void run_fill_M217(Cursor& c, FPGA_Friendly_M217& wrapper, const RawData_M217& raw);
void run_fill_M218(Cursor& c, FPGA_Friendly_M218& wrapper, const RawData_M218& raw);
void run_fill_M219(Cursor& c, FPGA_Friendly_M219& wrapper, const RawData_M219& raw);
void run_fill_M220(Cursor& c, FPGA_Friendly_M220& wrapper, const RawData_M220& raw);
void run_fill_M221(Cursor& c, FPGA_Friendly_M221& wrapper, const RawData_M221& raw);
void run_fill_M222(Cursor& c, FPGA_Friendly_M222& wrapper, const RawData_M222& raw);
void run_fill_M223(Cursor& c, FPGA_Friendly_M223& wrapper, const RawData_M223& raw);
void run_fill_M224(Cursor& c, FPGA_Friendly_M224& wrapper, const RawData_M224& raw);
void run_fill_M225(Cursor& c, FPGA_Friendly_M225& wrapper, const RawData_M225& raw);
void run_fill_M226(Cursor& c, FPGA_Friendly_M226& wrapper, const RawData_M226& raw);
void run_fill_M227(Cursor& c, FPGA_Friendly_M227& wrapper, const RawData_M227& raw);
void run_fill_M228(Cursor& c, FPGA_Friendly_M228& wrapper, const RawData_M228& raw);
void run_fill_M229(Cursor& c, FPGA_Friendly_M229& wrapper, const RawData_M229& raw);
void run_fill_M230(Cursor& c, FPGA_Friendly_M230& wrapper, const RawData_M230& raw);
void run_fill_M231(Cursor& c, FPGA_Friendly_M231& wrapper, const RawData_M231& raw);
void run_fill_M232(Cursor& c, FPGA_Friendly_M232& wrapper, const RawData_M232& raw);
void run_fill_M233(Cursor& c, FPGA_Friendly_M233& wrapper, const RawData_M233& raw);
void run_fill_M234(Cursor& c, FPGA_Friendly_M234& wrapper, const RawData_M234& raw);
void run_fill_M235(Cursor& c, FPGA_Friendly_M235& wrapper, const RawData_M235& raw);
void run_fill_M236(Cursor& c, FPGA_Friendly_M236& wrapper, const RawData_M236& raw);
void run_fill_M237(Cursor& c, FPGA_Friendly_M237& wrapper, const RawData_M237& raw);
void run_fill_M238(Cursor& c, FPGA_Friendly_M238& wrapper, const RawData_M238& raw);
void run_fill_M239(Cursor& c, FPGA_Friendly_M239& wrapper, const RawData_M239& raw);
void run_fill_M240(Cursor& c, FPGA_Friendly_M240& wrapper, const RawData_M240& raw);
void run_fill_M241(Cursor& c, FPGA_Friendly_M241& wrapper, const RawData_M241& raw);
void run_fill_M242(Cursor& c, FPGA_Friendly_M242& wrapper, const RawData_M242& raw);
void run_fill_M243(Cursor& c, FPGA_Friendly_M243& wrapper, const RawData_M243& raw);
void run_fill_M244(Cursor& c, FPGA_Friendly_M244& wrapper, const RawData_M244& raw);
void run_fill_M245(Cursor& c, FPGA_Friendly_M245& wrapper, const RawData_M245& raw);
void run_fill_M246(Cursor& c, FPGA_Friendly_M246& wrapper, const RawData_M246& raw);
void run_fill_M247(Cursor& c, FPGA_Friendly_M247& wrapper, const RawData_M247& raw);
void run_fill_M248(Cursor& c, FPGA_Friendly_M248& wrapper, const RawData_M248& raw);
void run_fill_M249(Cursor& c, FPGA_Friendly_M249& wrapper, const RawData_M249& raw);
void run_fill_M250(Cursor& c, FPGA_Friendly_M250& wrapper, const RawData_M250& raw);
void run_fill_M251(Cursor& c, FPGA_Friendly_M251& wrapper, const RawData_M251& raw);
void run_fill_M252(Cursor& c, FPGA_Friendly_M252& wrapper, const RawData_M252& raw);
void run_fill_M253(Cursor& c, FPGA_Friendly_M253& wrapper, const RawData_M253& raw);
void run_fill_M254(Cursor& c, FPGA_Friendly_M254& wrapper, const RawData_M254& raw);
void run_fill_M255(Cursor& c, FPGA_Friendly_M255& wrapper, const RawData_M255& raw);
void run_fill_M256(Cursor& c, FPGA_Friendly_M256& wrapper, const RawData_M256& raw);
void run_fill_M257(Cursor& c, FPGA_Friendly_M257& wrapper, const RawData_M257& raw);
void run_fill_M258(Cursor& c, FPGA_Friendly_M258& wrapper, const RawData_M258& raw);
void run_fill_M259(Cursor& c, FPGA_Friendly_M259& wrapper, const RawData_M259& raw);
void run_fill_M260(Cursor& c, FPGA_Friendly_M260& wrapper, const RawData_M260& raw);
void run_fill_M261(Cursor& c, FPGA_Friendly_M261& wrapper, const RawData_M261& raw);
void run_fill_M262(Cursor& c, FPGA_Friendly_M262& wrapper, const RawData_M262& raw);
void run_fill_M263(Cursor& c, FPGA_Friendly_M263& wrapper, const RawData_M263& raw);
void run_fill_M264(Cursor& c, FPGA_Friendly_M264& wrapper, const RawData_M264& raw);
void run_fill_M265(Cursor& c, FPGA_Friendly_M265& wrapper, const RawData_M265& raw);
void run_fill_M266(Cursor& c, FPGA_Friendly_M266& wrapper, const RawData_M266& raw);
void run_fill_M267(Cursor& c, FPGA_Friendly_M267& wrapper, const RawData_M267& raw);
void run_fill_M268(Cursor& c, FPGA_Friendly_M268& wrapper, const RawData_M268& raw);
void run_fill_M269(Cursor& c, FPGA_Friendly_M269& wrapper, const RawData_M269& raw);
void run_fill_M270(Cursor& c, FPGA_Friendly_M270& wrapper, const RawData_M270& raw);
void run_fill_M271(Cursor& c, FPGA_Friendly_M271& wrapper, const RawData_M271& raw);
void run_fill_M272(Cursor& c, FPGA_Friendly_M272& wrapper, const RawData_M272& raw);
void run_fill_M273(Cursor& c, FPGA_Friendly_M273& wrapper, const RawData_M273& raw);
void run_fill_M274(Cursor& c, FPGA_Friendly_M274& wrapper, const RawData_M274& raw);
void run_fill_M275(Cursor& c, FPGA_Friendly_M275& wrapper, const RawData_M275& raw);
void run_fill_M276(Cursor& c, FPGA_Friendly_M276& wrapper, const RawData_M276& raw);
void run_fill_M277(Cursor& c, FPGA_Friendly_M277& wrapper, const RawData_M277& raw);
void run_fill_M278(Cursor& c, FPGA_Friendly_M278& wrapper, const RawData_M278& raw);
void run_fill_M279(Cursor& c, FPGA_Friendly_M279& wrapper, const RawData_M279& raw);
void run_fill_M280(Cursor& c, FPGA_Friendly_M280& wrapper, const RawData_M280& raw);
void run_fill_M281(Cursor& c, FPGA_Friendly_M281& wrapper, const RawData_M281& raw);
void run_fill_M282(Cursor& c, FPGA_Friendly_M282& wrapper, const RawData_M282& raw);
void run_fill_M283(Cursor& c, FPGA_Friendly_M283& wrapper, const RawData_M283& raw);
void run_fill_M284(Cursor& c, FPGA_Friendly_M284& wrapper, const RawData_M284& raw);
void run_fill_M285(Cursor& c, FPGA_Friendly_M285& wrapper, const RawData_M285& raw);
void run_fill_M286(Cursor& c, FPGA_Friendly_M286& wrapper, const RawData_M286& raw);
void run_fill_M287(Cursor& c, FPGA_Friendly_M287& wrapper, const RawData_M287& raw);
void run_fill_M288(Cursor& c, FPGA_Friendly_M288& wrapper, const RawData_M288& raw);
void run_fill_M289(Cursor& c, FPGA_Friendly_M289& wrapper, const RawData_M289& raw);
void run_fill_M290(Cursor& c, FPGA_Friendly_M290& wrapper, const RawData_M290& raw);
void run_fill_M291(Cursor& c, FPGA_Friendly_M291& wrapper, const RawData_M291& raw);
void run_fill_M292(Cursor& c, FPGA_Friendly_M292& wrapper, const RawData_M292& raw);
void run_fill_M293(Cursor& c, FPGA_Friendly_M293& wrapper, const RawData_M293& raw);
void run_fill_M294(Cursor& c, FPGA_Friendly_M294& wrapper, const RawData_M294& raw);
void run_fill_M295(Cursor& c, FPGA_Friendly_M295& wrapper, const RawData_M295& raw);
void run_fill_M296(Cursor& c, FPGA_Friendly_M296& wrapper, const RawData_M296& raw);
void run_fill_M297(Cursor& c, FPGA_Friendly_M297& wrapper, const RawData_M297& raw);
void run_fill_M298(Cursor& c, FPGA_Friendly_M298& wrapper, const RawData_M298& raw);
void run_fill_M299(Cursor& c, FPGA_Friendly_M299& wrapper, const RawData_M299& raw);
void run_fill_M300(Cursor& c, FPGA_Friendly_M300& wrapper, const RawData_M300& raw);
void run_fill_M301(Cursor& c, FPGA_Friendly_M301& wrapper, const RawData_M301& raw);
void run_fill_M302(Cursor& c, FPGA_Friendly_M302& wrapper, const RawData_M302& raw);
void run_fill_M303(Cursor& c, FPGA_Friendly_M303& wrapper, const RawData_M303& raw);
void run_fill_M304(Cursor& c, FPGA_Friendly_M304& wrapper, const RawData_M304& raw);
void run_fill_M305(Cursor& c, FPGA_Friendly_M305& wrapper, const RawData_M305& raw);
void run_fill_M306(Cursor& c, FPGA_Friendly_M306& wrapper, const RawData_M306& raw);
void run_fill_M307(Cursor& c, FPGA_Friendly_M307& wrapper, const RawData_M307& raw);
void run_fill_M308(Cursor& c, FPGA_Friendly_M308& wrapper, const RawData_M308& raw);
void run_fill_M309(Cursor& c, FPGA_Friendly_M309& wrapper, const RawData_M309& raw);
void run_fill_M310(Cursor& c, FPGA_Friendly_M310& wrapper, const RawData_M310& raw);

inline void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M2(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M3(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_start_f6(c);
    run_fill_M10(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M15(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_f13(c, raw.f13);
    wrapper.fill_f14(c, raw.f14);
}

inline void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_packed_f2(c, raw.f2);
}

inline void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M4(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M8(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M5(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M7(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M6(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M9(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M11(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M12(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M14(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M13(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M16(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M34(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M17(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M18(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M22(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M19(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M20(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M21(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M23(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
}

inline void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M24(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M25(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    for(size_t i=0; i<raw.f4.size(); ++i) wrapper.fill_f4(c, raw.f4[i], i);
}

inline void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M26(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M27(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M28(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M29(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_packed_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M30(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M33(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M31(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M32(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
}

inline void run_fill_M33(Cursor& c, FPGA_Friendly_M33& wrapper, const RawData_M33& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M34(Cursor& c, FPGA_Friendly_M34& wrapper, const RawData_M34& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M35(Cursor& c, FPGA_Friendly_M35& wrapper, const RawData_M35& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M36(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M63(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M65(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_start_f13(c);
    run_fill_M66(c, wrapper.shadow_f13, raw.f13);
    wrapper.fill_end_f13(c);
    wrapper.fill_f14(c, raw.f14);
}

inline void run_fill_M36(Cursor& c, FPGA_Friendly_M36& wrapper, const RawData_M36& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M37(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M43(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M45(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M46(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
}

inline void run_fill_M37(Cursor& c, FPGA_Friendly_M37& wrapper, const RawData_M37& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M38(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M38(Cursor& c, FPGA_Friendly_M38& wrapper, const RawData_M38& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M39(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M40(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
}

inline void run_fill_M39(Cursor& c, FPGA_Friendly_M39& wrapper, const RawData_M39& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M40(Cursor& c, FPGA_Friendly_M40& wrapper, const RawData_M40& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M41(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M41(Cursor& c, FPGA_Friendly_M41& wrapper, const RawData_M41& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M42(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M42(Cursor& c, FPGA_Friendly_M42& wrapper, const RawData_M42& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M43(Cursor& c, FPGA_Friendly_M43& wrapper, const RawData_M43& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M44(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M44(Cursor& c, FPGA_Friendly_M44& wrapper, const RawData_M44& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M45(Cursor& c, FPGA_Friendly_M45& wrapper, const RawData_M45& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M46(Cursor& c, FPGA_Friendly_M46& wrapper, const RawData_M46& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M47(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M47(Cursor& c, FPGA_Friendly_M47& wrapper, const RawData_M47& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M48(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M49(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M62(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M48(Cursor& c, FPGA_Friendly_M48& wrapper, const RawData_M48& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M49(Cursor& c, FPGA_Friendly_M49& wrapper, const RawData_M49& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M50(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M51(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M50(Cursor& c, FPGA_Friendly_M50& wrapper, const RawData_M50& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M51(Cursor& c, FPGA_Friendly_M51& wrapper, const RawData_M51& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M52(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M53(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M52(Cursor& c, FPGA_Friendly_M52& wrapper, const RawData_M52& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    for(size_t i=0; i<raw.f7.size(); ++i) wrapper.fill_f7(c, raw.f7[i], i);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M53(Cursor& c, FPGA_Friendly_M53& wrapper, const RawData_M53& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M54(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M54(Cursor& c, FPGA_Friendly_M54& wrapper, const RawData_M54& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_packed_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M55(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M56(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M55(Cursor& c, FPGA_Friendly_M55& wrapper, const RawData_M55& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M56(Cursor& c, FPGA_Friendly_M56& wrapper, const RawData_M56& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M57(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M57(Cursor& c, FPGA_Friendly_M57& wrapper, const RawData_M57& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M58(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M58(Cursor& c, FPGA_Friendly_M58& wrapper, const RawData_M58& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M59(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M59(Cursor& c, FPGA_Friendly_M59& wrapper, const RawData_M59& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M60(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M60(Cursor& c, FPGA_Friendly_M60& wrapper, const RawData_M60& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_start_f11(c);
    run_fill_M61(c, wrapper.shadow_f11, raw.f11);
    wrapper.fill_end_f11(c);
}

inline void run_fill_M61(Cursor& c, FPGA_Friendly_M61& wrapper, const RawData_M61& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    for(size_t i=0; i<raw.f5.size(); ++i) wrapper.fill_f5(c, raw.f5[i], i);
    for(size_t i=0; i<raw.f6.size(); ++i) wrapper.fill_f6(c, raw.f6[i], i);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M62(Cursor& c, FPGA_Friendly_M62& wrapper, const RawData_M62& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M63(Cursor& c, FPGA_Friendly_M63& wrapper, const RawData_M63& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M64(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M64(Cursor& c, FPGA_Friendly_M64& wrapper, const RawData_M64& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M65(Cursor& c, FPGA_Friendly_M65& wrapper, const RawData_M65& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M66(Cursor& c, FPGA_Friendly_M66& wrapper, const RawData_M66& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M67(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M67(Cursor& c, FPGA_Friendly_M67& wrapper, const RawData_M67& raw) {
    for(size_t i=0; i<raw.f1.size(); ++i) wrapper.fill_f1(c, raw.f1[i], i);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M68(Cursor& c, FPGA_Friendly_M68& wrapper, const RawData_M68& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M69(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M70(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_start_f11(c);
    run_fill_M72(c, wrapper.shadow_f11, raw.f11);
    wrapper.fill_end_f11(c);
    wrapper.fill_start_f12(c);
    run_fill_M100(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
    wrapper.fill_start_f13(c);
    run_fill_M103(c, wrapper.shadow_f13, raw.f13);
    wrapper.fill_end_f13(c);
    wrapper.fill_packed_f14(c, raw.f14);
    wrapper.fill_f15(c, raw.f15);
}

inline void run_fill_M69(Cursor& c, FPGA_Friendly_M69& wrapper, const RawData_M69& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    for(size_t i=0; i<raw.f5.size(); ++i) wrapper.fill_f5(c, raw.f5[i], i);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M70(Cursor& c, FPGA_Friendly_M70& wrapper, const RawData_M70& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M71(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M71(Cursor& c, FPGA_Friendly_M71& wrapper, const RawData_M71& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M72(Cursor& c, FPGA_Friendly_M72& wrapper, const RawData_M72& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M73(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M76(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M73(Cursor& c, FPGA_Friendly_M73& wrapper, const RawData_M73& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M74(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M74(Cursor& c, FPGA_Friendly_M74& wrapper, const RawData_M74& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M75(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_packed_f4(c, raw.f4);
}

inline void run_fill_M75(Cursor& c, FPGA_Friendly_M75& wrapper, const RawData_M75& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M76(Cursor& c, FPGA_Friendly_M76& wrapper, const RawData_M76& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M77(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M78(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M99(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M77(Cursor& c, FPGA_Friendly_M77& wrapper, const RawData_M77& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M78(Cursor& c, FPGA_Friendly_M78& wrapper, const RawData_M78& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M79(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M91(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M92(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M94(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_start_f7(c);
    run_fill_M97(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
}

inline void run_fill_M79(Cursor& c, FPGA_Friendly_M79& wrapper, const RawData_M79& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M80(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M80(Cursor& c, FPGA_Friendly_M80& wrapper, const RawData_M80& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M81(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M81(Cursor& c, FPGA_Friendly_M81& wrapper, const RawData_M81& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M82(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M83(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    for(size_t i=0; i<raw.f7.size(); ++i) wrapper.fill_f7(c, raw.f7[i], i);
}

inline void run_fill_M82(Cursor& c, FPGA_Friendly_M82& wrapper, const RawData_M82& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M83(Cursor& c, FPGA_Friendly_M83& wrapper, const RawData_M83& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M84(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M84(Cursor& c, FPGA_Friendly_M84& wrapper, const RawData_M84& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M85(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
}

inline void run_fill_M85(Cursor& c, FPGA_Friendly_M85& wrapper, const RawData_M85& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M86(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M86(Cursor& c, FPGA_Friendly_M86& wrapper, const RawData_M86& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M87(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M87(Cursor& c, FPGA_Friendly_M87& wrapper, const RawData_M87& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M88(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M90(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M88(Cursor& c, FPGA_Friendly_M88& wrapper, const RawData_M88& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M89(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M89(Cursor& c, FPGA_Friendly_M89& wrapper, const RawData_M89& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M90(Cursor& c, FPGA_Friendly_M90& wrapper, const RawData_M90& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M91(Cursor& c, FPGA_Friendly_M91& wrapper, const RawData_M91& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M92(Cursor& c, FPGA_Friendly_M92& wrapper, const RawData_M92& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M93(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M93(Cursor& c, FPGA_Friendly_M93& wrapper, const RawData_M93& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M94(Cursor& c, FPGA_Friendly_M94& wrapper, const RawData_M94& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M95(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M95(Cursor& c, FPGA_Friendly_M95& wrapper, const RawData_M95& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M96(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    for(size_t i=0; i<raw.f4.size(); ++i) wrapper.fill_f4(c, raw.f4[i], i);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M96(Cursor& c, FPGA_Friendly_M96& wrapper, const RawData_M96& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M97(Cursor& c, FPGA_Friendly_M97& wrapper, const RawData_M97& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M98(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M98(Cursor& c, FPGA_Friendly_M98& wrapper, const RawData_M98& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M99(Cursor& c, FPGA_Friendly_M99& wrapper, const RawData_M99& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M100(Cursor& c, FPGA_Friendly_M100& wrapper, const RawData_M100& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M101(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M101(Cursor& c, FPGA_Friendly_M101& wrapper, const RawData_M101& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M102(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M102(Cursor& c, FPGA_Friendly_M102& wrapper, const RawData_M102& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M103(Cursor& c, FPGA_Friendly_M103& wrapper, const RawData_M103& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M104(Cursor& c, FPGA_Friendly_M104& wrapper, const RawData_M104& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M105(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M123(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_packed_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
}

inline void run_fill_M105(Cursor& c, FPGA_Friendly_M105& wrapper, const RawData_M105& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    for(size_t i=0; i<raw.f3.size(); ++i) wrapper.fill_f3(c, raw.f3[i], i);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M106(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M106(Cursor& c, FPGA_Friendly_M106& wrapper, const RawData_M106& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M107(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M122(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M107(Cursor& c, FPGA_Friendly_M107& wrapper, const RawData_M107& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M108(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M111(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M108(Cursor& c, FPGA_Friendly_M108& wrapper, const RawData_M108& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M109(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M109(Cursor& c, FPGA_Friendly_M109& wrapper, const RawData_M109& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M110(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M110(Cursor& c, FPGA_Friendly_M110& wrapper, const RawData_M110& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M111(Cursor& c, FPGA_Friendly_M111& wrapper, const RawData_M111& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M112(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M112(Cursor& c, FPGA_Friendly_M112& wrapper, const RawData_M112& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M113(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M121(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M113(Cursor& c, FPGA_Friendly_M113& wrapper, const RawData_M113& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M114(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M114(Cursor& c, FPGA_Friendly_M114& wrapper, const RawData_M114& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M115(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M115(Cursor& c, FPGA_Friendly_M115& wrapper, const RawData_M115& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M116(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M116(Cursor& c, FPGA_Friendly_M116& wrapper, const RawData_M116& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M117(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M117(Cursor& c, FPGA_Friendly_M117& wrapper, const RawData_M117& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M118(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M118(Cursor& c, FPGA_Friendly_M118& wrapper, const RawData_M118& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M119(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M119(Cursor& c, FPGA_Friendly_M119& wrapper, const RawData_M119& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M120(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M120(Cursor& c, FPGA_Friendly_M120& wrapper, const RawData_M120& raw) {
    for(size_t i=0; i<raw.f1.size(); ++i) wrapper.fill_f1(c, raw.f1[i], i);
    for(size_t i=0; i<raw.f2.size(); ++i) wrapper.fill_f2(c, raw.f2[i], i);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M121(Cursor& c, FPGA_Friendly_M121& wrapper, const RawData_M121& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M122(Cursor& c, FPGA_Friendly_M122& wrapper, const RawData_M122& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M123(Cursor& c, FPGA_Friendly_M123& wrapper, const RawData_M123& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M124(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M124(Cursor& c, FPGA_Friendly_M124& wrapper, const RawData_M124& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M125(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M127(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M125(Cursor& c, FPGA_Friendly_M125& wrapper, const RawData_M125& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M126(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M126(Cursor& c, FPGA_Friendly_M126& wrapper, const RawData_M126& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M127(Cursor& c, FPGA_Friendly_M127& wrapper, const RawData_M127& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M128(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M128(Cursor& c, FPGA_Friendly_M128& wrapper, const RawData_M128& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M129(Cursor& c, FPGA_Friendly_M129& wrapper, const RawData_M129& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M130(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M131(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_start_f8(c);
    run_fill_M157(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_start_f12(c);
    run_fill_M160(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
    wrapper.fill_f13(c, raw.f13);
    wrapper.fill_f14(c, raw.f14);
}

inline void run_fill_M130(Cursor& c, FPGA_Friendly_M130& wrapper, const RawData_M130& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M131(Cursor& c, FPGA_Friendly_M131& wrapper, const RawData_M131& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M132(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M132(Cursor& c, FPGA_Friendly_M132& wrapper, const RawData_M132& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M133(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M136(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M133(Cursor& c, FPGA_Friendly_M133& wrapper, const RawData_M133& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M134(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M134(Cursor& c, FPGA_Friendly_M134& wrapper, const RawData_M134& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M135(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M135(Cursor& c, FPGA_Friendly_M135& wrapper, const RawData_M135& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M136(Cursor& c, FPGA_Friendly_M136& wrapper, const RawData_M136& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M137(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M154(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_start_f7(c);
    run_fill_M155(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M156(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M137(Cursor& c, FPGA_Friendly_M137& wrapper, const RawData_M137& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M138(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M139(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M138(Cursor& c, FPGA_Friendly_M138& wrapper, const RawData_M138& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M139(Cursor& c, FPGA_Friendly_M139& wrapper, const RawData_M139& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M140(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M153(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M140(Cursor& c, FPGA_Friendly_M140& wrapper, const RawData_M140& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M141(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_packed_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M151(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M152(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M141(Cursor& c, FPGA_Friendly_M141& wrapper, const RawData_M141& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M142(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M142(Cursor& c, FPGA_Friendly_M142& wrapper, const RawData_M142& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M143(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M143(Cursor& c, FPGA_Friendly_M143& wrapper, const RawData_M143& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M144(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_packed_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_start_f12(c);
    run_fill_M147(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
}

inline void run_fill_M144(Cursor& c, FPGA_Friendly_M144& wrapper, const RawData_M144& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M145(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M145(Cursor& c, FPGA_Friendly_M145& wrapper, const RawData_M145& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M146(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M146(Cursor& c, FPGA_Friendly_M146& wrapper, const RawData_M146& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M147(Cursor& c, FPGA_Friendly_M147& wrapper, const RawData_M147& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M148(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M148(Cursor& c, FPGA_Friendly_M148& wrapper, const RawData_M148& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M149(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M149(Cursor& c, FPGA_Friendly_M149& wrapper, const RawData_M149& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M150(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M150(Cursor& c, FPGA_Friendly_M150& wrapper, const RawData_M150& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M151(Cursor& c, FPGA_Friendly_M151& wrapper, const RawData_M151& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M152(Cursor& c, FPGA_Friendly_M152& wrapper, const RawData_M152& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M153(Cursor& c, FPGA_Friendly_M153& wrapper, const RawData_M153& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M154(Cursor& c, FPGA_Friendly_M154& wrapper, const RawData_M154& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M155(Cursor& c, FPGA_Friendly_M155& wrapper, const RawData_M155& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M156(Cursor& c, FPGA_Friendly_M156& wrapper, const RawData_M156& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M157(Cursor& c, FPGA_Friendly_M157& wrapper, const RawData_M157& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M158(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M159(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M158(Cursor& c, FPGA_Friendly_M158& wrapper, const RawData_M158& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M159(Cursor& c, FPGA_Friendly_M159& wrapper, const RawData_M159& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M160(Cursor& c, FPGA_Friendly_M160& wrapper, const RawData_M160& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M161(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M162(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M161(Cursor& c, FPGA_Friendly_M161& wrapper, const RawData_M161& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M162(Cursor& c, FPGA_Friendly_M162& wrapper, const RawData_M162& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M163(Cursor& c, FPGA_Friendly_M163& wrapper, const RawData_M163& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M164(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M187(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_packed_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M164(Cursor& c, FPGA_Friendly_M164& wrapper, const RawData_M164& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M165(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M183(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
}

inline void run_fill_M165(Cursor& c, FPGA_Friendly_M165& wrapper, const RawData_M165& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M166(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M166(Cursor& c, FPGA_Friendly_M166& wrapper, const RawData_M166& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M167(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_packed_f3(c, raw.f3);
}

inline void run_fill_M167(Cursor& c, FPGA_Friendly_M167& wrapper, const RawData_M167& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M168(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M182(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M168(Cursor& c, FPGA_Friendly_M168& wrapper, const RawData_M168& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M169(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M169(Cursor& c, FPGA_Friendly_M169& wrapper, const RawData_M169& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M170(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M171(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M172(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M170(Cursor& c, FPGA_Friendly_M170& wrapper, const RawData_M170& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M171(Cursor& c, FPGA_Friendly_M171& wrapper, const RawData_M171& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M172(Cursor& c, FPGA_Friendly_M172& wrapper, const RawData_M172& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M173(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M174(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M173(Cursor& c, FPGA_Friendly_M173& wrapper, const RawData_M173& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M174(Cursor& c, FPGA_Friendly_M174& wrapper, const RawData_M174& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M175(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M175(Cursor& c, FPGA_Friendly_M175& wrapper, const RawData_M175& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M176(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M176(Cursor& c, FPGA_Friendly_M176& wrapper, const RawData_M176& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M177(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M178(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M177(Cursor& c, FPGA_Friendly_M177& wrapper, const RawData_M177& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M178(Cursor& c, FPGA_Friendly_M178& wrapper, const RawData_M178& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M179(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M179(Cursor& c, FPGA_Friendly_M179& wrapper, const RawData_M179& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M180(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_start_f12(c);
    run_fill_M181(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
}

inline void run_fill_M180(Cursor& c, FPGA_Friendly_M180& wrapper, const RawData_M180& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M181(Cursor& c, FPGA_Friendly_M181& wrapper, const RawData_M181& raw) {
    for(size_t i=0; i<raw.f1.size(); ++i) wrapper.fill_f1(c, raw.f1[i], i);
}

inline void run_fill_M182(Cursor& c, FPGA_Friendly_M182& wrapper, const RawData_M182& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M183(Cursor& c, FPGA_Friendly_M183& wrapper, const RawData_M183& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M184(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M185(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M186(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_packed_f6(c, raw.f6);
}

inline void run_fill_M184(Cursor& c, FPGA_Friendly_M184& wrapper, const RawData_M184& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M185(Cursor& c, FPGA_Friendly_M185& wrapper, const RawData_M185& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M186(Cursor& c, FPGA_Friendly_M186& wrapper, const RawData_M186& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M187(Cursor& c, FPGA_Friendly_M187& wrapper, const RawData_M187& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M188(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M189(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
}

inline void run_fill_M188(Cursor& c, FPGA_Friendly_M188& wrapper, const RawData_M188& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M189(Cursor& c, FPGA_Friendly_M189& wrapper, const RawData_M189& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M190(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M190(Cursor& c, FPGA_Friendly_M190& wrapper, const RawData_M190& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M191(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M191(Cursor& c, FPGA_Friendly_M191& wrapper, const RawData_M191& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M192(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M192(Cursor& c, FPGA_Friendly_M192& wrapper, const RawData_M192& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M193(Cursor& c, FPGA_Friendly_M193& wrapper, const RawData_M193& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M194(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_start_f11(c);
    run_fill_M196(c, wrapper.shadow_f11, raw.f11);
    wrapper.fill_end_f11(c);
    wrapper.fill_start_f12(c);
    run_fill_M216(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
    wrapper.fill_f13(c, raw.f13);
    wrapper.fill_start_f14(c);
    run_fill_M222(c, wrapper.shadow_f14, raw.f14);
    wrapper.fill_end_f14(c);
}

inline void run_fill_M194(Cursor& c, FPGA_Friendly_M194& wrapper, const RawData_M194& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M195(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M195(Cursor& c, FPGA_Friendly_M195& wrapper, const RawData_M195& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M196(Cursor& c, FPGA_Friendly_M196& wrapper, const RawData_M196& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M197(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M197(Cursor& c, FPGA_Friendly_M197& wrapper, const RawData_M197& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M198(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M200(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M202(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_start_f6(c);
    run_fill_M203(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
}

inline void run_fill_M198(Cursor& c, FPGA_Friendly_M198& wrapper, const RawData_M198& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M199(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M199(Cursor& c, FPGA_Friendly_M199& wrapper, const RawData_M199& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M200(Cursor& c, FPGA_Friendly_M200& wrapper, const RawData_M200& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M201(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M201(Cursor& c, FPGA_Friendly_M201& wrapper, const RawData_M201& raw) {
    wrapper.fill_f1(c, raw.f1);
    for(size_t i=0; i<raw.f2.size(); ++i) wrapper.fill_f2(c, raw.f2[i], i);
}

inline void run_fill_M202(Cursor& c, FPGA_Friendly_M202& wrapper, const RawData_M202& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M203(Cursor& c, FPGA_Friendly_M203& wrapper, const RawData_M203& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M204(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M204(Cursor& c, FPGA_Friendly_M204& wrapper, const RawData_M204& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M205(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    for(size_t i=0; i<raw.f3.size(); ++i) wrapper.fill_f3(c, raw.f3[i], i);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M206(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M205(Cursor& c, FPGA_Friendly_M205& wrapper, const RawData_M205& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M206(Cursor& c, FPGA_Friendly_M206& wrapper, const RawData_M206& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M207(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M215(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M207(Cursor& c, FPGA_Friendly_M207& wrapper, const RawData_M207& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M208(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M208(Cursor& c, FPGA_Friendly_M208& wrapper, const RawData_M208& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M209(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M209(Cursor& c, FPGA_Friendly_M209& wrapper, const RawData_M209& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M210(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M210(Cursor& c, FPGA_Friendly_M210& wrapper, const RawData_M210& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M211(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M211(Cursor& c, FPGA_Friendly_M211& wrapper, const RawData_M211& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M212(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M212(Cursor& c, FPGA_Friendly_M212& wrapper, const RawData_M212& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M213(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M213(Cursor& c, FPGA_Friendly_M213& wrapper, const RawData_M213& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M214(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M214(Cursor& c, FPGA_Friendly_M214& wrapper, const RawData_M214& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M215(Cursor& c, FPGA_Friendly_M215& wrapper, const RawData_M215& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M216(Cursor& c, FPGA_Friendly_M216& wrapper, const RawData_M216& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M217(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M218(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M219(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M220(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
}

inline void run_fill_M217(Cursor& c, FPGA_Friendly_M217& wrapper, const RawData_M217& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M218(Cursor& c, FPGA_Friendly_M218& wrapper, const RawData_M218& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M219(Cursor& c, FPGA_Friendly_M219& wrapper, const RawData_M219& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M220(Cursor& c, FPGA_Friendly_M220& wrapper, const RawData_M220& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M221(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M221(Cursor& c, FPGA_Friendly_M221& wrapper, const RawData_M221& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M222(Cursor& c, FPGA_Friendly_M222& wrapper, const RawData_M222& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M223(Cursor& c, FPGA_Friendly_M223& wrapper, const RawData_M223& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M224(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M230(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_start_f11(c);
    run_fill_M231(c, wrapper.shadow_f11, raw.f11);
    wrapper.fill_end_f11(c);
    wrapper.fill_start_f12(c);
    run_fill_M232(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
    wrapper.fill_start_f13(c);
    run_fill_M251(c, wrapper.shadow_f13, raw.f13);
    wrapper.fill_end_f13(c);
    wrapper.fill_f14(c, raw.f14);
    wrapper.fill_f15(c, raw.f15);
}

inline void run_fill_M224(Cursor& c, FPGA_Friendly_M224& wrapper, const RawData_M224& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M225(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M225(Cursor& c, FPGA_Friendly_M225& wrapper, const RawData_M225& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M226(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M226(Cursor& c, FPGA_Friendly_M226& wrapper, const RawData_M226& raw) {
    for(size_t i=0; i<raw.f1.size(); ++i) wrapper.fill_f1(c, raw.f1[i], i);
    wrapper.fill_start_f2(c);
    run_fill_M227(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M227(Cursor& c, FPGA_Friendly_M227& wrapper, const RawData_M227& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M228(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M229(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
}

inline void run_fill_M228(Cursor& c, FPGA_Friendly_M228& wrapper, const RawData_M228& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M229(Cursor& c, FPGA_Friendly_M229& wrapper, const RawData_M229& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M230(Cursor& c, FPGA_Friendly_M230& wrapper, const RawData_M230& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M231(Cursor& c, FPGA_Friendly_M231& wrapper, const RawData_M231& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M232(Cursor& c, FPGA_Friendly_M232& wrapper, const RawData_M232& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M233(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M234(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M249(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M233(Cursor& c, FPGA_Friendly_M233& wrapper, const RawData_M233& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M234(Cursor& c, FPGA_Friendly_M234& wrapper, const RawData_M234& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    for(size_t i=0; i<raw.f3.size(); ++i) wrapper.fill_f3(c, raw.f3[i], i);
    wrapper.fill_start_f4(c);
    run_fill_M235(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M248(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M235(Cursor& c, FPGA_Friendly_M235& wrapper, const RawData_M235& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M236(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M236(Cursor& c, FPGA_Friendly_M236& wrapper, const RawData_M236& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M237(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M237(Cursor& c, FPGA_Friendly_M237& wrapper, const RawData_M237& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M238(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M238(Cursor& c, FPGA_Friendly_M238& wrapper, const RawData_M238& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M239(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M240(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M239(Cursor& c, FPGA_Friendly_M239& wrapper, const RawData_M239& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M240(Cursor& c, FPGA_Friendly_M240& wrapper, const RawData_M240& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M241(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M247(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M241(Cursor& c, FPGA_Friendly_M241& wrapper, const RawData_M241& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M242(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M242(Cursor& c, FPGA_Friendly_M242& wrapper, const RawData_M242& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M243(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M243(Cursor& c, FPGA_Friendly_M243& wrapper, const RawData_M243& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M244(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M244(Cursor& c, FPGA_Friendly_M244& wrapper, const RawData_M244& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M245(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M245(Cursor& c, FPGA_Friendly_M245& wrapper, const RawData_M245& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M246(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M246(Cursor& c, FPGA_Friendly_M246& wrapper, const RawData_M246& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M247(Cursor& c, FPGA_Friendly_M247& wrapper, const RawData_M247& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_packed_f3(c, raw.f3);
}

inline void run_fill_M248(Cursor& c, FPGA_Friendly_M248& wrapper, const RawData_M248& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M249(Cursor& c, FPGA_Friendly_M249& wrapper, const RawData_M249& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M250(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M250(Cursor& c, FPGA_Friendly_M250& wrapper, const RawData_M250& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M251(Cursor& c, FPGA_Friendly_M251& wrapper, const RawData_M251& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M252(Cursor& c, FPGA_Friendly_M252& wrapper, const RawData_M252& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M253(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_start_f8(c);
    run_fill_M256(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M258(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_start_f13(c);
    run_fill_M280(c, wrapper.shadow_f13, raw.f13);
    wrapper.fill_end_f13(c);
    wrapper.fill_f14(c, raw.f14);
}

inline void run_fill_M253(Cursor& c, FPGA_Friendly_M253& wrapper, const RawData_M253& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M254(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M254(Cursor& c, FPGA_Friendly_M254& wrapper, const RawData_M254& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M255(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M255(Cursor& c, FPGA_Friendly_M255& wrapper, const RawData_M255& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M256(Cursor& c, FPGA_Friendly_M256& wrapper, const RawData_M256& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_packed_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M257(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
}

inline void run_fill_M257(Cursor& c, FPGA_Friendly_M257& wrapper, const RawData_M257& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_packed_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M258(Cursor& c, FPGA_Friendly_M258& wrapper, const RawData_M258& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M259(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M279(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M259(Cursor& c, FPGA_Friendly_M259& wrapper, const RawData_M259& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M260(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M260(Cursor& c, FPGA_Friendly_M260& wrapper, const RawData_M260& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M261(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M263(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
}

inline void run_fill_M261(Cursor& c, FPGA_Friendly_M261& wrapper, const RawData_M261& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M262(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M262(Cursor& c, FPGA_Friendly_M262& wrapper, const RawData_M262& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M263(Cursor& c, FPGA_Friendly_M263& wrapper, const RawData_M263& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M264(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M267(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M278(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_f13(c, raw.f13);
}

inline void run_fill_M264(Cursor& c, FPGA_Friendly_M264& wrapper, const RawData_M264& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M265(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M265(Cursor& c, FPGA_Friendly_M265& wrapper, const RawData_M265& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M266(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M266(Cursor& c, FPGA_Friendly_M266& wrapper, const RawData_M266& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M267(Cursor& c, FPGA_Friendly_M267& wrapper, const RawData_M267& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M268(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M277(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M268(Cursor& c, FPGA_Friendly_M268& wrapper, const RawData_M268& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M269(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M269(Cursor& c, FPGA_Friendly_M269& wrapper, const RawData_M269& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M270(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M271(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
}

inline void run_fill_M270(Cursor& c, FPGA_Friendly_M270& wrapper, const RawData_M270& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M271(Cursor& c, FPGA_Friendly_M271& wrapper, const RawData_M271& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M272(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M272(Cursor& c, FPGA_Friendly_M272& wrapper, const RawData_M272& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M273(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M273(Cursor& c, FPGA_Friendly_M273& wrapper, const RawData_M273& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M274(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M274(Cursor& c, FPGA_Friendly_M274& wrapper, const RawData_M274& raw) {
    for(size_t i=0; i<raw.f1.size(); ++i) wrapper.fill_f1(c, raw.f1[i], i);
    wrapper.fill_start_f2(c);
    run_fill_M275(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M275(Cursor& c, FPGA_Friendly_M275& wrapper, const RawData_M275& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M276(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M276(Cursor& c, FPGA_Friendly_M276& wrapper, const RawData_M276& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M277(Cursor& c, FPGA_Friendly_M277& wrapper, const RawData_M277& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M278(Cursor& c, FPGA_Friendly_M278& wrapper, const RawData_M278& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M279(Cursor& c, FPGA_Friendly_M279& wrapper, const RawData_M279& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M280(Cursor& c, FPGA_Friendly_M280& wrapper, const RawData_M280& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M281(Cursor& c, FPGA_Friendly_M281& wrapper, const RawData_M281& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M282(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M290(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M292(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_f13(c, raw.f13);
}

inline void run_fill_M282(Cursor& c, FPGA_Friendly_M282& wrapper, const RawData_M282& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M283(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M285(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
}

inline void run_fill_M283(Cursor& c, FPGA_Friendly_M283& wrapper, const RawData_M283& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M284(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M284(Cursor& c, FPGA_Friendly_M284& wrapper, const RawData_M284& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M285(Cursor& c, FPGA_Friendly_M285& wrapper, const RawData_M285& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    for(size_t i=0; i<raw.f3.size(); ++i) wrapper.fill_f3(c, raw.f3[i], i);
    wrapper.fill_start_f4(c);
    run_fill_M286(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M286(Cursor& c, FPGA_Friendly_M286& wrapper, const RawData_M286& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M287(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M289(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M287(Cursor& c, FPGA_Friendly_M287& wrapper, const RawData_M287& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M288(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M288(Cursor& c, FPGA_Friendly_M288& wrapper, const RawData_M288& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M289(Cursor& c, FPGA_Friendly_M289& wrapper, const RawData_M289& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M290(Cursor& c, FPGA_Friendly_M290& wrapper, const RawData_M290& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M291(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
}

inline void run_fill_M291(Cursor& c, FPGA_Friendly_M291& wrapper, const RawData_M291& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    for(size_t i=0; i<raw.f6.size(); ++i) wrapper.fill_f6(c, raw.f6[i], i);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
}

inline void run_fill_M292(Cursor& c, FPGA_Friendly_M292& wrapper, const RawData_M292& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M293(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M293(Cursor& c, FPGA_Friendly_M293& wrapper, const RawData_M293& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M294(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M295(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M294(Cursor& c, FPGA_Friendly_M294& wrapper, const RawData_M294& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M295(Cursor& c, FPGA_Friendly_M295& wrapper, const RawData_M295& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_packed_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M296(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M297(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M296(Cursor& c, FPGA_Friendly_M296& wrapper, const RawData_M296& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M297(Cursor& c, FPGA_Friendly_M297& wrapper, const RawData_M297& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M298(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M300(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M301(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M298(Cursor& c, FPGA_Friendly_M298& wrapper, const RawData_M298& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M299(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_packed_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M299(Cursor& c, FPGA_Friendly_M299& wrapper, const RawData_M299& raw) {
    wrapper.fill_f1(c, raw.f1);
    for(size_t i=0; i<raw.f2.size(); ++i) wrapper.fill_f2(c, raw.f2[i], i);
}

inline void run_fill_M300(Cursor& c, FPGA_Friendly_M300& wrapper, const RawData_M300& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
}

inline void run_fill_M301(Cursor& c, FPGA_Friendly_M301& wrapper, const RawData_M301& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M302(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M302(Cursor& c, FPGA_Friendly_M302& wrapper, const RawData_M302& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_packed_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M303(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M303(Cursor& c, FPGA_Friendly_M303& wrapper, const RawData_M303& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M304(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M304(Cursor& c, FPGA_Friendly_M304& wrapper, const RawData_M304& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M305(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M305(Cursor& c, FPGA_Friendly_M305& wrapper, const RawData_M305& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M306(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M306(Cursor& c, FPGA_Friendly_M306& wrapper, const RawData_M306& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M307(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M307(Cursor& c, FPGA_Friendly_M307& wrapper, const RawData_M307& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M308(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M308(Cursor& c, FPGA_Friendly_M308& wrapper, const RawData_M308& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M309(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M310(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M309(Cursor& c, FPGA_Friendly_M309& wrapper, const RawData_M309& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M310(Cursor& c, FPGA_Friendly_M310& wrapper, const RawData_M310& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
}

