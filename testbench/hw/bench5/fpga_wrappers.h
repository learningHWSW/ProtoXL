
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <cstdlib>
#include <algorithm>
#include "workload.h"

#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x)   __builtin_expect(!!(x), 1)
    #define UNLIKELY(x) __builtin_expect(!!(x), 0)
    #define FORCE_INLINE __attribute__((always_inline)) inline
#else
    #define LIKELY(x)   (x)
    #define UNLIKELY(x) (x)
    #define FORCE_INLINE inline
#endif

class FPGA_Friendly_M41 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_for_f6 = 2827U;
    static constexpr uint32_t header_for_f7 = 3105U;
    static constexpr uint32_t header_for_f8 = 3333U;
    static constexpr uint32_t header_for_f9 = 3589U;
    static constexpr uint32_t header_for_f10 = 3857U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    std::vector<uint64_t> header_f8;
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
        reserve_f9();
        reserve_f10();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8.assign(count, h);
    }
    inline void fill_f8(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f8[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, const std::string& s) {
        uint64_t h = header_f9;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, uint64_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M40 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M41 shadow_f2;

    FPGA_Friendly_M40() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M39 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1057U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M40 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M39() { reserve_static_fields(); }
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
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M38 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 1313U;
    static constexpr uint32_t header_for_f6 = 2305U;
    static constexpr uint32_t header_for_f7 = 2593U;
    static constexpr uint32_t header_for_f8 = 2865U;

    FPGA_Friendly_M39 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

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
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int64_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M37 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M38 shadow_f3;

    FPGA_Friendly_M37() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M35 {
public:
    static constexpr uint32_t header_for_f1 = 273U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M35() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M36 {
public:
    static constexpr uint32_t header_for_f1 = 273U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1281U;
    static constexpr uint32_t header_for_f5 = 1569U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M36() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M42 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M34 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_for_f5 = 1825U;
    static constexpr uint32_t header_for_f6 = 2337U;
    static constexpr uint32_t header_for_f7 = 2593U;
    static constexpr uint32_t header_for_f8 = 2865U;
    static constexpr uint32_t header_for_f9 = 3329U;
    static constexpr uint32_t header_for_f10 = 3589U;
    static constexpr uint32_t header_start_f10 = 16780805U;
    static constexpr uint32_t header_end_f10   = 33558021U;
    static constexpr uint32_t header_for_f11 = 4101U;
    static constexpr uint32_t header_start_f11 = 16781317U;
    static constexpr uint32_t header_end_f11   = 33558533U;
    static constexpr uint32_t header_for_f12 = 4385U;
    static constexpr uint32_t header_for_f13 = 5137U;
    static constexpr uint32_t header_for_f14 = 5381U;
    static constexpr uint32_t header_start_f14 = 16782597U;
    static constexpr uint32_t header_end_f14   = 33559813U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M35 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M36 shadow_f10;
    FPGA_Friendly_M37 shadow_f11;
    uint64_t header_f12 = 0;
    uint64_t header_f13 = 0;
    FPGA_Friendly_M42 shadow_f14;

    FPGA_Friendly_M34() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int64_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() { /* Handled automatically */ }
    inline void fill_start_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f10, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f10, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() { /* Handled automatically */ }
    inline void fill_start_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f11, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f11, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, int32_t v) {
        uint64_t h = header_f12;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, uint64_t v) {
        uint64_t h = header_f13;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f14() { /* Handled automatically */ }
    inline void fill_start_f14(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f14, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f14(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f14, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M47 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M47() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M46 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_packed_start_f2 = 83886593U;
    static constexpr uint32_t header_end_f2   = 100663809U;
    static constexpr uint32_t header_for_f3 = 1329U;

    uint64_t header_f1 = 0;
    std::vector<uint64_t> header_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M46() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_f2(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_f2; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_f2; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M44 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 2565U;
    static constexpr uint32_t header_start_f3 = 16779781U;
    static constexpr uint32_t header_end_f3   = 33556997U;
    static constexpr uint32_t header_for_f4 = 2821U;
    static constexpr uint32_t header_start_f4 = 16780037U;
    static constexpr uint32_t header_end_f4   = 33557253U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M45 shadow_f2;
    FPGA_Friendly_M46 shadow_f3;
    FPGA_Friendly_M47 shadow_f4;

    FPGA_Friendly_M44() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M49 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 529U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M49() { reserve_static_fields(); }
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
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M53 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 529U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M53() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M52 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1547U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M53 shadow_f5;

    FPGA_Friendly_M52() { reserve_static_fields(); }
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
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M51 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1027U;
    static constexpr uint32_t header_for_f4 = 1793U;
    static constexpr uint32_t header_for_f5 = 2059U;
    static constexpr uint32_t header_for_f6 = 2309U;
    static constexpr uint32_t header_start_f6 = 16779525U;
    static constexpr uint32_t header_end_f6   = 33556741U;
    static constexpr uint32_t header_for_f7 = 3089U;
    static constexpr uint32_t header_for_f8 = 3339U;
    static constexpr uint32_t header_for_f9 = 3617U;
    static constexpr uint32_t header_for_f10 = 4613U;
    static constexpr uint32_t header_for_f11 = 5125U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M52 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    std::vector<uint64_t> header_f11;

    FPGA_Friendly_M51() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, double v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint64_t v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, float v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, const std::string& s) {
        uint64_t h = header_f10;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f11(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11.assign(count, h);
    }
    inline void fill_f11(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f11[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M50 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 817U;

    FPGA_Friendly_M51 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M50() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M48 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 3361U;
    static constexpr uint32_t header_for_f4 = 4107U;
    static constexpr uint32_t header_for_f5 = 4875U;
    static constexpr uint32_t header_for_f6 = 5381U;
    static constexpr uint32_t header_for_f7 = 5635U;
    static constexpr uint32_t header_for_f8 = 5893U;
    static constexpr uint32_t header_for_f9 = 6147U;
    static constexpr uint32_t header_for_f10 = 6405U;
    static constexpr uint32_t header_start_f10 = 16783621U;
    static constexpr uint32_t header_end_f10   = 33560837U;

    FPGA_Friendly_M49 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M50 shadow_f10;

    FPGA_Friendly_M48() { reserve_static_fields(); }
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

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, const std::string& s) {
        uint64_t h = header_f6;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, uint64_t v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, const std::string& s) {
        uint64_t h = header_f8;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, double v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() { /* Handled automatically */ }
    inline void fill_start_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f10, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f10(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f10, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M43 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1569U;
    static constexpr uint32_t header_for_f5 = 2097U;
    static constexpr uint32_t header_for_f6 = 2593U;
    static constexpr uint32_t header_for_f7 = 2865U;
    static constexpr uint32_t header_for_f8 = 4641U;
    static constexpr uint32_t header_for_f9 = 4897U;
    static constexpr uint32_t header_for_f10 = 5409U;
    static constexpr uint32_t header_for_f11 = 6673U;
    static constexpr uint32_t header_for_f12 = 6917U;
    static constexpr uint32_t header_start_f12 = 16784133U;
    static constexpr uint32_t header_end_f12   = 33561349U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M44 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    FPGA_Friendly_M48 shadow_f12;

    FPGA_Friendly_M43() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int64_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int64_t v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, uint64_t v) {
        uint64_t h = header_f11;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f12() { /* Handled automatically */ }
    inline void fill_start_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f12, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f12(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f12, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M89 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 801U;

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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M88 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_start_f2 = 16779525U;
    static constexpr uint32_t header_end_f2   = 33556741U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M89 shadow_f2;

    FPGA_Friendly_M88() { reserve_static_fields(); }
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
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M66 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M66() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M91 {
public:
    static constexpr uint32_t header_for_f1 = 261U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M91() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1121U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1541U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M32() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, bool v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 2059U;
    static constexpr uint32_t header_for_f3 = 2337U;
    static constexpr uint32_t header_for_f4 = 2593U;
    static constexpr uint32_t header_for_f5 = 2913U;
    static constexpr uint32_t header_for_f6 = 3333U;
    static constexpr uint32_t header_for_f7 = 3589U;
    static constexpr uint32_t header_start_f7 = 16780805U;
    static constexpr uint32_t header_end_f7   = 33558021U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M32 shadow_f7;

    FPGA_Friendly_M31() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, bool v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, const std::string& s) {
        uint64_t h = header_f6;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M30 {
public:
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_start_f1 = 16778245U;
    static constexpr uint32_t header_end_f1   = 33555461U;
    static constexpr uint32_t header_for_f2 = 1297U;

    FPGA_Friendly_M31 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M30() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M33 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 773U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M33() { reserve_static_fields(); }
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
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1803U;
    static constexpr uint32_t header_for_f6 = 2309U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M30 shadow_f2;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M33 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M29() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, const std::string& s) {
        uint64_t h = header_f6;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M74 {
public:
    static constexpr uint32_t header_for_f1 = 267U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M74() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M75 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 771U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M75() { reserve_static_fields(); }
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
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, double v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M73 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1029U;

    FPGA_Friendly_M74 shadow_f1;
    FPGA_Friendly_M75 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M73() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M71 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_packed_start_f2 = 83886881U;
    static constexpr uint32_t header_end_f2   = 100664097U;

    uint64_t header_f1 = 0;
    std::vector<uint64_t> header_f2;

    FPGA_Friendly_M71() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_f2(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_f2; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_f2; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M70 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M71 shadow_f2;

    FPGA_Friendly_M70() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M69 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_start_f4 = 16779269U;
    static constexpr uint32_t header_end_f4   = 33556485U;
    static constexpr uint32_t header_for_f5 = 2337U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M70 shadow_f4;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M69() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M68 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1029U;

    FPGA_Friendly_M69 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M68() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M11() { reserve_static_fields(); }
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
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 529U;

    FPGA_Friendly_M11 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M10() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr uint32_t header_for_f1 = 609U;
    static constexpr uint32_t header_for_f2 = 1541U;
    static constexpr uint32_t header_start_f2 = 16778757U;
    static constexpr uint32_t header_end_f2   = 33555973U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M10 shadow_f2;

    FPGA_Friendly_M9() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 769U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M21() { reserve_static_fields(); }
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
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;

    FPGA_Friendly_M21 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M20() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M20 shadow_f2;

    FPGA_Friendly_M19() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr uint32_t header_for_f1 = 273U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M19 shadow_f2;

    FPGA_Friendly_M18() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M25() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M87 {
public:
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M87() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M86 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_for_f4 = 1329U;
    static constexpr uint32_t header_for_f5 = 1569U;

    FPGA_Friendly_M87 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M86() { reserve_static_fields(); }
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

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int64_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M83 {
public:
    static constexpr uint32_t header_for_f1 = 817U;
    static constexpr uint32_t header_for_f2 = 1057U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M83() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M90 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_packed_start_f3 = 83887201U;
    static constexpr uint32_t header_end_f3   = 100664417U;
    static constexpr uint32_t header_for_f4 = 1291U;

    FPGA_Friendly_M91 shadow_f1;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M90() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f4();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_f3(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_f3; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            bool tmp_a = static_cast<bool>(arr[i]);
            bool tmp_b = static_cast<bool>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(bool));
            std::memcpy(&val_b, &tmp_b, sizeof(bool));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            bool tmp_a = static_cast<bool>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(bool));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_f3; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M85 {
public:
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 1089U;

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

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M84 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 2565U;
    static constexpr uint32_t header_start_f2 = 16779781U;
    static constexpr uint32_t header_end_f2   = 33556997U;
    static constexpr uint32_t header_for_f3 = 3077U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M85 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M84() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M82 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 515U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
    static constexpr uint32_t header_for_f5 = 3073U;
    static constexpr uint32_t header_for_f6 = 4613U;
    static constexpr uint32_t header_start_f6 = 16781829U;
    static constexpr uint32_t header_end_f6   = 33559045U;
    static constexpr uint32_t header_for_f7 = 4869U;
    static constexpr uint32_t header_start_f7 = 16782085U;
    static constexpr uint32_t header_end_f7   = 33559301U;
    static constexpr uint32_t header_for_f8 = 5381U;
    static constexpr uint32_t header_start_f8 = 16782597U;
    static constexpr uint32_t header_end_f8   = 33559813U;
    static constexpr uint32_t header_for_f9 = 5665U;
    static constexpr uint32_t header_for_f10 = 5921U;
    static constexpr uint32_t header_for_f11 = 6433U;
    static constexpr uint32_t header_for_f12 = 6689U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M83 shadow_f4;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M84 shadow_f6;
    FPGA_Friendly_M88 shadow_f7;
    FPGA_Friendly_M90 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

    FPGA_Friendly_M82() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, double v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int64_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int32_t v) {
        uint64_t h = header_f11;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, int32_t v) {
        uint64_t h = header_f12;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M5() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M3() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M77 {
public:
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1547U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M77() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, float v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M81 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M81() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M80 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;

    FPGA_Friendly_M81 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M80() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M79 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M80 shadow_f2;

    FPGA_Friendly_M79() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M78 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 1057U;

    FPGA_Friendly_M79 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M78() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M76 {
public:
    static constexpr uint32_t header_for_f1 = 1121U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1793U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M76() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M72 {
public:
    static constexpr uint32_t header_for_f1 = 259U;
    static constexpr uint32_t header_packed_start_f1 = 83886339U;
    static constexpr uint32_t header_end_f1   = 100663555U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
    static constexpr uint32_t header_for_f5 = 1803U;
    static constexpr uint32_t header_for_f6 = 2097U;
    static constexpr uint32_t header_for_f7 = 2315U;
    static constexpr uint32_t header_for_f8 = 3361U;
    static constexpr uint32_t header_for_f9 = 3845U;
    static constexpr uint32_t header_start_f9 = 16781061U;
    static constexpr uint32_t header_end_f9   = 33558277U;
    static constexpr uint32_t header_for_f10 = 4385U;

    std::vector<uint64_t> header_f1;
    FPGA_Friendly_M73 shadow_f2;
    FPGA_Friendly_M76 shadow_f3;
    FPGA_Friendly_M77 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M78 shadow_f9;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M72() { reserve_static_fields(); }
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
    }

    void reserve_f1(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_f1(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_f1; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_f1; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int64_t v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, float v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() { /* Handled automatically */ }
    inline void fill_start_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f9, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f9, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M4 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 515U;

    FPGA_Friendly_M5 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M4() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M60 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1057U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M60() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M59 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 529U;

    FPGA_Friendly_M60 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M59() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr uint32_t header_for_f1 = 609U;
    static constexpr uint32_t header_packed_start_f1 = 83886689U;
    static constexpr uint32_t header_end_f1   = 100663905U;

    std::vector<uint64_t> header_f1;

    FPGA_Friendly_M27() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_f1(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_f1(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_f1; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            bool tmp_a = static_cast<bool>(arr[i]);
            bool tmp_b = static_cast<bool>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(bool));
            std::memcpy(&val_b, &tmp_b, sizeof(bool));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            bool tmp_a = static_cast<bool>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(bool));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_f1; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M63 {
public:
    static constexpr uint32_t header_for_f1 = 257U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M63() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M62 {
public:
    static constexpr uint32_t header_for_f1 = 273U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M63 shadow_f2;

    FPGA_Friendly_M62() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr uint32_t header_for_f1 = 1633U;
    static constexpr uint32_t header_for_f2 = 1825U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M8() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr uint32_t header_for_f1 = 523U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M7() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 1041U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_start_f4 = 16779013U;
    static constexpr uint32_t header_end_f4   = 33556229U;

    FPGA_Friendly_M7 shadow_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M8 shadow_f3;
    FPGA_Friendly_M9 shadow_f4;

    FPGA_Friendly_M6() { reserve_static_fields(); }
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

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M2 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 779U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1291U;
    static constexpr uint32_t header_for_f6 = 1803U;
    static constexpr uint32_t header_for_f7 = 2081U;
    static constexpr uint32_t header_for_f8 = 2309U;
    static constexpr uint32_t header_start_f8 = 16779525U;
    static constexpr uint32_t header_end_f8   = 33556741U;
    static constexpr uint32_t header_for_f9 = 2593U;
    static constexpr uint32_t header_for_f10 = 3077U;

    FPGA_Friendly_M3 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M4 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M2() { reserve_static_fields(); }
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

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, float v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, float v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() { /* Handled automatically */ }
    inline void fill_start_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f8, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f8(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f8, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, const std::string& s) {
        uint64_t h = header_f10;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M1 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 529U;
    static constexpr uint32_t header_for_f3 = 2821U;
    static constexpr uint32_t header_start_f3 = 16780037U;
    static constexpr uint32_t header_end_f3   = 33557253U;
    static constexpr uint32_t header_for_f4 = 3083U;
    static constexpr uint32_t header_for_f5 = 3333U;
    static constexpr uint32_t header_for_f6 = 3681U;
    static constexpr uint32_t header_for_f7 = 3845U;
    static constexpr uint32_t header_for_f8 = 4101U;
    static constexpr uint32_t header_for_f9 = 4353U;
    static constexpr uint32_t header_for_f10 = 4619U;
    static constexpr uint32_t header_for_f11 = 5637U;
    static constexpr uint32_t header_start_f11 = 16782853U;
    static constexpr uint32_t header_end_f11   = 33560069U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M2 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    FPGA_Friendly_M6 shadow_f11;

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
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, uint64_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, bool v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, const std::string& s) {
        uint64_t h = header_f7;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, const std::string& s) {
        uint64_t h = header_f8;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, uint32_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() { /* Handled automatically */ }
    inline void fill_start_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f11, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f11(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f11, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M58 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M57 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;

    FPGA_Friendly_M58 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M57() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M56 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;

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
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M67 {
public:
    static constexpr uint32_t header_for_f1 = 523U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M67() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M95 {
public:
    static constexpr uint32_t header_for_f1 = 545U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M95() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M61 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_packed_start_f2 = 83887361U;
    static constexpr uint32_t header_end_f2   = 100664577U;

    uint64_t header_f1 = 0;
    std::vector<uint64_t> header_f2;

    FPGA_Friendly_M61() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_f2(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_f2; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_f2; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M55 {
public:
    static constexpr uint32_t header_for_f1 = 2315U;
    static constexpr uint32_t header_for_f2 = 2561U;
    static constexpr uint32_t header_for_f3 = 3589U;
    static constexpr uint32_t header_start_f3 = 16780805U;
    static constexpr uint32_t header_end_f3   = 33558021U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M56 shadow_f3;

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
    inline void fill_f1(Cursor& c, float v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M54 {
public:
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_for_f2 = 2053U;
    static constexpr uint32_t header_start_f2 = 16779269U;
    static constexpr uint32_t header_end_f2   = 33556485U;
    static constexpr uint32_t header_for_f3 = 2565U;
    static constexpr uint32_t header_for_f4 = 5125U;
    static constexpr uint32_t header_start_f4 = 16782341U;
    static constexpr uint32_t header_end_f4   = 33559557U;
    static constexpr uint32_t header_for_f5 = 5381U;
    static constexpr uint32_t header_for_f6 = 5893U;
    static constexpr uint32_t header_for_f7 = 6405U;
    static constexpr uint32_t header_start_f7 = 16783621U;
    static constexpr uint32_t header_end_f7   = 33560837U;
    static constexpr uint32_t header_for_f8 = 6689U;
    static constexpr uint32_t header_for_f9 = 6917U;
    static constexpr uint32_t header_start_f9 = 16784133U;
    static constexpr uint32_t header_end_f9   = 33561349U;

    std::vector<uint64_t> header_f1;
    FPGA_Friendly_M55 shadow_f2;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M59 shadow_f4;
    uint64_t header_f5 = 0;
    std::vector<uint64_t> header_f6;
    FPGA_Friendly_M61 shadow_f7;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M62 shadow_f9;

    FPGA_Friendly_M54() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
        reserve_f3();
        reserve_f4();
        reserve_f5();
        reserve_f7();
        reserve_f8();
        reserve_f9();
    }

    void reserve_f1(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1.assign(count, h);
    }
    inline void fill_f1(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f1[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, const std::string& s) {
        uint64_t h = header_f3;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f6(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6.assign(count, h);
    }
    inline void fill_f6(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f6[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() { /* Handled automatically */ }
    inline void fill_start_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f9, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f9(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f9, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M65 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M65() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M15() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_start_f2 = 16779525U;
    static constexpr uint32_t header_end_f2   = 33556741U;
    static constexpr uint32_t header_for_f3 = 3425U;
    static constexpr uint32_t header_for_f4 = 3617U;
    static constexpr uint32_t header_for_f5 = 3845U;
    static constexpr uint32_t header_for_f6 = 4363U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M15 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M14() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, bool v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, const std::string& s) {
        uint64_t h = header_f5;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, float v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M93 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M93() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M13 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 801U;

    FPGA_Friendly_M14 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M13() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M16() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr uint32_t header_for_f1 = 779U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_for_f3 = 1569U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M22() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1089U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;
    static constexpr uint32_t header_for_f5 = 2821U;
    static constexpr uint32_t header_start_f5 = 16780037U;
    static constexpr uint32_t header_end_f5   = 33557253U;
    static constexpr uint32_t header_for_f6 = 4129U;
    static constexpr uint32_t header_for_f7 = 4385U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M18 shadow_f4;
    FPGA_Friendly_M22 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M17() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, int32_t v) {
        uint64_t h = header_f2;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, int32_t v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, int32_t v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_start_f3 = 16778757U;
    static constexpr uint32_t header_end_f3   = 33555973U;
    static constexpr uint32_t header_for_f4 = 2563U;
    static constexpr uint32_t header_for_f5 = 2821U;
    static constexpr uint32_t header_start_f5 = 16780037U;
    static constexpr uint32_t header_end_f5   = 33557253U;
    static constexpr uint32_t header_for_f6 = 3169U;
    static constexpr uint32_t header_for_f7 = 3589U;
    static constexpr uint32_t header_for_f8 = 3873U;
    static constexpr uint32_t header_for_f9 = 4385U;
    static constexpr uint32_t header_for_f10 = 4611U;
    static constexpr uint32_t header_for_f11 = 4867U;
    static constexpr uint32_t header_for_f12 = 5125U;
    static constexpr uint32_t header_for_f13 = 5409U;

    FPGA_Friendly_M13 shadow_f1;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M16 shadow_f3;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M17 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    uint64_t header_f13 = 0;

    FPGA_Friendly_M12() { reserve_static_fields(); }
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

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() {
        uint64_t h = 0; uint32_t id = header_for_f2; std::memcpy(&h, &id, 4);
        header_f2 = h;
    }
    inline void fill_f2(Cursor& c, const std::string& s) {
        uint64_t h = header_f2;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, uint64_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() { /* Handled automatically */ }
    inline void fill_start_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f5, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f5(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f5, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, bool v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, const std::string& s) {
        uint64_t h = header_f7;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int32_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int32_t v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, uint64_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, uint64_t v) {
        uint64_t h = header_f11;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, const std::string& s) {
        uint64_t h = header_f12;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, int32_t v) {
        uint64_t h = header_f13;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr uint32_t header_for_f1 = 261U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M26() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr uint32_t header_for_f1 = 259U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
    static constexpr uint32_t header_for_f5 = 1569U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M25 shadow_f2;
    FPGA_Friendly_M26 shadow_f3;
    FPGA_Friendly_M27 shadow_f4;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M24() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, double v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() { /* Handled automatically */ }
    inline void fill_start_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f4(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f4, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M28 {
public:
    static constexpr uint32_t header_for_f1 = 289U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M28() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
    }

    void reserve_f1() {
        uint64_t h = 0; uint32_t id = header_for_f1; std::memcpy(&h, &id, 4);
        header_f1 = h;
    }
    inline void fill_f1(Cursor& c, int32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M94 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M92 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1057U;

    FPGA_Friendly_M93 shadow_f1;
    FPGA_Friendly_M94 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M92() { reserve_static_fields(); }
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

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, int32_t v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1825U;
    static constexpr uint32_t header_for_f6 = 2309U;
    static constexpr uint32_t header_start_f6 = 16779525U;
    static constexpr uint32_t header_end_f6   = 33556741U;
    static constexpr uint32_t header_for_f7 = 2565U;
    static constexpr uint32_t header_start_f7 = 16779781U;
    static constexpr uint32_t header_end_f7   = 33556997U;
    static constexpr uint32_t header_for_f8 = 3377U;
    static constexpr uint32_t header_for_f9 = 3595U;
    static constexpr uint32_t header_for_f10 = 3873U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M24 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M28 shadow_f6;
    FPGA_Friendly_M29 shadow_f7;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

    FPGA_Friendly_M23() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, int32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, float v) {
        uint64_t h = header_f4;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, int64_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, float v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int32_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M64 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2565U;
    static constexpr uint32_t header_start_f6 = 16779781U;
    static constexpr uint32_t header_end_f6   = 33556997U;
    static constexpr uint32_t header_for_f7 = 2821U;
    static constexpr uint32_t header_start_f7 = 16780037U;
    static constexpr uint32_t header_end_f7   = 33557253U;
    static constexpr uint32_t header_for_f8 = 3089U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M65 shadow_f2;
    FPGA_Friendly_M66 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M67 shadow_f6;
    FPGA_Friendly_M68 shadow_f7;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M64() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f2() { /* Handled automatically */ }
    inline void fill_start_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f2(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f2, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() { /* Handled automatically */ }
    inline void fill_start_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f3(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f3, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, const std::string& s) {
        uint64_t h = header_f4;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, int32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f6() { /* Handled automatically */ }
    inline void fill_start_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f6, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f6(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f6, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() { /* Handled automatically */ }
    inline void fill_start_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f7(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f7, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, uint64_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};

// --- Auto-generated Data Setters ---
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

inline void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M2(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_start_f11(c);
    run_fill_M6(c, wrapper.shadow_f11, raw.f11);
    wrapper.fill_end_f11(c);
}

inline void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M3(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M4(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M5(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M7(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M8(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M9(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M10(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M11(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M13(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M16(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M17(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_f13(c, raw.f13);
}

inline void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M14(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M15(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M18(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_start_f5(c);
    run_fill_M22(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M19(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M20(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M21(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M24(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M28(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_start_f7(c);
    run_fill_M29(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M25(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M26(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M27(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
}

inline void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M30(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M33(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M31(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M32(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
}

inline void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M33(Cursor& c, FPGA_Friendly_M33& wrapper, const RawData_M33& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M34(Cursor& c, FPGA_Friendly_M34& wrapper, const RawData_M34& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M35(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M36(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_start_f11(c);
    run_fill_M37(c, wrapper.shadow_f11, raw.f11);
    wrapper.fill_end_f11(c);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_f13(c, raw.f13);
    wrapper.fill_start_f14(c);
    run_fill_M42(c, wrapper.shadow_f14, raw.f14);
    wrapper.fill_end_f14(c);
}

inline void run_fill_M35(Cursor& c, FPGA_Friendly_M35& wrapper, const RawData_M35& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M36(Cursor& c, FPGA_Friendly_M36& wrapper, const RawData_M36& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M37(Cursor& c, FPGA_Friendly_M37& wrapper, const RawData_M37& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M38(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M38(Cursor& c, FPGA_Friendly_M38& wrapper, const RawData_M38& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M39(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M39(Cursor& c, FPGA_Friendly_M39& wrapper, const RawData_M39& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M40(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M40(Cursor& c, FPGA_Friendly_M40& wrapper, const RawData_M40& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M41(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M41(Cursor& c, FPGA_Friendly_M41& wrapper, const RawData_M41& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    for(size_t i = 0; i < raw.f8.size(); ++i) wrapper.fill_f8(c, raw.f8[i], i);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M42(Cursor& c, FPGA_Friendly_M42& wrapper, const RawData_M42& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M43(Cursor& c, FPGA_Friendly_M43& wrapper, const RawData_M43& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M44(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_start_f12(c);
    run_fill_M48(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
}

inline void run_fill_M44(Cursor& c, FPGA_Friendly_M44& wrapper, const RawData_M44& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M45(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M46(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M47(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
}

inline void run_fill_M45(Cursor& c, FPGA_Friendly_M45& wrapper, const RawData_M45& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M46(Cursor& c, FPGA_Friendly_M46& wrapper, const RawData_M46& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_packed_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M47(Cursor& c, FPGA_Friendly_M47& wrapper, const RawData_M47& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M48(Cursor& c, FPGA_Friendly_M48& wrapper, const RawData_M48& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M49(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M50(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
}

inline void run_fill_M49(Cursor& c, FPGA_Friendly_M49& wrapper, const RawData_M49& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M50(Cursor& c, FPGA_Friendly_M50& wrapper, const RawData_M50& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M51(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M51(Cursor& c, FPGA_Friendly_M51& wrapper, const RawData_M51& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M52(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    for(size_t i = 0; i < raw.f11.size(); ++i) wrapper.fill_f11(c, raw.f11[i], i);
}

inline void run_fill_M52(Cursor& c, FPGA_Friendly_M52& wrapper, const RawData_M52& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M53(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
}

inline void run_fill_M53(Cursor& c, FPGA_Friendly_M53& wrapper, const RawData_M53& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M54(Cursor& c, FPGA_Friendly_M54& wrapper, const RawData_M54& raw) {
    for(size_t i = 0; i < raw.f1.size(); ++i) wrapper.fill_f1(c, raw.f1[i], i);
    wrapper.fill_start_f2(c);
    run_fill_M55(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M59(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    for(size_t i = 0; i < raw.f6.size(); ++i) wrapper.fill_f6(c, raw.f6[i], i);
    wrapper.fill_start_f7(c);
    run_fill_M61(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M62(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
}

inline void run_fill_M55(Cursor& c, FPGA_Friendly_M55& wrapper, const RawData_M55& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M56(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M56(Cursor& c, FPGA_Friendly_M56& wrapper, const RawData_M56& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M57(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M57(Cursor& c, FPGA_Friendly_M57& wrapper, const RawData_M57& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M58(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M58(Cursor& c, FPGA_Friendly_M58& wrapper, const RawData_M58& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M59(Cursor& c, FPGA_Friendly_M59& wrapper, const RawData_M59& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M60(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M60(Cursor& c, FPGA_Friendly_M60& wrapper, const RawData_M60& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M61(Cursor& c, FPGA_Friendly_M61& wrapper, const RawData_M61& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_packed_f2(c, raw.f2);
}

inline void run_fill_M62(Cursor& c, FPGA_Friendly_M62& wrapper, const RawData_M62& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M63(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M63(Cursor& c, FPGA_Friendly_M63& wrapper, const RawData_M63& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M64(Cursor& c, FPGA_Friendly_M64& wrapper, const RawData_M64& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M65(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M66(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M67(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_start_f7(c);
    run_fill_M68(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M65(Cursor& c, FPGA_Friendly_M65& wrapper, const RawData_M65& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M66(Cursor& c, FPGA_Friendly_M66& wrapper, const RawData_M66& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M67(Cursor& c, FPGA_Friendly_M67& wrapper, const RawData_M67& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M68(Cursor& c, FPGA_Friendly_M68& wrapper, const RawData_M68& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M69(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M69(Cursor& c, FPGA_Friendly_M69& wrapper, const RawData_M69& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M70(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M70(Cursor& c, FPGA_Friendly_M70& wrapper, const RawData_M70& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M71(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M71(Cursor& c, FPGA_Friendly_M71& wrapper, const RawData_M71& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_packed_f2(c, raw.f2);
}

inline void run_fill_M72(Cursor& c, FPGA_Friendly_M72& wrapper, const RawData_M72& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M73(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M76(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_start_f4(c);
    run_fill_M77(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M78(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M73(Cursor& c, FPGA_Friendly_M73& wrapper, const RawData_M73& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M74(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M75(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M74(Cursor& c, FPGA_Friendly_M74& wrapper, const RawData_M74& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M75(Cursor& c, FPGA_Friendly_M75& wrapper, const RawData_M75& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M76(Cursor& c, FPGA_Friendly_M76& wrapper, const RawData_M76& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M77(Cursor& c, FPGA_Friendly_M77& wrapper, const RawData_M77& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M78(Cursor& c, FPGA_Friendly_M78& wrapper, const RawData_M78& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M79(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M79(Cursor& c, FPGA_Friendly_M79& wrapper, const RawData_M79& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M80(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M80(Cursor& c, FPGA_Friendly_M80& wrapper, const RawData_M80& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M81(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M81(Cursor& c, FPGA_Friendly_M81& wrapper, const RawData_M81& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M82(Cursor& c, FPGA_Friendly_M82& wrapper, const RawData_M82& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M83(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M84(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_start_f7(c);
    run_fill_M88(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_start_f8(c);
    run_fill_M90(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M83(Cursor& c, FPGA_Friendly_M83& wrapper, const RawData_M83& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M84(Cursor& c, FPGA_Friendly_M84& wrapper, const RawData_M84& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M85(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M85(Cursor& c, FPGA_Friendly_M85& wrapper, const RawData_M85& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M86(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M86(Cursor& c, FPGA_Friendly_M86& wrapper, const RawData_M86& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M87(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M87(Cursor& c, FPGA_Friendly_M87& wrapper, const RawData_M87& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M88(Cursor& c, FPGA_Friendly_M88& wrapper, const RawData_M88& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M89(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M89(Cursor& c, FPGA_Friendly_M89& wrapper, const RawData_M89& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M90(Cursor& c, FPGA_Friendly_M90& wrapper, const RawData_M90& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M91(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_packed_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M91(Cursor& c, FPGA_Friendly_M91& wrapper, const RawData_M91& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M92(Cursor& c, FPGA_Friendly_M92& wrapper, const RawData_M92& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M93(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M94(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M93(Cursor& c, FPGA_Friendly_M93& wrapper, const RawData_M93& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M94(Cursor& c, FPGA_Friendly_M94& wrapper, const RawData_M94& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M95(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M95(Cursor& c, FPGA_Friendly_M95& wrapper, const RawData_M95& raw) {
    wrapper.fill_f1(c, raw.f1);
}

