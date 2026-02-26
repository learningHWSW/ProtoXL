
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


class FPGA_Friendly_M24 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M24() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M1 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M1() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M15() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M11() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M20() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M2 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M2() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M28 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M28() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M22() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M12() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M7() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M32() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M18() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M25() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M10() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M3() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M30 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M30() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M27() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M16() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M8() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M5() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M26() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M21() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M17() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M31() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M14() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M9() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M4 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M4() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M29() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M13 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M13() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M19() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M23() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;

    std::vector<uint64_t> header_fromnodeid;
    std::vector<uint64_t> header_tonodeid;

    FPGA_Friendly_M6() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_fromnodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_fromnodeid; std::memcpy(&h, &id, 4);
        header_fromnodeid.assign(count, h);
    }
    inline void fill_fromnodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_fromnodeid[idx];
        //std::memset(c.ptr, 0, 16);
        std::memcpy(c.ptr, &h, 8);
        std::memcpy(c.ptr + 8, &v, 4);
        c.ptr += 16;
    }
    void reserve_tonodeid(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tonodeid; std::memcpy(&h, &id, 4);
        header_tonodeid.assign(count, h);
    }
    inline void fill_tonodeid(Cursor& c, uint32_t v, int idx) {
        uint64_t h = header_tonodeid[idx];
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

inline void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

inline void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    for(size_t i=0; i<raw.fromnodeid.size(); ++i) wrapper.fill_fromnodeid(c, raw.fromnodeid[i], i);
    for(size_t i=0; i<raw.tonodeid.size(); ++i) wrapper.fill_tonodeid(c, raw.tonodeid[i], i);
}

