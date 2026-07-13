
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

class FPGA_Friendly_M8 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 609U;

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
};
class FPGA_Friendly_M7 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M8 shadow_f3;

    FPGA_Friendly_M7() { reserve_static_fields(); }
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
class FPGA_Friendly_M10 {
public:
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M10() { reserve_static_fields(); }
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
class FPGA_Friendly_M4 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 529U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M4() { reserve_static_fields(); }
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
    static constexpr uint32_t header_for_f1 = 1329U;
    static constexpr uint32_t header_for_f2 = 1569U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M27() { reserve_static_fields(); }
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
class FPGA_Friendly_M20 {
public:
    static constexpr uint32_t header_for_f1 = 817U;
    static constexpr uint32_t header_for_f2 = 1283U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M20() { reserve_static_fields(); }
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
class FPGA_Friendly_M2 {
public:
    static constexpr uint32_t header_for_f1 = 801U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1283U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2053U;
    static constexpr uint32_t header_for_f7 = 2821U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M2() { reserve_static_fields(); }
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
    inline void fill_f3(Cursor& c, uint64_t v) {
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
};
class FPGA_Friendly_M29 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 801U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M29() { reserve_static_fields(); }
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
class FPGA_Friendly_M28 {
public:
    static constexpr uint32_t header_for_f1 = 515U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M28() { reserve_static_fields(); }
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
class FPGA_Friendly_M30 {
public:
    static constexpr uint32_t header_for_f1 = 1073U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M30() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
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
};
class FPGA_Friendly_M26 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1283U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1841U;
    static constexpr uint32_t header_for_f5 = 2821U;
    static constexpr uint32_t header_start_f5 = 16780037U;
    static constexpr uint32_t header_end_f5   = 33557253U;
    static constexpr uint32_t header_for_f6 = 3077U;
    static constexpr uint32_t header_for_f7 = 3333U;
    static constexpr uint32_t header_start_f7 = 16780549U;
    static constexpr uint32_t header_end_f7   = 33557765U;
    static constexpr uint32_t header_for_f8 = 3681U;
    static constexpr uint32_t header_for_f9 = 3845U;
    static constexpr uint32_t header_start_f9 = 16781061U;
    static constexpr uint32_t header_end_f9   = 33558277U;
    static constexpr uint32_t header_for_f10 = 4129U;
    static constexpr uint32_t header_for_f11 = 4401U;
    static constexpr uint32_t header_for_f12 = 4611U;
    static constexpr uint32_t header_for_f13 = 4869U;
    static constexpr uint32_t header_start_f13 = 16782085U;
    static constexpr uint32_t header_end_f13   = 33559301U;
    static constexpr uint32_t header_for_f14 = 5153U;
    static constexpr uint32_t header_packed_start_f14 = 83891233U;
    static constexpr uint32_t header_end_f14   = 100668449U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M27 shadow_f5;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M28 shadow_f7;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M29 shadow_f9;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    FPGA_Friendly_M30 shadow_f13;
    std::vector<uint64_t> header_f14;

    FPGA_Friendly_M26() { reserve_static_fields(); }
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
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, bool v) {
        uint64_t h = header_f8;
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
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int64_t v) {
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
    inline void fill_f12(Cursor& c, double v) {
        uint64_t h = header_f12;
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
    void reserve_f13() { /* Handled automatically */ }
    inline void fill_start_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f13, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f13(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f13, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f14(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_f14(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_f14; std::memcpy(&h, &id, 4);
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
        uint64_t end_h = 0; uint32_t end_id = header_end_f14; std::memcpy(&end_h, &end_id, 4);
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
class FPGA_Friendly_M6 {
public:
    static constexpr uint32_t header_for_f1 = 609U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 2609U;
    static constexpr uint32_t header_for_f4 = 3105U;
    static constexpr uint32_t header_for_f5 = 3345U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M6() { reserve_static_fields(); }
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
    inline void fill_f5(Cursor& c, uint64_t v) {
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
};
class FPGA_Friendly_M5 {
public:
    static constexpr uint32_t header_for_f1 = 1313U;
    static constexpr uint32_t header_packed_start_f1 = 83887393U;
    static constexpr uint32_t header_end_f1   = 100664609U;
    static constexpr uint32_t header_for_f2 = 1569U;

    std::vector<uint64_t> header_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M5() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f2();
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
class FPGA_Friendly_M9 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_packed_start_f3 = 83887137U;
    static constexpr uint32_t header_end_f3   = 100664353U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 2337U;
    static constexpr uint32_t header_for_f6 = 2609U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    FPGA_Friendly_M10 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M9() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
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
};
class FPGA_Friendly_M13 {
public:
    static constexpr uint32_t header_for_f1 = 529U;
    static constexpr uint32_t header_for_f2 = 1553U;
    static constexpr uint32_t header_for_f3 = 2053U;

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
class FPGA_Friendly_M21 {
public:
    static constexpr uint32_t header_for_f1 = 801U;
    static constexpr uint32_t header_for_f2 = 1121U;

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
};
class FPGA_Friendly_M12 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1377U;
    static constexpr uint32_t header_for_f3 = 2305U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M12() { reserve_static_fields(); }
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
};
class FPGA_Friendly_M15 {
public:
    static constexpr uint32_t header_for_f1 = 529U;
    static constexpr uint32_t header_packed_start_f1 = 83886609U;
    static constexpr uint32_t header_end_f1   = 100663825U;

    std::vector<uint64_t> header_f1;

    FPGA_Friendly_M15() { reserve_static_fields(); }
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
};
class FPGA_Friendly_M16 {
public:
    static constexpr uint32_t header_for_f1 = 1569U;
    static constexpr uint32_t header_for_f2 = 1795U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M16() { reserve_static_fields(); }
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
class FPGA_Friendly_M3 {
public:
    static constexpr uint32_t header_for_f1 = 515U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1793U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_for_f5 = 2309U;
    static constexpr uint32_t header_for_f6 = 2821U;
    static constexpr uint32_t header_start_f6 = 16780037U;
    static constexpr uint32_t header_end_f6   = 33557253U;
    static constexpr uint32_t header_for_f7 = 3333U;
    static constexpr uint32_t header_for_f8 = 3585U;
    static constexpr uint32_t header_for_f9 = 4385U;
    static constexpr uint32_t header_for_f10 = 4641U;
    static constexpr uint32_t header_for_f11 = 5125U;
    static constexpr uint32_t header_start_f11 = 16782341U;
    static constexpr uint32_t header_end_f11   = 33559557U;
    static constexpr uint32_t header_for_f12 = 5681U;
    static constexpr uint32_t header_for_f13 = 7171U;
    static constexpr uint32_t header_for_f14 = 7685U;
    static constexpr uint32_t header_start_f14 = 16784901U;
    static constexpr uint32_t header_end_f14   = 33562117U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M4 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    FPGA_Friendly_M5 shadow_f11;
    uint64_t header_f12 = 0;
    uint64_t header_f13 = 0;
    FPGA_Friendly_M6 shadow_f14;

    FPGA_Friendly_M3() { reserve_static_fields(); }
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
    inline void fill_f12(Cursor& c, int64_t v) {
        uint64_t h = header_f12;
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
class FPGA_Friendly_M1 {
public:
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_for_f2 = 1377U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_for_f4 = 1889U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_for_f6 = 2337U;
    static constexpr uint32_t header_for_f7 = 2821U;
    static constexpr uint32_t header_start_f7 = 16780037U;
    static constexpr uint32_t header_end_f7   = 33557253U;
    static constexpr uint32_t header_for_f8 = 3105U;
    static constexpr uint32_t header_for_f9 = 3329U;
    static constexpr uint32_t header_for_f10 = 4101U;
    static constexpr uint32_t header_for_f11 = 4657U;
    static constexpr uint32_t header_for_f12 = 5893U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M2 shadow_f7;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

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
    inline void fill_f4(Cursor& c, bool v) {
        uint64_t h = header_f4;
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
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, int64_t v) {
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
};
class FPGA_Friendly_M24 {
public:
    static constexpr uint32_t header_for_f1 = 259U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M24() { reserve_static_fields(); }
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
class FPGA_Friendly_M23 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1297U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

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
    inline void fill_f3(Cursor& c, uint64_t v) {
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
class FPGA_Friendly_M22 {
public:
    static constexpr uint32_t header_for_f1 = 801U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1329U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_start_f4 = 16779269U;
    static constexpr uint32_t header_end_f4   = 33556485U;
    static constexpr uint32_t header_for_f5 = 2565U;
    static constexpr uint32_t header_for_f6 = 2833U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_start_f7 = 16780293U;
    static constexpr uint32_t header_end_f7   = 33557509U;
    static constexpr uint32_t header_for_f8 = 4869U;
    static constexpr uint32_t header_start_f8 = 16782085U;
    static constexpr uint32_t header_end_f8   = 33559301U;
    static constexpr uint32_t header_for_f9 = 5153U;
    static constexpr uint32_t header_for_f10 = 5409U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    FPGA_Friendly_M23 shadow_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M24 shadow_f7;
    FPGA_Friendly_M25 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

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
    inline void fill_f6(Cursor& c, uint64_t v) {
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
};
class FPGA_Friendly_M19 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1585U;
    static constexpr uint32_t header_for_f4 = 1841U;
    static constexpr uint32_t header_for_f5 = 2065U;
    static constexpr uint32_t header_for_f6 = 2353U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_for_f8 = 3333U;
    static constexpr uint32_t header_start_f8 = 16780549U;
    static constexpr uint32_t header_end_f8   = 33557765U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M20 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M21 shadow_f8;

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
    inline void fill_f5(Cursor& c, uint64_t v) {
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
};
class FPGA_Friendly_M11 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 771U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_for_f5 = 3329U;
    static constexpr uint32_t header_for_f6 = 3589U;
    static constexpr uint32_t header_for_f7 = 3841U;
    static constexpr uint32_t header_for_f8 = 4129U;
    static constexpr uint32_t header_for_f9 = 4897U;
    static constexpr uint32_t header_for_f10 = 5125U;
    static constexpr uint32_t header_start_f10 = 16782341U;
    static constexpr uint32_t header_end_f10   = 33559557U;
    static constexpr uint32_t header_for_f11 = 5393U;
    static constexpr uint32_t header_for_f12 = 6149U;
    static constexpr uint32_t header_start_f12 = 16783365U;
    static constexpr uint32_t header_end_f12   = 33560581U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    FPGA_Friendly_M12 shadow_f10;
    uint64_t header_f11 = 0;
    FPGA_Friendly_M13 shadow_f12;

    FPGA_Friendly_M11() { reserve_static_fields(); }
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
class FPGA_Friendly_M18 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_for_f5 = 1329U;
    static constexpr uint32_t header_for_f6 = 1569U;
    static constexpr uint32_t header_for_f7 = 1825U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M18() { reserve_static_fields(); }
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
class FPGA_Friendly_M17 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_packed_start_f2 = 83887137U;
    static constexpr uint32_t header_end_f2   = 100664353U;
    static constexpr uint32_t header_for_f3 = 1585U;
    static constexpr uint32_t header_for_f4 = 1795U;
    static constexpr uint32_t header_for_f5 = 2565U;
    static constexpr uint32_t header_for_f6 = 2865U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_for_f8 = 3617U;
    static constexpr uint32_t header_packed_start_f8 = 83889697U;
    static constexpr uint32_t header_end_f8   = 100666913U;
    static constexpr uint32_t header_for_f9 = 4145U;
    static constexpr uint32_t header_for_f10 = 4357U;
    static constexpr uint32_t header_for_f11 = 4641U;
    static constexpr uint32_t header_for_f12 = 5125U;

    FPGA_Friendly_M18 shadow_f1;
    std::vector<uint64_t> header_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    std::vector<uint64_t> header_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

    FPGA_Friendly_M17() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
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
    void reserve_f4() {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4 = h;
    }
    inline void fill_f4(Cursor& c, double v) {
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
    void reserve_f8(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_f8(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_f8; std::memcpy(&h, &id, 4);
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
        uint64_t end_h = 0; uint32_t end_id = header_end_f8; std::memcpy(&end_h, &end_id, 4);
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
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, int64_t v) {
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
};
class FPGA_Friendly_M14 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_packed_start_f2 = 83886625U;
    static constexpr uint32_t header_end_f2   = 100663841U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_for_f5 = 1841U;

    FPGA_Friendly_M15 shadow_f1;
    std::vector<uint64_t> header_f2;
    FPGA_Friendly_M16 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M14() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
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

inline void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M2(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M4(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_start_f11(c);
    run_fill_M5(c, wrapper.shadow_f11, raw.f11);
    wrapper.fill_end_f11(c);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_f13(c, raw.f13);
    wrapper.fill_start_f14(c);
    run_fill_M6(c, wrapper.shadow_f14, raw.f14);
    wrapper.fill_end_f14(c);
}

inline void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M8(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_packed_f3(c, raw.f3);
    wrapper.fill_start_f4(c);
    run_fill_M10(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_start_f10(c);
    run_fill_M12(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_start_f12(c);
    run_fill_M13(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
}

inline void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M15(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_packed_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M16(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_packed_f1(c, raw.f1);
}

inline void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M18(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_packed_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_packed_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M20(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M21(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
}

inline void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_f1(c, raw.f1);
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
    wrapper.fill_start_f4(c);
    run_fill_M23(c, wrapper.shadow_f4, raw.f4);
    wrapper.fill_end_f4(c);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M24(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_start_f8(c);
    run_fill_M25(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M27(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M28(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M29(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_start_f13(c);
    run_fill_M30(c, wrapper.shadow_f13, raw.f13);
    wrapper.fill_end_f13(c);
    wrapper.fill_packed_f14(c, raw.f14);
}

inline void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_f1(c, raw.f1);
}

