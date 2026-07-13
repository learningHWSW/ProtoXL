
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

class FPGA_Friendly_M2 {
public:
    static constexpr uint32_t header_for_f1 = 817U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1329U;
    static constexpr uint32_t header_for_f4 = 1585U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2565U;
    static constexpr uint32_t header_for_f7 = 2821U;
    static constexpr uint32_t header_for_f8 = 3121U;
    static constexpr uint32_t header_for_f9 = 3333U;
    static constexpr uint32_t header_for_f10 = 3633U;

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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int64_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_for_f4 = 1633U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M7() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr uint32_t header_for_f1 = 305U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M3() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1285U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M9() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f4();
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3.assign(count, h);
    }
    inline void fill_f3(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f3[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    static constexpr uint32_t header_for_f3 = 1889U;
    static constexpr uint32_t header_for_f4 = 2833U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M9 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M8() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr uint32_t header_for_f1 = 305U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M6() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr uint32_t header_for_f1 = 259U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M5() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1585U;

    FPGA_Friendly_M5 shadow_f1;
    FPGA_Friendly_M6 shadow_f2;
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

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M1 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1073U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 1539U;
    static constexpr uint32_t header_for_f6 = 2309U;
    static constexpr uint32_t header_start_f6 = 16779525U;
    static constexpr uint32_t header_end_f6   = 33556741U;
    static constexpr uint32_t header_for_f7 = 3889U;
    static constexpr uint32_t header_for_f8 = 4099U;
    static constexpr uint32_t header_for_f9 = 4363U;
    static constexpr uint32_t header_for_f10 = 4705U;
    static constexpr uint32_t header_for_f11 = 4867U;
    static constexpr uint32_t header_for_f12 = 5121U;
    static constexpr uint32_t header_for_f13 = 5381U;
    static constexpr uint32_t header_start_f13 = 16782597U;
    static constexpr uint32_t header_end_f13   = 33559813U;
    static constexpr uint32_t header_for_f14 = 5649U;
    static constexpr uint32_t header_for_f15 = 5891U;
    static constexpr uint32_t header_for_f16 = 6149U;
    static constexpr uint32_t header_start_f16 = 16783365U;
    static constexpr uint32_t header_end_f16   = 33560581U;
    static constexpr uint32_t header_for_f17 = 6405U;
    static constexpr uint32_t header_start_f17 = 16783621U;
    static constexpr uint32_t header_end_f17   = 33560837U;

    FPGA_Friendly_M2 shadow_f1;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M3 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    FPGA_Friendly_M4 shadow_f13;
    uint64_t header_f14 = 0;
    uint64_t header_f15 = 0;
    FPGA_Friendly_M7 shadow_f16;
    FPGA_Friendly_M8 shadow_f17;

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
        reserve_f15();
        reserve_f16();
        reserve_f17();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f9() {
        uint64_t h = 0; uint32_t id = header_for_f9; std::memcpy(&h, &id, 4);
        header_f9 = h;
    }
    inline void fill_f9(Cursor& c, uint32_t v) {
        uint64_t h = header_f9;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, bool v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f14() {
        uint64_t h = 0; uint32_t id = header_for_f14; std::memcpy(&h, &id, 4);
        header_f14 = h;
    }
    inline void fill_f14(Cursor& c, uint64_t v) {
        uint64_t h = header_f14;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f15() {
        uint64_t h = 0; uint32_t id = header_for_f15; std::memcpy(&h, &id, 4);
        header_f15 = h;
    }
    inline void fill_f15(Cursor& c, double v) {
        uint64_t h = header_f15;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f16() { /* Handled automatically */ }
    inline void fill_start_f16(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f16, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f16(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f16, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f17() { /* Handled automatically */ }
    inline void fill_start_f17(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f17, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    inline void fill_end_f17(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_end_f17, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M39 {
public:
    static constexpr uint32_t header_for_f1 = 259U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1329U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M39() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, double v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 817U;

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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_for_f5 = 1541U;
    static constexpr uint32_t header_for_f6 = 1809U;
    static constexpr uint32_t header_for_f7 = 2051U;
    static constexpr uint32_t header_for_f8 = 2609U;
    static constexpr uint32_t header_for_f9 = 2821U;
    static constexpr uint32_t header_for_f10 = 3331U;
    static constexpr uint32_t header_for_f11 = 3633U;
    static constexpr uint32_t header_for_f12 = 3857U;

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
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

    FPGA_Friendly_M24() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, uint64_t v) {
        uint64_t h = header_f12;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M24 shadow_f2;

    FPGA_Friendly_M23() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M43 {
public:
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_for_f2 = 2053U;
    static constexpr uint32_t header_for_f3 = 2353U;
    static constexpr uint32_t header_for_f4 = 2821U;
    static constexpr uint32_t header_for_f5 = 3377U;
    static constexpr uint32_t header_for_f6 = 3587U;
    static constexpr uint32_t header_for_f7 = 3843U;
    static constexpr uint32_t header_for_f8 = 4101U;
    static constexpr uint32_t header_for_f9 = 4913U;
    static constexpr uint32_t header_for_f10 = 5169U;
    static constexpr uint32_t header_for_f11 = 5637U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    std::vector<uint64_t> header_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;

    FPGA_Friendly_M43() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4.assign(count, h);
    }
    inline void fill_f4(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f4[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int64_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, const std::string& s) {
        uint64_t h = header_f11;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M53 {
public:
    static constexpr uint32_t header_for_f1 = 273U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M53() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M54 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 529U;
    static constexpr uint32_t header_for_f3 = 771U;
    static constexpr uint32_t header_for_f4 = 1073U;
    static constexpr uint32_t header_for_f5 = 1329U;
    static constexpr uint32_t header_for_f6 = 1797U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M54() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M57 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 1803U;
    static constexpr uint32_t header_for_f3 = 2053U;
    static constexpr uint32_t header_for_f4 = 2609U;
    static constexpr uint32_t header_for_f5 = 3121U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M57() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M56 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 1035U;

    FPGA_Friendly_M57 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M56() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M55 {
public:
    static constexpr uint32_t header_for_f1 = 259U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M55() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M52 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1585U;
    static constexpr uint32_t header_for_f6 = 1841U;
    static constexpr uint32_t header_for_f7 = 2065U;
    static constexpr uint32_t header_for_f8 = 4101U;
    static constexpr uint32_t header_start_f8 = 16781317U;
    static constexpr uint32_t header_end_f8   = 33558533U;
    static constexpr uint32_t header_for_f9 = 4357U;
    static constexpr uint32_t header_start_f9 = 16781573U;
    static constexpr uint32_t header_end_f9   = 33558789U;
    static constexpr uint32_t header_for_f10 = 4869U;
    static constexpr uint32_t header_for_f11 = 6449U;
    static constexpr uint32_t header_for_f12 = 6661U;
    static constexpr uint32_t header_start_f12 = 16783877U;
    static constexpr uint32_t header_end_f12   = 33561093U;
    static constexpr uint32_t header_for_f13 = 6917U;
    static constexpr uint32_t header_start_f13 = 16784133U;
    static constexpr uint32_t header_end_f13   = 33561349U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M53 shadow_f8;
    FPGA_Friendly_M54 shadow_f9;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    FPGA_Friendly_M55 shadow_f12;
    FPGA_Friendly_M56 shadow_f13;

    FPGA_Friendly_M52() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M33 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 771U;
    static constexpr uint32_t header_for_f3 = 1027U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 1797U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M33() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 785U;

    FPGA_Friendly_M33 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M32() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_for_f5 = 2609U;
    static constexpr uint32_t header_for_f6 = 3589U;
    static constexpr uint32_t header_for_f7 = 3889U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    std::vector<uint64_t> header_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M16() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f3(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3.assign(count, h);
    }
    inline void fill_f3(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f3[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr uint32_t header_for_f1 = 561U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M19() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr uint32_t header_for_f1 = 261U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M18() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1841U;

    FPGA_Friendly_M18 shadow_f1;
    FPGA_Friendly_M19 shadow_f2;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M17() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_for_f4 = 1377U;
    static constexpr uint32_t header_for_f5 = 1541U;
    static constexpr uint32_t header_for_f6 = 2097U;
    static constexpr uint32_t header_for_f7 = 2657U;
    static constexpr uint32_t header_for_f8 = 3077U;
    static constexpr uint32_t header_for_f9 = 4101U;
    static constexpr uint32_t header_start_f9 = 16781317U;
    static constexpr uint32_t header_end_f9   = 33558533U;
    static constexpr uint32_t header_for_f10 = 5125U;
    static constexpr uint32_t header_start_f10 = 16782341U;
    static constexpr uint32_t header_end_f10   = 33559557U;
    static constexpr uint32_t header_for_f11 = 5637U;
    static constexpr uint32_t header_for_f12 = 5893U;
    static constexpr uint32_t header_start_f12 = 16783109U;
    static constexpr uint32_t header_end_f12   = 33560325U;
    static constexpr uint32_t header_for_f13 = 6241U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M16 shadow_f9;
    FPGA_Friendly_M17 shadow_f10;
    uint64_t header_f11 = 0;
    FPGA_Friendly_M20 shadow_f12;
    uint64_t header_f13 = 0;

    FPGA_Friendly_M15() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, bool v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, const std::string& s) {
        uint64_t h = header_f11;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, bool v) {
        uint64_t h = header_f13;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M34 {
public:
    static constexpr uint32_t header_for_f1 = 771U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M34() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M46 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 817U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;

    FPGA_Friendly_M46() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr uint32_t header_for_f1 = 261U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M27() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 817U;
    static constexpr uint32_t header_for_f3 = 2593U;
    static constexpr uint32_t header_for_f4 = 3331U;
    static constexpr uint32_t header_for_f5 = 3633U;
    static constexpr uint32_t header_for_f6 = 3873U;
    static constexpr uint32_t header_for_f7 = 4145U;
    static constexpr uint32_t header_for_f8 = 4357U;
    static constexpr uint32_t header_for_f9 = 5125U;
    static constexpr uint32_t header_for_f10 = 5381U;
    static constexpr uint32_t header_for_f11 = 5681U;
    static constexpr uint32_t header_for_f12 = 6149U;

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
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;

    FPGA_Friendly_M22() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M38 {
public:
    static constexpr uint32_t header_for_f1 = 609U;
    static constexpr uint32_t header_for_f2 = 817U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M38() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M37 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M38 shadow_f2;
    FPGA_Friendly_M39 shadow_f3;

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
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M40 {
public:
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_for_f4 = 1547U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2305U;
    static constexpr uint32_t header_for_f7 = 2609U;
    static constexpr uint32_t header_for_f8 = 2865U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M40() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5() {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5 = h;
    }
    inline void fill_f5(Cursor& c, uint32_t v) {
        uint64_t h = header_f5;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M41 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1585U;
    static constexpr uint32_t header_for_f4 = 2053U;
    static constexpr uint32_t header_for_f5 = 2401U;
    static constexpr uint32_t header_for_f6 = 3105U;
    static constexpr uint32_t header_for_f7 = 4101U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;

    FPGA_Friendly_M41() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M36 {
public:
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_for_f4 = 1569U;
    static constexpr uint32_t header_for_f5 = 2865U;
    static constexpr uint32_t header_for_f6 = 3169U;
    static constexpr uint32_t header_for_f7 = 3377U;
    static constexpr uint32_t header_for_f8 = 3589U;
    static constexpr uint32_t header_start_f8 = 16780805U;
    static constexpr uint32_t header_end_f8   = 33558021U;
    static constexpr uint32_t header_for_f9 = 3843U;
    static constexpr uint32_t header_for_f10 = 4193U;
    static constexpr uint32_t header_for_f11 = 4867U;
    static constexpr uint32_t header_for_f12 = 5169U;
    static constexpr uint32_t header_for_f13 = 5893U;
    static constexpr uint32_t header_start_f13 = 16783109U;
    static constexpr uint32_t header_end_f13   = 33560325U;
    static constexpr uint32_t header_for_f14 = 6193U;
    static constexpr uint32_t header_for_f15 = 6417U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M37 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    FPGA_Friendly_M40 shadow_f8;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    FPGA_Friendly_M41 shadow_f13;
    uint64_t header_f14 = 0;
    uint64_t header_f15 = 0;

    FPGA_Friendly_M36() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, bool v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, double v) {
        uint64_t h = header_f11;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f14() {
        uint64_t h = 0; uint32_t id = header_for_f14; std::memcpy(&h, &id, 4);
        header_f14 = h;
    }
    inline void fill_f14(Cursor& c, int64_t v) {
        uint64_t h = header_f14;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f15() {
        uint64_t h = 0; uint32_t id = header_for_f15; std::memcpy(&h, &id, 4);
        header_f15 = h;
    }
    inline void fill_f15(Cursor& c, uint64_t v) {
        uint64_t h = header_f15;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M47 {
public:
    static constexpr uint32_t header_for_f1 = 561U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M47() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr uint32_t header_for_f1 = 259U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M27 shadow_f3;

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
    inline void fill_f1(Cursor& c, uint64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M51 {
public:
    static constexpr uint32_t header_for_f1 = 261U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M51() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M50 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 771U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1585U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2097U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    FPGA_Friendly_M51 shadow_f3;
    uint64_t header_f4 = 0;
    std::vector<uint64_t> header_f5;
    uint64_t header_f6 = 0;

    FPGA_Friendly_M50() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f5(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f5; std::memcpy(&h, &id, 4);
        header_f5.assign(count, h);
    }
    inline void fill_f5(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f5[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M49 {
public:
    static constexpr uint32_t header_for_f1 = 2563U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M49() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M48 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 1027U;
    static constexpr uint32_t header_for_f3 = 1329U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_for_f5 = 2309U;
    static constexpr uint32_t header_start_f5 = 16779525U;
    static constexpr uint32_t header_end_f5   = 33556741U;
    static constexpr uint32_t header_for_f6 = 2565U;
    static constexpr uint32_t header_start_f6 = 16779781U;
    static constexpr uint32_t header_end_f6   = 33556997U;
    static constexpr uint32_t header_for_f7 = 3845U;
    static constexpr uint32_t header_for_f8 = 4099U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M49 shadow_f5;
    FPGA_Friendly_M50 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M35 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_for_f5 = 1285U;
    static constexpr uint32_t header_for_f6 = 1541U;
    static constexpr uint32_t header_for_f7 = 1797U;
    static constexpr uint32_t header_for_f8 = 2053U;
    static constexpr uint32_t header_for_f9 = 2565U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    std::vector<uint64_t> header_f4;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M35() { reserve_static_fields(); }
    void reserve_static_fields() {
        reserve_f1();
        reserve_f2();
        reserve_f3();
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
    inline void fill_f1(Cursor& c, const std::string& s) {
        uint64_t h = header_f1;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f4(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f4; std::memcpy(&h, &id, 4);
        header_f4.assign(count, h);
    }
    inline void fill_f4(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f4[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr uint32_t header_for_f1 = 259U;

    uint64_t header_f1 = 0;

    FPGA_Friendly_M31() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 515U;
    static constexpr uint32_t header_for_f3 = 1377U;
    static constexpr uint32_t header_for_f4 = 1841U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;

    FPGA_Friendly_M14() { reserve_static_fields(); }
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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_start_f3 = 16778757U;
    static constexpr uint32_t header_end_f3   = 33555973U;
    static constexpr uint32_t header_for_f4 = 1889U;
    static constexpr uint32_t header_for_f5 = 2097U;
    static constexpr uint32_t header_for_f6 = 2913U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_for_f8 = 3377U;
    static constexpr uint32_t header_for_f9 = 3589U;
    static constexpr uint32_t header_for_f10 = 3843U;
    static constexpr uint32_t header_for_f11 = 4145U;
    static constexpr uint32_t header_for_f12 = 4357U;
    static constexpr uint32_t header_for_f13 = 5893U;
    static constexpr uint32_t header_for_f14 = 6405U;
    static constexpr uint32_t header_start_f14 = 16783621U;
    static constexpr uint32_t header_end_f14   = 33560837U;

    FPGA_Friendly_M31 shadow_f1;
    FPGA_Friendly_M32 shadow_f2;
    FPGA_Friendly_M34 shadow_f3;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    std::vector<uint64_t> header_f7;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    uint64_t header_f13 = 0;
    FPGA_Friendly_M35 shadow_f14;

    FPGA_Friendly_M30() { reserve_static_fields(); }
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
        reserve_f13();
        reserve_f14();
    }

    void reserve_f1() { /* Handled automatically */ }
    inline void fill_start_f1(Cursor& c) {
        std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &header_start_f1, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7.assign(count, h);
    }
    inline void fill_f7(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f7[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, const std::string& s) {
        uint64_t h = header_f13;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr uint32_t header_for_f1 = 259U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 771U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;
    static constexpr uint32_t header_for_f6 = 2307U;
    static constexpr uint32_t header_for_f7 = 3845U;
    static constexpr uint32_t header_start_f7 = 16781061U;
    static constexpr uint32_t header_end_f7   = 33558277U;
    static constexpr uint32_t header_for_f8 = 4357U;
    static constexpr uint32_t header_for_f9 = 5121U;
    static constexpr uint32_t header_for_f10 = 5681U;
    static constexpr uint32_t header_for_f11 = 6193U;
    static constexpr uint32_t header_for_f12 = 6433U;
    static constexpr uint32_t header_for_f13 = 6661U;
    static constexpr uint32_t header_for_f14 = 7429U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M22 shadow_f5;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M23 shadow_f7;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    std::vector<uint64_t> header_f13;
    uint64_t header_f14 = 0;

    FPGA_Friendly_M21() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, int64_t v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f13(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13.assign(count, h);
    }
    inline void fill_f13(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_f13[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f14() {
        uint64_t h = 0; uint32_t id = header_for_f14; std::memcpy(&h, &id, 4);
        header_f14 = h;
    }
    inline void fill_f14(Cursor& c, const std::string& s) {
        uint64_t h = header_f14;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 545U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;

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
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 2053U;

    FPGA_Friendly_M12 shadow_f1;
    uint64_t header_f2 = 0;

    FPGA_Friendly_M11() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M13 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 771U;
    static constexpr uint32_t header_for_f3 = 1035U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 2145U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;

    FPGA_Friendly_M13() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f3() {
        uint64_t h = 0; uint32_t id = header_for_f3; std::memcpy(&h, &id, 4);
        header_f3 = h;
    }
    inline void fill_f3(Cursor& c, uint32_t v) {
        uint64_t h = header_f3;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1329U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_start_f5 = 16779013U;
    static constexpr uint32_t header_end_f5   = 33556229U;
    static constexpr uint32_t header_for_f6 = 2053U;
    static constexpr uint32_t header_for_f7 = 2321U;
    static constexpr uint32_t header_for_f8 = 2563U;
    static constexpr uint32_t header_for_f9 = 2849U;
    static constexpr uint32_t header_for_f10 = 3075U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M11 shadow_f2;
    FPGA_Friendly_M13 shadow_f3;
    uint64_t header_f4 = 0;
    FPGA_Friendly_M14 shadow_f5;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M44 {
public:
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1073U;
    static constexpr uint32_t header_for_f4 = 2051U;
    static constexpr uint32_t header_for_f5 = 2309U;
    static constexpr uint32_t header_for_f6 = 2827U;
    static constexpr uint32_t header_for_f7 = 3105U;
    static constexpr uint32_t header_for_f8 = 3633U;
    static constexpr uint32_t header_for_f9 = 3845U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;

    FPGA_Friendly_M44() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f6() {
        uint64_t h = 0; uint32_t id = header_for_f6; std::memcpy(&h, &id, 4);
        header_f6 = h;
    }
    inline void fill_f6(Cursor& c, uint32_t v) {
        uint64_t h = header_f6;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M45 {
public:
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M46 shadow_f2;

    FPGA_Friendly_M45() { reserve_static_fields(); }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M42 {
public:
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1297U;
    static constexpr uint32_t header_for_f4 = 1585U;
    static constexpr uint32_t header_for_f5 = 2353U;
    static constexpr uint32_t header_for_f6 = 2609U;
    static constexpr uint32_t header_for_f7 = 2821U;
    static constexpr uint32_t header_start_f7 = 16780037U;
    static constexpr uint32_t header_end_f7   = 33557253U;
    static constexpr uint32_t header_for_f8 = 3377U;
    static constexpr uint32_t header_for_f9 = 4613U;
    static constexpr uint32_t header_start_f9 = 16781829U;
    static constexpr uint32_t header_end_f9   = 33559045U;
    static constexpr uint32_t header_for_f10 = 4869U;
    static constexpr uint32_t header_start_f10 = 16782085U;
    static constexpr uint32_t header_end_f10   = 33559301U;
    static constexpr uint32_t header_for_f11 = 5635U;
    static constexpr uint32_t header_for_f12 = 7265U;
    static constexpr uint32_t header_for_f13 = 7429U;
    static constexpr uint32_t header_for_f14 = 7685U;
    static constexpr uint32_t header_start_f14 = 16784901U;
    static constexpr uint32_t header_end_f14   = 33562117U;
    static constexpr uint32_t header_for_f15 = 7985U;
    static constexpr uint32_t header_for_f16 = 8197U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    FPGA_Friendly_M43 shadow_f7;
    uint64_t header_f8 = 0;
    FPGA_Friendly_M44 shadow_f9;
    FPGA_Friendly_M45 shadow_f10;
    uint64_t header_f11 = 0;
    uint64_t header_f12 = 0;
    uint64_t header_f13 = 0;
    FPGA_Friendly_M47 shadow_f14;
    uint64_t header_f15 = 0;
    uint64_t header_f16 = 0;

    FPGA_Friendly_M42() { reserve_static_fields(); }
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
        reserve_f16();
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, double v) {
        uint64_t h = header_f11;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f12() {
        uint64_t h = 0; uint32_t id = header_for_f12; std::memcpy(&h, &id, 4);
        header_f12 = h;
    }
    inline void fill_f12(Cursor& c, bool v) {
        uint64_t h = header_f12;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f13() {
        uint64_t h = 0; uint32_t id = header_for_f13; std::memcpy(&h, &id, 4);
        header_f13 = h;
    }
    inline void fill_f13(Cursor& c, const std::string& s) {
        uint64_t h = header_f13;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f15() {
        uint64_t h = 0; uint32_t id = header_for_f15; std::memcpy(&h, &id, 4);
        header_f15 = h;
    }
    inline void fill_f15(Cursor& c, int64_t v) {
        uint64_t h = header_f15;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f16() {
        uint64_t h = 0; uint32_t id = header_for_f16; std::memcpy(&h, &id, 4);
        header_f16 = h;
    }
    inline void fill_f16(Cursor& c, const std::string& s) {
        uint64_t h = header_f16;
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 771U;
    static constexpr uint32_t header_for_f3 = 1283U;
    static constexpr uint32_t header_for_f4 = 1889U;
    static constexpr uint32_t header_for_f5 = 2145U;
    static constexpr uint32_t header_for_f6 = 2353U;
    static constexpr uint32_t header_for_f7 = 2609U;
    static constexpr uint32_t header_for_f8 = 2913U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;

    FPGA_Friendly_M29() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, int64_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M28 {
public:
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1841U;
    static constexpr uint32_t header_for_f4 = 2353U;
    static constexpr uint32_t header_for_f5 = 2609U;
    static constexpr uint32_t header_for_f6 = 2821U;
    static constexpr uint32_t header_for_f7 = 3329U;
    static constexpr uint32_t header_for_f8 = 3595U;
    static constexpr uint32_t header_for_f9 = 4613U;
    static constexpr uint32_t header_for_f10 = 4961U;

    uint64_t header_f1 = 0;
    FPGA_Friendly_M29 shadow_f2;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    uint64_t header_f6 = 0;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;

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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f8() {
        uint64_t h = 0; uint32_t id = header_for_f8; std::memcpy(&h, &id, 4);
        header_f8 = h;
    }
    inline void fill_f8(Cursor& c, uint32_t v) {
        uint64_t h = header_f8;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f10() {
        uint64_t h = 0; uint32_t id = header_for_f10; std::memcpy(&h, &id, 4);
        header_f10 = h;
    }
    inline void fill_f10(Cursor& c, bool v) {
        uint64_t h = header_f10;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr uint32_t header_for_f1 = 523U;
    static constexpr uint32_t header_for_f2 = 771U;
    static constexpr uint32_t header_for_f3 = 1027U;
    static constexpr uint32_t header_for_f4 = 1283U;
    static constexpr uint32_t header_for_f5 = 2309U;
    static constexpr uint32_t header_for_f6 = 2821U;
    static constexpr uint32_t header_start_f6 = 16780037U;
    static constexpr uint32_t header_end_f6   = 33557253U;
    static constexpr uint32_t header_for_f7 = 3169U;
    static constexpr uint32_t header_for_f8 = 3333U;
    static constexpr uint32_t header_for_f9 = 4869U;
    static constexpr uint32_t header_for_f10 = 5125U;
    static constexpr uint32_t header_for_f11 = 5473U;
    static constexpr uint32_t header_for_f12 = 6149U;
    static constexpr uint32_t header_start_f12 = 16783365U;
    static constexpr uint32_t header_end_f12   = 33560581U;
    static constexpr uint32_t header_for_f13 = 6401U;

    uint64_t header_f1 = 0;
    uint64_t header_f2 = 0;
    uint64_t header_f3 = 0;
    uint64_t header_f4 = 0;
    uint64_t header_f5 = 0;
    FPGA_Friendly_M26 shadow_f6;
    uint64_t header_f7 = 0;
    uint64_t header_f8 = 0;
    uint64_t header_f9 = 0;
    uint64_t header_f10 = 0;
    uint64_t header_f11 = 0;
    FPGA_Friendly_M28 shadow_f12;
    uint64_t header_f13 = 0;

    FPGA_Friendly_M25() { reserve_static_fields(); }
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
    inline void fill_f1(Cursor& c, uint32_t v) {
        uint64_t h = header_f1;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_f7() {
        uint64_t h = 0; uint32_t id = header_for_f7; std::memcpy(&h, &id, 4);
        header_f7 = h;
    }
    inline void fill_f7(Cursor& c, bool v) {
        uint64_t h = header_f7;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_f11() {
        uint64_t h = 0; uint32_t id = header_for_f11; std::memcpy(&h, &id, 4);
        header_f11 = h;
    }
    inline void fill_f11(Cursor& c, bool v) {
        uint64_t h = header_f11;
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 1);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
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
                size_t blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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

inline void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M2(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M3(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_start_f13(c);
    run_fill_M4(c, wrapper.shadow_f13, raw.f13);
    wrapper.fill_end_f13(c);
    wrapper.fill_f14(c, raw.f14);
    wrapper.fill_f15(c, raw.f15);
    wrapper.fill_start_f16(c);
    run_fill_M7(c, wrapper.shadow_f16, raw.f16);
    wrapper.fill_end_f16(c);
    wrapper.fill_start_f17(c);
    run_fill_M8(c, wrapper.shadow_f17, raw.f17);
    wrapper.fill_end_f17(c);
}

inline void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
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

inline void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M5(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M6(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M9(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    for(size_t i = 0; i < raw.f3.size(); ++i) wrapper.fill_f3(c, raw.f3[i], i);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M11(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M13(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M14(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M12(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M16(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
    wrapper.fill_start_f10(c);
    run_fill_M17(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_start_f12(c);
    run_fill_M20(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
    wrapper.fill_f13(c, raw.f13);
}

inline void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    for(size_t i = 0; i < raw.f3.size(); ++i) wrapper.fill_f3(c, raw.f3[i], i);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M18(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M19(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M22(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M23(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    for(size_t i = 0; i < raw.f13.size(); ++i) wrapper.fill_f13(c, raw.f13[i], i);
    wrapper.fill_f14(c, raw.f14);
}

inline void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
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
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M24(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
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
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
}

inline void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_start_f6(c);
    run_fill_M26(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_start_f12(c);
    run_fill_M28(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
    wrapper.fill_f13(c, raw.f13);
}

inline void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M27(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_f1(c, raw.f1);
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
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
}

inline void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M31(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_start_f2(c);
    run_fill_M32(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M34(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    for(size_t i = 0; i < raw.f7.size(); ++i) wrapper.fill_f7(c, raw.f7[i], i);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_f13(c, raw.f13);
    wrapper.fill_start_f14(c);
    run_fill_M35(c, wrapper.shadow_f14, raw.f14);
    wrapper.fill_end_f14(c);
}

inline void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M33(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M33(Cursor& c, FPGA_Friendly_M33& wrapper, const RawData_M33& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

inline void run_fill_M34(Cursor& c, FPGA_Friendly_M34& wrapper, const RawData_M34& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M35(Cursor& c, FPGA_Friendly_M35& wrapper, const RawData_M35& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    for(size_t i = 0; i < raw.f4.size(); ++i) wrapper.fill_f4(c, raw.f4[i], i);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
}

inline void run_fill_M36(Cursor& c, FPGA_Friendly_M36& wrapper, const RawData_M36& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M37(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M40(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_start_f13(c);
    run_fill_M41(c, wrapper.shadow_f13, raw.f13);
    wrapper.fill_end_f13(c);
    wrapper.fill_f14(c, raw.f14);
    wrapper.fill_f15(c, raw.f15);
}

inline void run_fill_M37(Cursor& c, FPGA_Friendly_M37& wrapper, const RawData_M37& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M38(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
    wrapper.fill_start_f3(c);
    run_fill_M39(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
}

inline void run_fill_M38(Cursor& c, FPGA_Friendly_M38& wrapper, const RawData_M38& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M39(Cursor& c, FPGA_Friendly_M39& wrapper, const RawData_M39& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
}

inline void run_fill_M40(Cursor& c, FPGA_Friendly_M40& wrapper, const RawData_M40& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M41(Cursor& c, FPGA_Friendly_M41& wrapper, const RawData_M41& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
}

inline void run_fill_M42(Cursor& c, FPGA_Friendly_M42& wrapper, const RawData_M42& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_start_f7(c);
    run_fill_M43(c, wrapper.shadow_f7, raw.f7);
    wrapper.fill_end_f7(c);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_start_f9(c);
    run_fill_M44(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
    wrapper.fill_start_f10(c);
    run_fill_M45(c, wrapper.shadow_f10, raw.f10);
    wrapper.fill_end_f10(c);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_f12(c, raw.f12);
    wrapper.fill_f13(c, raw.f13);
    wrapper.fill_start_f14(c);
    run_fill_M47(c, wrapper.shadow_f14, raw.f14);
    wrapper.fill_end_f14(c);
    wrapper.fill_f15(c, raw.f15);
    wrapper.fill_f16(c, raw.f16);
}

inline void run_fill_M43(Cursor& c, FPGA_Friendly_M43& wrapper, const RawData_M43& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    for(size_t i = 0; i < raw.f4.size(); ++i) wrapper.fill_f4(c, raw.f4[i], i);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
    wrapper.fill_f9(c, raw.f9);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
}

inline void run_fill_M44(Cursor& c, FPGA_Friendly_M44& wrapper, const RawData_M44& raw) {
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

inline void run_fill_M45(Cursor& c, FPGA_Friendly_M45& wrapper, const RawData_M45& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_start_f2(c);
    run_fill_M46(c, wrapper.shadow_f2, raw.f2);
    wrapper.fill_end_f2(c);
}

inline void run_fill_M46(Cursor& c, FPGA_Friendly_M46& wrapper, const RawData_M46& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
}

inline void run_fill_M47(Cursor& c, FPGA_Friendly_M47& wrapper, const RawData_M47& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M48(Cursor& c, FPGA_Friendly_M48& wrapper, const RawData_M48& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_start_f5(c);
    run_fill_M49(c, wrapper.shadow_f5, raw.f5);
    wrapper.fill_end_f5(c);
    wrapper.fill_start_f6(c);
    run_fill_M50(c, wrapper.shadow_f6, raw.f6);
    wrapper.fill_end_f6(c);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_f8(c, raw.f8);
}

inline void run_fill_M49(Cursor& c, FPGA_Friendly_M49& wrapper, const RawData_M49& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M50(Cursor& c, FPGA_Friendly_M50& wrapper, const RawData_M50& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_start_f3(c);
    run_fill_M51(c, wrapper.shadow_f3, raw.f3);
    wrapper.fill_end_f3(c);
    wrapper.fill_f4(c, raw.f4);
    for(size_t i = 0; i < raw.f5.size(); ++i) wrapper.fill_f5(c, raw.f5[i], i);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M51(Cursor& c, FPGA_Friendly_M51& wrapper, const RawData_M51& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M52(Cursor& c, FPGA_Friendly_M52& wrapper, const RawData_M52& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
    wrapper.fill_f7(c, raw.f7);
    wrapper.fill_start_f8(c);
    run_fill_M53(c, wrapper.shadow_f8, raw.f8);
    wrapper.fill_end_f8(c);
    wrapper.fill_start_f9(c);
    run_fill_M54(c, wrapper.shadow_f9, raw.f9);
    wrapper.fill_end_f9(c);
    wrapper.fill_f10(c, raw.f10);
    wrapper.fill_f11(c, raw.f11);
    wrapper.fill_start_f12(c);
    run_fill_M55(c, wrapper.shadow_f12, raw.f12);
    wrapper.fill_end_f12(c);
    wrapper.fill_start_f13(c);
    run_fill_M56(c, wrapper.shadow_f13, raw.f13);
    wrapper.fill_end_f13(c);
}

inline void run_fill_M53(Cursor& c, FPGA_Friendly_M53& wrapper, const RawData_M53& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M54(Cursor& c, FPGA_Friendly_M54& wrapper, const RawData_M54& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
    wrapper.fill_f6(c, raw.f6);
}

inline void run_fill_M55(Cursor& c, FPGA_Friendly_M55& wrapper, const RawData_M55& raw) {
    wrapper.fill_f1(c, raw.f1);
}

inline void run_fill_M56(Cursor& c, FPGA_Friendly_M56& wrapper, const RawData_M56& raw) {
    wrapper.fill_start_f1(c);
    run_fill_M57(c, wrapper.shadow_f1, raw.f1);
    wrapper.fill_end_f1(c);
    wrapper.fill_f2(c, raw.f2);
}

inline void run_fill_M57(Cursor& c, FPGA_Friendly_M57& wrapper, const RawData_M57& raw) {
    wrapper.fill_f1(c, raw.f1);
    wrapper.fill_f2(c, raw.f2);
    wrapper.fill_f3(c, raw.f3);
    wrapper.fill_f4(c, raw.f4);
    wrapper.fill_f5(c, raw.f5);
}

