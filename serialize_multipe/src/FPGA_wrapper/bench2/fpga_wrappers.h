
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <cstdlib>
#include <algorithm>

#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x)   __builtin_expect(!!(x), 1)
    #define UNLIKELY(x) __builtin_expect(!!(x), 0)
    #define FORCE_INLINE __attribute__((always_inline)) inline
#else
    #define LIKELY(x)   (x)
    #define UNLIKELY(x) (x)
    #define FORCE_INLINE inline
#endif

struct DynBuf {
    uint8_t* data;
    size_t capacity;
    size_t offset;       // Allocation Cursor (used in Layout)
    size_t fill_offset;  // Write Cursor (used in Fill)
    size_t growth_factor;

    DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), offset(0), fill_offset(0), growth_factor(gf) {
        data = (uint8_t*)std::malloc(capacity);
        if (!data) exit(1);
    }
    ~DynBuf() { if(data) std::free(data); }

    void grow(size_t required_size) {
        size_t new_cap = capacity ? capacity : 1024;
        while (new_cap < required_size) {
            new_cap *= growth_factor;
            if (new_cap < capacity) { new_cap = required_size; break; }
        }
        uint8_t* new_data = (uint8_t*)std::realloc(data, new_cap);
        if (!new_data) exit(1);
        data = new_data;
        capacity = new_cap;
    }

    // --- Layout Phase: Allocate and Advance ---
    FORCE_INLINE uint8_t* alloc_layout(size_t size) {
        if (UNLIKELY(offset + size > capacity)) grow(offset + size);
        uint8_t* ptr = data + offset;
        offset += size;
        return ptr;
    }

    // --- Fill Phase: Just Advance ---
    FORCE_INLINE uint8_t* get_fill_ptr(size_t size) {
        // No bounds check needed if Layout was correct
        uint8_t* ptr = data + fill_offset;
        fill_offset += size;
        return ptr;
    }
};

class FPGA_Friendly_M1 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M1(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M1(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M1() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f13() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f13, 4);
    }
    void fill_f13(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f14() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f14, 4);
    }
    void fill_f14(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M2 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M2(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M2(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M2() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f2, 4);
         }
    }
    void fill_f2(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M3(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M3(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M3() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M4 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1281U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M4(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M4(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M4() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 1313U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M5(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M5(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M5() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M6(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M6(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M6() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 353U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M7(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M7(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M7() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M8(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M8(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M8() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M9 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_for_f2 = 1633U;
    static constexpr uint32_t header_for_f3 = 2081U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M9(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M9(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M9() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301152;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M10(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M10(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M10() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 2097U;
    static constexpr uint32_t header_for_f2 = 2561U;
    static constexpr uint32_t header_for_f3 = 2817U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M11(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M11(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M11() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M12(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M12(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M12() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M13 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_for_f3 = 1537U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M13(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M13(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M13() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M14(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M14(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M14() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201072;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 2401U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M15(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M15(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M15() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 1285U;
    static constexpr uint32_t header_start_f1 = 16778501U;
    static constexpr uint32_t header_end_f1   = 33555717U;
    static constexpr uint32_t header_for_f2 = 1569U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M16(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M16(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M16() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1291U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M17(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M17(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M17() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M18(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M18(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M18() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M19(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M19(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M19() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f11, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f11(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101120;
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2353U;
    static constexpr uint32_t header_for_f7 = 2561U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M20(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M20(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M20() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M21(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M21(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M21() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101152;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M22(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M22(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M22() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M23(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M23(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M23() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M24 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1285U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M24(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M24(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M24() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f4(s); }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f4(s); }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101072;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1633U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M25(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M25(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M25() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1291U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M26(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M26(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M26() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M27(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M27(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M27() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M28 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401136;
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
    static constexpr uint32_t header_for_f10 = 4613U;
    static constexpr uint32_t header_for_f11 = 4875U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M28(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M28(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M28() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f9, 4);
         }
    }
    void fill_f9(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f10(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f10, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f10(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 1585U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M29(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M29(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M29() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M30 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M30(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M30(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M30() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M31 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 545U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M31(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M31(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M31() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1168;
    static constexpr uint32_t header_for_f1 = 801U;
    static constexpr uint32_t header_for_f2 = 1121U;
    static constexpr uint32_t header_for_f3 = 1329U;
    static constexpr uint32_t header_for_f4 = 1537U;
    static constexpr uint32_t header_for_f5 = 1825U;
    static constexpr uint32_t header_for_f6 = 2561U;
    static constexpr uint32_t header_for_f7 = 2849U;
    static constexpr uint32_t header_for_f8 = 3105U;
    static constexpr uint32_t header_for_f9 = 3633U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M32(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M32(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M32() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M33 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 267U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M33(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M33(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M33() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M34 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1104;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1793U;
    static constexpr uint32_t header_for_f5 = 2049U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M34(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M34(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M34() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M35 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M35(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M35(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M35() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f13() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f13, 4);
    }
    void layout_end_f13() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f13, 4);
    }
    void fill_start_f13() { buf->get_fill_ptr(16); }
    void fill_end_f13()   { buf->get_fill_ptr(16); }
    void layout_f14() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f14, 4);
    }
    void fill_f14(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M36 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401072;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M36(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M36(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M36() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M37 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1121U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M37(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M37(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M37() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M38 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201136;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M38(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M38(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M38() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M39 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 801U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M39(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M39(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M39() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M40 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301088;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_start_f4 = 16778501U;
    static constexpr uint32_t header_end_f4   = 33555717U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 3329U;
    static constexpr uint32_t header_for_f7 = 3585U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M40(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M40(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M40() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M41 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201152;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M41(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M41(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M41() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f10, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f10(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M42 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M42(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M42(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M42() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M43 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 561U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M43(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M43(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M43() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M44 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1104;
    static constexpr uint32_t header_for_f1 = 817U;
    static constexpr uint32_t header_for_f2 = 1313U;
    static constexpr uint32_t header_for_f3 = 2145U;
    static constexpr uint32_t header_for_f4 = 2315U;
    static constexpr uint32_t header_for_f5 = 3329U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M44(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M44(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M44() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M45 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 545U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M45(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M45(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M45() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M46 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_for_f4 = 3077U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M46(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M46(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M46() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M47 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301040;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M47(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M47(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M47() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M48 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 779U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M48(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M48(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M48() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M49 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_start_f1 = 16778757U;
    static constexpr uint32_t header_end_f1   = 33555973U;
    static constexpr uint32_t header_for_f2 = 2059U;
    static constexpr uint32_t header_for_f3 = 2309U;
    static constexpr uint32_t header_start_f3 = 16779525U;
    static constexpr uint32_t header_end_f3   = 33556741U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M49(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M49(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M49() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M50 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1088;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 529U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1329U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M50(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M50(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M50() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M51 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_start_f1 = 16778757U;
    static constexpr uint32_t header_end_f1   = 33555973U;
    static constexpr uint32_t header_for_f2 = 1793U;
    static constexpr uint32_t header_for_f3 = 2053U;
    static constexpr uint32_t header_start_f3 = 16779269U;
    static constexpr uint32_t header_end_f3   = 33556485U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M51(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M51(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M51() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M52 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201120;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_for_f6 = 1825U;
    static constexpr uint32_t header_for_f7 = 2053U;
    static constexpr uint32_t header_for_f8 = 3169U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M52(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M52(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M52() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f7(s); }
    void layout_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f7, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f7(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f7(s); }
    void fill_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M53 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1073U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M53(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M53(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M53() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M54 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301168;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2305U;
    static constexpr uint32_t header_for_f7 = 2571U;
    static constexpr uint32_t header_for_f8 = 2821U;
    static constexpr uint32_t header_start_f8 = 16780037U;
    static constexpr uint32_t header_end_f8   = 33557253U;
    static constexpr uint32_t header_for_f9 = 3073U;
    static constexpr uint32_t header_for_f10 = 3333U;
    static constexpr uint32_t header_start_f10 = 16780549U;
    static constexpr uint32_t header_end_f10   = 33557765U;
    static constexpr uint32_t header_for_f11 = 3633U;
    static constexpr uint32_t header_for_f12 = 4193U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M54(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M54(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M54() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f7, 4);
         }
    }
    void fill_f7(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f10, 4);
    }
    void layout_end_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f10, 4);
    }
    void fill_start_f10() { buf->get_fill_ptr(16); }
    void fill_end_f10()   { buf->get_fill_ptr(16); }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M55 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1793U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M55(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M55(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M55() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M56 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M56(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M56(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M56() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M57 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 779U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M57(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M57(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M57() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M58 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M58(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M58(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M58() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M59 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M59(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M59(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M59() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M60 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M60(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M60(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M60() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f10, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f10(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f11() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f11, 4);
    }
    void layout_end_f11() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f11, 4);
    }
    void fill_start_f11() { buf->get_fill_ptr(16); }
    void fill_end_f11()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M61 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201120;
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_for_f3 = 1585U;
    static constexpr uint32_t header_for_f4 = 2049U;
    static constexpr uint32_t header_for_f5 = 2565U;
    static constexpr uint32_t header_for_f6 = 2821U;
    static constexpr uint32_t header_for_f7 = 3329U;
    static constexpr uint32_t header_for_f8 = 3681U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M61(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M61(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M61() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f5(s); }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f5(s); }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f6(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f6(s); }
    void layout_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f6, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f6(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f6(s); }
    void fill_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M62 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M62(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M62(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M62() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M63 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 817U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M63(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M63(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M63() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M64 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M64(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M64(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M64() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M65 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1120;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 1281U;
    static constexpr uint32_t header_for_f6 = 1547U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M65(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M65(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M65() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M66 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_start_f1 = 16778245U;
    static constexpr uint32_t header_end_f1   = 33555461U;
    static constexpr uint32_t header_for_f2 = 1377U;
    static constexpr uint32_t header_for_f3 = 1569U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M66(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M66(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M66() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M67 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101104;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1073U;
    static constexpr uint32_t header_for_f4 = 1889U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2305U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M67(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M67(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M67() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f1(s); }
    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f1(s); }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M68 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 701152;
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
    static constexpr uint32_t header_for_f15 = 6913U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M68(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M68(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M68() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f9, 4);
    }
    void layout_end_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f9, 4);
    }
    void fill_start_f9() { buf->get_fill_ptr(16); }
    void fill_end_f9()   { buf->get_fill_ptr(16); }
    void layout_f10(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f10, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f10(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f11() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f11, 4);
    }
    void layout_end_f11() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f11, 4);
    }
    void fill_start_f11() { buf->get_fill_ptr(16); }
    void fill_end_f11()   { buf->get_fill_ptr(16); }
    void layout_start_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f12, 4);
    }
    void layout_end_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f12, 4);
    }
    void fill_start_f12() { buf->get_fill_ptr(16); }
    void fill_end_f12()   { buf->get_fill_ptr(16); }
    void layout_start_f13() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f13, 4);
    }
    void layout_end_f13() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f13, 4);
    }
    void fill_start_f13() { buf->get_fill_ptr(16); }
    void fill_end_f13()   { buf->get_fill_ptr(16); }
    void layout_f14(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f14, 4);
         }
    }
    void fill_f14(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f15() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f15, 4);
    }
    void fill_f15(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M69 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101104;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1541U;
    static constexpr uint32_t header_for_f6 = 1841U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M69(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M69(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M69() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f5(s); }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f5(s); }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M70 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101072;
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 1297U;
    static constexpr uint32_t header_for_f3 = 2305U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M70(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M70(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M70() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M71 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1281U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M71(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M71(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M71() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M72 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M72(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M72(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M72() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M73 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M73(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M73(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M73() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M74 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1825U;
    static constexpr uint32_t header_for_f4 = 2097U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M74(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M74(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M74() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f4, 4);
         }
    }
    void fill_f4(const std::vector<int64_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 8);
        }
    }
};
class FPGA_Friendly_M75 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 305U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M75(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M75(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M75() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M76 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301040;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M76(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M76(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M76() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M77 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 2315U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M77(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M77(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M77() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M78 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501056;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M78(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M78(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M78() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M79 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 1029U;
    static constexpr uint32_t header_start_f1 = 16778245U;
    static constexpr uint32_t header_end_f1   = 33555461U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_for_f3 = 1569U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M79(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M79(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M79() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M80 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M80(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M80(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M80() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M81 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401072;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M81(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M81(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M81() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f7(s); }
    void layout_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f7, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f7(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f7(s); }
    void fill_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M82 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1029U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M82(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M82(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M82() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M83 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 1073U;
    static constexpr uint32_t header_for_f3 = 1803U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M83(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M83(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M83() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M84 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101120;
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1313U;
    static constexpr uint32_t header_for_f5 = 1547U;
    static constexpr uint32_t header_for_f6 = 1793U;
    static constexpr uint32_t header_for_f7 = 2565U;
    static constexpr uint32_t header_start_f7 = 16779781U;
    static constexpr uint32_t header_end_f7   = 33556997U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M84(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M84(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M84() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M85 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 609U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M85(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M85(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M85() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M86 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M86(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M86(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M86() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M87 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301088;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M87(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M87(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M87() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M88 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 523U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M88(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M88(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M88() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M89 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 817U;
    static constexpr uint32_t header_for_f3 = 1121U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M89(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M89(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M89() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M90 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M90(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M90(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M90() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M91 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M91(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M91(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M91() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M92 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M92(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M92(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M92() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M93 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 545U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M93(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M93(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M93() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M94 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 769U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M94(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M94(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M94() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M95 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M95(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M95(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M95() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f4(s); }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f4(s); }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M96 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M96(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M96(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M96() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M97 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101072;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1809U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M97(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M97(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M97() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M98 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 1537U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M98(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M98(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M98() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M99 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1104;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 3169U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M99(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M99(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M99() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M100 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 2913U;
    static constexpr uint32_t header_for_f2 = 3077U;
    static constexpr uint32_t header_start_f2 = 16780293U;
    static constexpr uint32_t header_end_f2   = 33557509U;
    static constexpr uint32_t header_for_f3 = 3329U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M100(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M100(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M100() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M101 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101120;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1537U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2315U;
    static constexpr uint32_t header_for_f6 = 2827U;
    static constexpr uint32_t header_for_f7 = 3329U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M101(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M101(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M101() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M102 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M102(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M102(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M102() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f1, 4);
         }
    }
    void fill_f1(const std::vector<int64_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 8);
        }
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M103 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 529U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M103(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M103(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M103() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M104 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401104;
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
    static constexpr uint32_t header_for_f7 = 4613U;
    static constexpr uint32_t header_for_f8 = 4865U;
    static constexpr uint32_t header_for_f9 = 5121U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M104(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M104(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M104() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f6, 4);
         }
    }
    template <typename T>
    void fill_f6(const std::vector<T>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f7, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M105 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201104;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 3589U;
    static constexpr uint32_t header_for_f4 = 3841U;
    static constexpr uint32_t header_for_f5 = 4357U;
    static constexpr uint32_t header_start_f5 = 16781573U;
    static constexpr uint32_t header_end_f5   = 33558789U;
    static constexpr uint32_t header_for_f6 = 4913U;
    static constexpr uint32_t header_for_f7 = 5121U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M105(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M105(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M105() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f3(s); }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f3(s); }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M106 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1035U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M106(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M106(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M106() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M107 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201088;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M107(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M107(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M107() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M108 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M108(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M108(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M108() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M109 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 1547U;
    static constexpr uint32_t header_for_f2 = 1825U;
    static constexpr uint32_t header_for_f3 = 2059U;
    static constexpr uint32_t header_for_f4 = 2309U;
    static constexpr uint32_t header_start_f4 = 16779525U;
    static constexpr uint32_t header_end_f4   = 33556741U;
    static constexpr uint32_t header_for_f5 = 2561U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M109(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M109(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M109() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M110 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1088;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1035U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1633U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M110(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M110(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M110() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M111 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201104;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 1569U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 2053U;
    static constexpr uint32_t header_for_f7 = 2561U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M111(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M111(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M111() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f6, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M112 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M112(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M112(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M112() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M113 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M113(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M113(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M113() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M114 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1313U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M114(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M114(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M114() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M115 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M115(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M115(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M115() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M116 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M116(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M116(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M116() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M117 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M117(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M117(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M117() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M118 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M118(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M118(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M118() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M119 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101120;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1841U;
    static constexpr uint32_t header_for_f4 = 2315U;
    static constexpr uint32_t header_for_f5 = 2561U;
    static constexpr uint32_t header_for_f6 = 3845U;
    static constexpr uint32_t header_start_f6 = 16781061U;
    static constexpr uint32_t header_end_f6   = 33558277U;
    static constexpr uint32_t header_for_f7 = 4097U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M119(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M119(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M119() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M120 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 779U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M120(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M120(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M120() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f1(s); }
    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f1(s); }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f2(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f2(s); }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f2(s); }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M121 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 523U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M121(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M121(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M121() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M122 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1541U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M122(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M122(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M122() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M123 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M123(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M123(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M123() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M124 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201088;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M124(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M124(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M124() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M125 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M125(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M125(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M125() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M126 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M126(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M126(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M126() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M127 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1797U;
    static constexpr uint32_t header_start_f2 = 16779013U;
    static constexpr uint32_t header_end_f2   = 33556229U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M127(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M127(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M127() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M128 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M128(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M128(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M128() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M129 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M129(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M129(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M129() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f12, 4);
    }
    void layout_end_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f12, 4);
    }
    void fill_start_f12() { buf->get_fill_ptr(16); }
    void fill_end_f12()   { buf->get_fill_ptr(16); }
    void layout_f13() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f13, 4);
    }
    void fill_f13(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f14() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f14, 4);
    }
    void fill_f14(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M130 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1088;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1377U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M130(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M130(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M130() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M131 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101072;
    static constexpr uint32_t header_for_f1 = 273U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1291U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_start_f4 = 16779013U;
    static constexpr uint32_t header_end_f4   = 33556229U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M131(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M131(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M131() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M132 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1281U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M132(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M132(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M132() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M133 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201088;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1121U;
    static constexpr uint32_t header_for_f4 = 3339U;
    static constexpr uint32_t header_for_f5 = 3589U;
    static constexpr uint32_t header_start_f5 = 16780805U;
    static constexpr uint32_t header_end_f5   = 33558021U;
    static constexpr uint32_t header_for_f6 = 4101U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M133(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M133(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M133() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f6, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M134 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101072;
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1035U;
    static constexpr uint32_t header_for_f4 = 1281U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M134(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M134(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M134() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M135 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101136;
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 2081U;
    static constexpr uint32_t header_for_f7 = 3073U;
    static constexpr uint32_t header_for_f8 = 3329U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M135(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M135(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M135() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M136 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401136;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M136(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M136(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M136() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f10, 4);
    }
    void layout_end_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f10, 4);
    }
    void fill_start_f10() { buf->get_fill_ptr(16); }
    void fill_end_f10()   { buf->get_fill_ptr(16); }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M137 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M137(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M137(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M137() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M138 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M138(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M138(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M138() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M139 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201088;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M139(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M139(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M139() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M140 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501072;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1035U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2817U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_start_f7 = 16780293U;
    static constexpr uint32_t header_end_f7   = 33557509U;
    static constexpr uint32_t header_for_f8 = 3377U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M140(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M140(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M140() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f3, 4);
         }
    }
    void fill_f3(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M141 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M141(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M141(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M141() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M142 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1795U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M142(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M142(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M142() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M143 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401152;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_for_f6 = 1793U;
    static constexpr uint32_t header_for_f7 = 2059U;
    static constexpr uint32_t header_for_f8 = 2315U;
    static constexpr uint32_t header_for_f9 = 2565U;
    static constexpr uint32_t header_for_f10 = 3169U;
    static constexpr uint32_t header_for_f11 = 3329U;
    static constexpr uint32_t header_for_f12 = 3845U;
    static constexpr uint32_t header_start_f12 = 16781061U;
    static constexpr uint32_t header_end_f12   = 33558277U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M143(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M143(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M143() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f5, 4);
         }
    }
    template <typename T>
    void fill_f5(const std::vector<T>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f9, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f9(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f12, 4);
    }
    void layout_end_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f12, 4);
    }
    void fill_start_f12() { buf->get_fill_ptr(16); }
    void fill_end_f12()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M144 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M144(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M144(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M144() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M145 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M145(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M145(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M145() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M146 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M146(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M146(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M146() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M147 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 2049U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_start_f2 = 16779525U;
    static constexpr uint32_t header_end_f2   = 33556741U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M147(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M147(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M147() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M148 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M148(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M148(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M148() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M149 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 561U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M149(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M149(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M149() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M150 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1281U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M150(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M150(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M150() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M151 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 353U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M151(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M151(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M151() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M152 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M152(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M152(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M152() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M153 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M153(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M153(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M153() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M154 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1291U;
    static constexpr uint32_t header_for_f3 = 1633U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M154(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M154(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M154() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M155 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M155(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M155(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M155() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M156 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1104;
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1537U;
    static constexpr uint32_t header_for_f3 = 1841U;
    static constexpr uint32_t header_for_f4 = 2561U;
    static constexpr uint32_t header_for_f5 = 2827U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M156(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M156(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M156() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M157 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1797U;
    static constexpr uint32_t header_start_f2 = 16779013U;
    static constexpr uint32_t header_end_f2   = 33556229U;
    static constexpr uint32_t header_for_f3 = 2049U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M157(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M157(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M157() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M158 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 779U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M158(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M158(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M158() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M159 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M159(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M159(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M159() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M160 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;
    static constexpr uint32_t header_for_f4 = 1547U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M160(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M160(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M160() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M161 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1120;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2081U;
    static constexpr uint32_t header_for_f6 = 2657U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M161(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M161(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M161() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M162 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M162(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M162(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M162() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M163 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301168;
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
    static constexpr uint32_t header_for_f9 = 4353U;
    static constexpr uint32_t header_for_f10 = 4609U;
    static constexpr uint32_t header_for_f11 = 4897U;
    static constexpr uint32_t header_for_f12 = 5387U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M163(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M163(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M163() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f8(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f8, 4);
         }
    }
    template <typename T>
    void fill_f8(const std::vector<T>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M164 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201088;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M164(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M164(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M164() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M165 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 2565U;
    static constexpr uint32_t header_start_f1 = 16779781U;
    static constexpr uint32_t header_end_f1   = 33556997U;
    static constexpr uint32_t header_for_f2 = 3329U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M165(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M165(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M165() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M166 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 779U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M166(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M166(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M166() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f3, 4);
         }
    }
    void fill_f3(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M167 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 523U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M167(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M167(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M167() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M168 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 1793U;
    static constexpr uint32_t header_for_f2 = 2053U;
    static constexpr uint32_t header_start_f2 = 16779269U;
    static constexpr uint32_t header_end_f2   = 33556485U;
    static constexpr uint32_t header_for_f3 = 2401U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M168(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M168(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M168() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M169 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301136;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M169(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M169(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M169() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f9, 4);
    }
    void layout_end_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f9, 4);
    }
    void fill_start_f9() { buf->get_fill_ptr(16); }
    void fill_end_f9()   { buf->get_fill_ptr(16); }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M170 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M170(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M170(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M170() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M171 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M171(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M171(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M171() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M172 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301104;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M172(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M172(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M172() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M173 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M173(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M173(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M173() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M174 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M174(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M174(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M174() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M175 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M175(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M175(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M175() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M176 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301104;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M176(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M176(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M176() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M177 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 779U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M177(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M177(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M177() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M178 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M178(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M178(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M178() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M179 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401152;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M179(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M179(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M179() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f6, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f12, 4);
    }
    void layout_end_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f12, 4);
    }
    void fill_start_f12() { buf->get_fill_ptr(16); }
    void fill_end_f12()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M180 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M180(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M180(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M180() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M181 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101024;
    static constexpr uint32_t header_for_f1 = 261U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M181(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M181(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M181() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f1(s); }
    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f1(s); }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M182 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M182(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M182(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M182() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M183 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401056;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M183(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M183(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M183() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f6, 4);
         }
    }
    void fill_f6(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M184 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 2081U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M184(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M184(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M184() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M185 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 1803U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M185(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M185(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M185() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M186 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M186(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M186(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M186() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M187 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201136;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M187(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M187(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M187() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M188 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M188(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M188(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M188() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M189 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101104;
    static constexpr uint32_t header_for_f1 = 1281U;
    static constexpr uint32_t header_for_f2 = 1541U;
    static constexpr uint32_t header_start_f2 = 16778757U;
    static constexpr uint32_t header_end_f2   = 33555973U;
    static constexpr uint32_t header_for_f3 = 1825U;
    static constexpr uint32_t header_for_f4 = 2081U;
    static constexpr uint32_t header_for_f5 = 2353U;
    static constexpr uint32_t header_for_f6 = 2593U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M189(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M189(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M189() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M190 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1547U;
    static constexpr uint32_t header_for_f5 = 2049U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M190(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M190(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M190() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M191 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M191(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M191(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M191() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M192 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M192(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M192(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M192() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M193 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M193(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M193(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M193() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f11() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f11, 4);
    }
    void layout_end_f11() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f11, 4);
    }
    void fill_start_f11() { buf->get_fill_ptr(16); }
    void fill_end_f11()   { buf->get_fill_ptr(16); }
    void layout_start_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f12, 4);
    }
    void layout_end_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f12, 4);
    }
    void fill_start_f12() { buf->get_fill_ptr(16); }
    void fill_end_f12()   { buf->get_fill_ptr(16); }
    void layout_f13() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f13, 4);
    }
    void fill_f13(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f14() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f14, 4);
    }
    void layout_end_f14() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f14, 4);
    }
    void fill_start_f14() { buf->get_fill_ptr(16); }
    void fill_end_f14()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M194 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M194(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M194(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M194() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M195 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M195(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M195(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M195() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M196 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M196(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M196(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M196() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M197 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501040;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M197(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M197(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M197() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M198 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_f1 = 1285U;
    static constexpr uint32_t header_for_f2 = 2053U;
    static constexpr uint32_t header_start_f2 = 16779269U;
    static constexpr uint32_t header_end_f2   = 33556485U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M198(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M198(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M198() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M199 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 801U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M199(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M199(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M199() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M200 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 1313U;
    static constexpr uint32_t header_for_f2 = 1841U;
    static constexpr uint32_t header_for_f3 = 2053U;
    static constexpr uint32_t header_start_f3 = 16779269U;
    static constexpr uint32_t header_end_f3   = 33556485U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M200(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M200(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M200() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M201 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 773U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M201(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M201(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M201() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f2(s); }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f2(s); }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M202 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M202(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M202(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M202() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M203 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1121U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M203(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M203(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M203() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M204 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301104;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M204(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M204(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M204() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f3(s); }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f3(s); }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M205 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1104;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1073U;
    static constexpr uint32_t header_for_f5 = 1537U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M205(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M205(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M205() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M206 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201072;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_start_f3 = 16778757U;
    static constexpr uint32_t header_end_f3   = 33555973U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_start_f4 = 16779013U;
    static constexpr uint32_t header_end_f4   = 33556229U;
    static constexpr uint32_t header_for_f5 = 2561U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M206(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M206(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M206() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M207 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 1281U;
    static constexpr uint32_t header_for_f3 = 1793U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M207(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M207(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M207() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M208 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101104;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1793U;
    static constexpr uint32_t header_for_f6 = 2081U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M208(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M208(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M208() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M209 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_start_f2 = 16779525U;
    static constexpr uint32_t header_end_f2   = 33556741U;
    static constexpr uint32_t header_for_f3 = 2561U;
    static constexpr uint32_t header_for_f4 = 4129U;
    static constexpr uint32_t header_for_f5 = 4449U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M209(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M209(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M209() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M210 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 2561U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M210(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M210(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M210() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M211 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1281U;
    static constexpr uint32_t header_for_f5 = 1537U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M211(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M211(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M211() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M212 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 2561U;
    static constexpr uint32_t header_for_f2 = 2821U;
    static constexpr uint32_t header_for_f3 = 3333U;
    static constexpr uint32_t header_start_f3 = 16780549U;
    static constexpr uint32_t header_end_f3   = 33557765U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M212(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M212(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M212() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M213 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_start_f1 = 16777989U;
    static constexpr uint32_t header_end_f1   = 33555205U;
    static constexpr uint32_t header_for_f2 = 2401U;
    static constexpr uint32_t header_for_f3 = 2561U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M213(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M213(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M213() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M214 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M214(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M214(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M214() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M215 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201152;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M215(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M215(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M215() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f7, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M216 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401040;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M216(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M216(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M216() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M217 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M217(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M217(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M217() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M218 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M218(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M218(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M218() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M219 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 267U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M219(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M219(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M219() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M220 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M220(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M220(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M220() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M221 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1537U;
    static constexpr uint32_t header_for_f5 = 1825U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M221(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M221(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M221() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M222 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101136;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1537U;
    static constexpr uint32_t header_for_f6 = 1797U;
    static constexpr uint32_t header_for_f7 = 2097U;
    static constexpr uint32_t header_for_f8 = 2305U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M222(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M222(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M222() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f6, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M223 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 801136;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M223(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M223(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M223() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f10, 4);
    }
    void layout_end_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f10, 4);
    }
    void fill_start_f10() { buf->get_fill_ptr(16); }
    void fill_end_f10()   { buf->get_fill_ptr(16); }
    void layout_start_f11() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f11, 4);
    }
    void layout_end_f11() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f11, 4);
    }
    void fill_start_f11() { buf->get_fill_ptr(16); }
    void fill_end_f11()   { buf->get_fill_ptr(16); }
    void layout_start_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f12, 4);
    }
    void layout_end_f12() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f12, 4);
    }
    void fill_start_f12() { buf->get_fill_ptr(16); }
    void fill_end_f12()   { buf->get_fill_ptr(16); }
    void layout_start_f13() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f13, 4);
    }
    void layout_end_f13() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f13, 4);
    }
    void fill_start_f13() { buf->get_fill_ptr(16); }
    void fill_end_f13()   { buf->get_fill_ptr(16); }
    void layout_f14() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f14, 4);
    }
    void fill_f14(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f15(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f15, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f15(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M224 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M224(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M224(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M224() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M225 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 523U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M225(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M225(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M225() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M226 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201072;
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1291U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2065U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M226(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M226(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M226() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f1(s); }
    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f1(s); }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M227 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201120;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M227(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M227(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M227() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M228 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1104;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1035U;
    static constexpr uint32_t header_for_f4 = 1633U;
    static constexpr uint32_t header_for_f5 = 1803U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M228(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M228(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M228() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M229 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 609U;
    static constexpr uint32_t header_for_f2 = 771U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M229(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M229(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M229() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(double v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M230 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 353U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M230(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M230(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M230() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M231 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 259U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M231(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M231(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M231() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(double v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M232 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301056;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M232(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M232(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M232() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M233 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 779U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M233(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M233(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M233() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M234 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301088;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M234(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M234(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M234() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f3(s); }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f3(s); }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M235 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M235(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M235(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M235() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f1, 4);
         }
    }
    void fill_f1(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M236 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M236(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M236(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M236() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M237 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M237(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M237(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M237() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M238 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401152;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M238(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M238(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M238() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f7, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f12(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f12, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f12(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M239 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M239(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M239(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M239() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M240 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    static constexpr uint32_t header_for_f4 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M240(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M240(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M240() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M241 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M241(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M241(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M241() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M242 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_start_f1 = 16778757U;
    static constexpr uint32_t header_end_f1   = 33555973U;
    static constexpr uint32_t header_for_f2 = 2305U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M242(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M242(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M242() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M243 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1547U;
    static constexpr uint32_t header_for_f3 = 2305U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;
    static constexpr uint32_t header_for_f5 = 2849U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M243(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M243(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M243() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M244 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201072;
    static constexpr uint32_t header_for_f1 = 1313U;
    static constexpr uint32_t header_for_f2 = 1793U;
    static constexpr uint32_t header_for_f3 = 2049U;
    static constexpr uint32_t header_for_f4 = 3589U;
    static constexpr uint32_t header_start_f4 = 16780805U;
    static constexpr uint32_t header_end_f4   = 33558021U;
    static constexpr uint32_t header_for_f5 = 3845U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M244(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M244(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M244() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M245 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1291U;
    static constexpr uint32_t header_for_f4 = 1541U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M245(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M245(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M245() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M246 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1120;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 817U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 2081U;
    static constexpr uint32_t header_for_f5 = 4897U;
    static constexpr uint32_t header_for_f6 = 5377U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M246(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M246(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M246() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M247 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 801U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M247(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M247(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M247() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f3, 4);
         }
    }
    template <typename T>
    void fill_f3(const std::vector<T>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M248 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 1057U;
    static constexpr uint32_t header_for_f2 = 1291U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M248(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M248(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M248() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M249 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M249(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M249(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M249() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M250 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1088;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 1825U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M250(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M250(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M250() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M251 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1088;
    static constexpr uint32_t header_for_f1 = 1841U;
    static constexpr uint32_t header_for_f2 = 2305U;
    static constexpr uint32_t header_for_f3 = 2561U;
    static constexpr uint32_t header_for_f4 = 2827U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M251(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M251(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M251() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M252 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M252(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M252(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M252() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f4, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f4(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f10, 4);
    }
    void layout_end_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f10, 4);
    }
    void fill_start_f10() { buf->get_fill_ptr(16); }
    void fill_end_f10()   { buf->get_fill_ptr(16); }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f13() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f13, 4);
    }
    void layout_end_f13() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f13, 4);
    }
    void fill_start_f13() { buf->get_fill_ptr(16); }
    void fill_end_f13()   { buf->get_fill_ptr(16); }
    void layout_f14() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f14, 4);
    }
    void fill_f14(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M253 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1121U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M253(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M253(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M253() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M254 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 1025U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    static constexpr uint32_t header_for_f3 = 1585U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M254(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M254(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M254() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M255 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M255(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M255(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M255() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M256 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301088;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 779U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2049U;
    static constexpr uint32_t header_for_f7 = 2309U;
    static constexpr uint32_t header_start_f7 = 16779525U;
    static constexpr uint32_t header_end_f7   = 33556741U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M256(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M256(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M256() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f6(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f6, 4);
         }
    }
    template <typename T>
    void fill_f6(const std::vector<T>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_start_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f7, 4);
    }
    void layout_end_f7() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f7, 4);
    }
    void fill_start_f7() { buf->get_fill_ptr(16); }
    void fill_end_f7()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M257 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M257(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M257(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M257() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f2, 4);
         }
    }
    template <typename T>
    void fill_f2(const std::vector<T>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M258 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_start_f4 = 16778501U;
    static constexpr uint32_t header_end_f4   = 33555717U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M258(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M258(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M258() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M259 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 2145U;
    static constexpr uint32_t header_for_f5 = 2315U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M259(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M259(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M259() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M260 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201136;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M260(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M260(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M260() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f9, 4);
    }
    void layout_end_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f9, 4);
    }
    void fill_start_f9() { buf->get_fill_ptr(16); }
    void fill_end_f9()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M261 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1281U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M261(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M261(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M261() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M262 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 769U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M262(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M262(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M262() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M263 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M263(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M263(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M263() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f8, 4);
    }
    void layout_end_f8() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f8, 4);
    }
    void fill_start_f8() { buf->get_fill_ptr(16); }
    void fill_end_f8()   { buf->get_fill_ptr(16); }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f10, 4);
    }
    void layout_end_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f10, 4);
    }
    void fill_start_f10() { buf->get_fill_ptr(16); }
    void fill_end_f10()   { buf->get_fill_ptr(16); }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f13() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f13, 4);
    }
    void fill_f13(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M264 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 1797U;
    static constexpr uint32_t header_start_f1 = 16779013U;
    static constexpr uint32_t header_end_f1   = 33556229U;
    static constexpr uint32_t header_for_f2 = 2049U;
    static constexpr uint32_t header_for_f3 = 2315U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M264(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M264(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M264() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M265 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101072;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1793U;
    static constexpr uint32_t header_for_f4 = 2565U;
    static constexpr uint32_t header_start_f4 = 16779781U;
    static constexpr uint32_t header_end_f4   = 33556997U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M265(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M265(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M265() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M266 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M266(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M266(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M266() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M267 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1035U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M267(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M267(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M267() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M268 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 259U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 801U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M268(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M268(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M268() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M269 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201072;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    static constexpr uint32_t header_for_f3 = 1281U;
    static constexpr uint32_t header_for_f4 = 3339U;
    static constexpr uint32_t header_for_f5 = 3589U;
    static constexpr uint32_t header_start_f5 = 16780805U;
    static constexpr uint32_t header_end_f5   = 33558021U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M269(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M269(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M269() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f5, 4);
    }
    void layout_end_f5() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f5, 4);
    }
    void fill_start_f5() { buf->get_fill_ptr(16); }
    void fill_end_f5()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M270 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1281U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M270(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M270(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M270() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M271 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M271(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M271(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M271() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M272 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101072;
    static constexpr uint32_t header_for_f1 = 523U;
    static constexpr uint32_t header_for_f2 = 769U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 2315U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M272(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M272(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M272() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M273 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101120;
    static constexpr uint32_t header_for_f1 = 1035U;
    static constexpr uint32_t header_for_f2 = 2657U;
    static constexpr uint32_t header_for_f3 = 2817U;
    static constexpr uint32_t header_for_f4 = 3329U;
    static constexpr uint32_t header_for_f5 = 3873U;
    static constexpr uint32_t header_for_f6 = 4101U;
    static constexpr uint32_t header_start_f6 = 16781317U;
    static constexpr uint32_t header_end_f6   = 33558533U;
    static constexpr uint32_t header_for_f7 = 4619U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M273(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M273(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M273() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M274 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 1797U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_start_f2 = 16779525U;
    static constexpr uint32_t header_end_f2   = 33556741U;
    static constexpr uint32_t header_for_f3 = 2593U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M274(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M274(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M274() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f1(s); }
    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f1(s); }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M275 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201168;
    static constexpr uint32_t header_for_f1 = 257U;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M275(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M275(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M275() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f1, 4);
         }
    }
    template <typename T>
    void fill_f1(const std::vector<T>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M276 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M276(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M276(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M276() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f8, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f8(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M277 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1088;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1377U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M277(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M277(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M277() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M278 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M278(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M278(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M278() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M279 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M279(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M279(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M279() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M280 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1291U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M280(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M280(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M280() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f1, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f1(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M281 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401168;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M281(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M281(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M281() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f7, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f7(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f10, 4);
    }
    void layout_end_f10() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f10, 4);
    }
    void fill_start_f10() { buf->get_fill_ptr(16); }
    void fill_end_f10()   { buf->get_fill_ptr(16); }
    void layout_f11() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f11, 4);
    }
    void fill_f11(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f13() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f13, 4);
    }
    void fill_f13(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M282 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301072;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M282(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M282(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M282() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M283 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 513U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M283(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M283(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M283() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M284 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1136;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 1537U;
    static constexpr uint32_t header_for_f3 = 3361U;
    static constexpr uint32_t header_for_f4 = 3889U;
    static constexpr uint32_t header_for_f5 = 4097U;
    static constexpr uint32_t header_for_f6 = 5889U;
    static constexpr uint32_t header_for_f7 = 6145U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M284(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M284(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M284() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M285 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 273U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M285(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M285(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M285() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f3(s); }
    void layout_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f3, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f3(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f3(s); }
    void fill_f3(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M286 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1121U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M286(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M286(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M286() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M287 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1281U;
    static constexpr uint32_t header_for_f5 = 1569U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M287(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M287(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M287() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M288 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1184;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M288(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M288(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M288() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M289 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 257U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M289(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M289(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M289() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M290 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101152;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M290(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M290(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M290() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f9, 4);
    }
    void layout_end_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f9, 4);
    }
    void fill_start_f9() { buf->get_fill_ptr(16); }
    void fill_end_f9()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M291 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101152;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 785U;
    static constexpr uint32_t header_for_f4 = 1057U;
    static constexpr uint32_t header_for_f5 = 1291U;
    static constexpr uint32_t header_for_f6 = 1541U;
    static constexpr uint32_t header_for_f7 = 1793U;
    static constexpr uint32_t header_for_f8 = 2049U;
    static constexpr uint32_t header_for_f9 = 2827U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M291(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M291(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M291() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f6(s); }
    void layout_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f6, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f6(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f6(s); }
    void fill_f6(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M292 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1035U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M292(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M292(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M292() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M293 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_start_f3 = 16778757U;
    static constexpr uint32_t header_end_f3   = 33555973U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M293(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M293(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M293() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M294 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M294(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M294(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M294() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M295 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 1285U;
    static constexpr uint32_t header_start_f3 = 16778501U;
    static constexpr uint32_t header_end_f3   = 33555717U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1793U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M295(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M295(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M295() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f2, 4);
         }
    }
    void fill_f2(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M296 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M296(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M296(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M296() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M297 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301136;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M297(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M297(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M297() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f4, 4);
    }
    void layout_end_f4() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f4, 4);
    }
    void fill_start_f4() { buf->get_fill_ptr(16); }
    void fill_end_f4()   { buf->get_fill_ptr(16); }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_start_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f9, 4);
    }
    void layout_end_f9() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f9, 4);
    }
    void fill_start_f9() { buf->get_fill_ptr(16); }
    void fill_end_f9()   { buf->get_fill_ptr(16); }
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M298 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 1537U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M298(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M298(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M298() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f2, 4);
         }
    }
    void fill_f2(const std::vector<int64_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 8);
        }
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M299 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 517U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M299(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M299(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M299() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(const std::vector<std::string>& vals) { for(const auto& s : vals) layout_f2(s); }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::vector<std::string>& vals) { for(const auto& s : vals) fill_f2(s); }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
};
class FPGA_Friendly_M300 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101024;
    static constexpr uint32_t header_for_f1 = 523U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M300(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M300(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M300() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f1, 4);
         }
    }
    void fill_f1(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M301 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 609U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_start_f3 = 16778757U;
    static constexpr uint32_t header_end_f3   = 33555973U;
    static constexpr uint32_t header_for_f4 = 1825U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M301(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M301(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M301() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f1, 4);
         }
    }
    void fill_f1(const std::vector<float>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M302 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401072;
    static constexpr uint32_t header_for_f1 = 779U;
    static constexpr uint32_t header_for_f2 = 2309U;
    static constexpr uint32_t header_for_f3 = 2561U;
    static constexpr uint32_t header_for_f4 = 2817U;
    static constexpr uint32_t header_for_f5 = 3845U;
    static constexpr uint32_t header_for_f6 = 4613U;
    static constexpr uint32_t header_start_f6 = 16781829U;
    static constexpr uint32_t header_end_f6   = 33559045U;
    static constexpr uint32_t header_for_f7 = 4865U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M302(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M302(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M302() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f2, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f2(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_f3(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f3, 4);
         }
    }
    void fill_f3(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->alloc_layout(16 + align);
        memset(p, 0, 16);
        memcpy(p, &header_for_f5, 4);
        uint32_t l32=(uint32_t)len; memcpy(p+4, &l32, 4);
    }
    void fill_f5(const std::string& s) {
        size_t len = s.size();
        size_t align = (len==0)?0:((len+15)/16)*16;
        uint8_t* p = buf->get_fill_ptr(16 + align);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void layout_start_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f6, 4);
    }
    void layout_end_f6() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f6, 4);
    }
    void fill_start_f6() { buf->get_fill_ptr(16); }
    void fill_end_f6()   { buf->get_fill_ptr(16); }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M303 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101088;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 2049U;
    static constexpr uint32_t header_for_f3 = 3585U;
    static constexpr uint32_t header_for_f4 = 3851U;
    static constexpr uint32_t header_for_f5 = 4129U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M303(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M303(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M303() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M304 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101120;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 769U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1313U;
    static constexpr uint32_t header_for_f6 = 1537U;
    static constexpr uint32_t header_for_f7 = 2081U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M304(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M304(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M304() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M305 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M305(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M305(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M305() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M306 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_start_f3 = 16777989U;
    static constexpr uint32_t header_end_f3   = 33555205U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M306(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M306(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M306() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_start_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f3, 4);
    }
    void layout_end_f3() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f3, 4);
    }
    void fill_start_f3() { buf->get_fill_ptr(16); }
    void fill_end_f3()   { buf->get_fill_ptr(16); }
};
class FPGA_Friendly_M307 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 513U;
    static constexpr uint32_t header_for_f3 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M307(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M307(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M307() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M308 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 817U;
    static constexpr uint32_t header_for_f4 = 1025U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M308(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M308(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M308() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_start_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f1, 4);
    }
    void layout_end_f1() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f1, 4);
    }
    void fill_start_f1() { buf->get_fill_ptr(16); }
    void fill_end_f1()   { buf->get_fill_ptr(16); }
    void layout_start_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_start_f2, 4);
    }
    void layout_end_f2() {
        uint8_t* p = buf->alloc_layout(16);
        memset(p, 0, 16); memcpy(p, &header_end_f2, 4);
    }
    void fill_start_f2() { buf->get_fill_ptr(16); }
    void fill_end_f2()   { buf->get_fill_ptr(16); }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M309 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 545U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M309(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M309(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M309() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M310 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1168;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 523U;
    static constexpr uint32_t header_for_f3 = 779U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1585U;
    static constexpr uint32_t header_for_f6 = 1825U;
    static constexpr uint32_t header_for_f7 = 2049U;
    static constexpr uint32_t header_for_f8 = 3083U;
    static constexpr uint32_t header_for_f9 = 3361U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M310(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M310(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M310() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_f1() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f1, 4);
    }
    void fill_f1(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f3() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f3, 4);
    }
    void fill_f3(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(float v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};

// --------------------------------------------------------
// Auto-generated Setters (Appended)
// --------------------------------------------------------
#include "benchmark_data.h"

void run_layout_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_fill_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_layout_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_fill_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_layout_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_fill_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_layout_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw);
void run_fill_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw);
void run_layout_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw);
void run_fill_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw);
void run_layout_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw);
void run_fill_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw);
void run_layout_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw);
void run_fill_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw);
void run_layout_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw);
void run_fill_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw);
void run_layout_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw);
void run_fill_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw);
void run_layout_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw);
void run_fill_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw);
void run_layout_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw);
void run_fill_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw);
void run_layout_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw);
void run_fill_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw);
void run_layout_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw);
void run_fill_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw);
void run_layout_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw);
void run_fill_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw);
void run_layout_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw);
void run_fill_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw);
void run_layout_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw);
void run_fill_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw);
void run_layout_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw);
void run_fill_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw);
void run_layout_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw);
void run_fill_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw);
void run_layout_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw);
void run_fill_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw);
void run_layout_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw);
void run_fill_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw);
void run_layout_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw);
void run_fill_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw);
void run_layout_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw);
void run_fill_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw);
void run_layout_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw);
void run_fill_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw);
void run_layout_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw);
void run_fill_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw);
void run_layout_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw);
void run_fill_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw);
void run_layout_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw);
void run_fill_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw);
void run_layout_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw);
void run_fill_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw);
void run_layout_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw);
void run_fill_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw);
void run_layout_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw);
void run_fill_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw);
void run_layout_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw);
void run_fill_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw);
void run_layout_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw);
void run_fill_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw);
void run_layout_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw);
void run_fill_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw);
void run_layout_M33(FPGA_Friendly_M33& wrapper, const RawData_M33& raw);
void run_fill_M33(FPGA_Friendly_M33& wrapper, const RawData_M33& raw);
void run_layout_M34(FPGA_Friendly_M34& wrapper, const RawData_M34& raw);
void run_fill_M34(FPGA_Friendly_M34& wrapper, const RawData_M34& raw);
void run_layout_M35(FPGA_Friendly_M35& wrapper, const RawData_M35& raw);
void run_fill_M35(FPGA_Friendly_M35& wrapper, const RawData_M35& raw);
void run_layout_M36(FPGA_Friendly_M36& wrapper, const RawData_M36& raw);
void run_fill_M36(FPGA_Friendly_M36& wrapper, const RawData_M36& raw);
void run_layout_M37(FPGA_Friendly_M37& wrapper, const RawData_M37& raw);
void run_fill_M37(FPGA_Friendly_M37& wrapper, const RawData_M37& raw);
void run_layout_M38(FPGA_Friendly_M38& wrapper, const RawData_M38& raw);
void run_fill_M38(FPGA_Friendly_M38& wrapper, const RawData_M38& raw);
void run_layout_M39(FPGA_Friendly_M39& wrapper, const RawData_M39& raw);
void run_fill_M39(FPGA_Friendly_M39& wrapper, const RawData_M39& raw);
void run_layout_M40(FPGA_Friendly_M40& wrapper, const RawData_M40& raw);
void run_fill_M40(FPGA_Friendly_M40& wrapper, const RawData_M40& raw);
void run_layout_M41(FPGA_Friendly_M41& wrapper, const RawData_M41& raw);
void run_fill_M41(FPGA_Friendly_M41& wrapper, const RawData_M41& raw);
void run_layout_M42(FPGA_Friendly_M42& wrapper, const RawData_M42& raw);
void run_fill_M42(FPGA_Friendly_M42& wrapper, const RawData_M42& raw);
void run_layout_M43(FPGA_Friendly_M43& wrapper, const RawData_M43& raw);
void run_fill_M43(FPGA_Friendly_M43& wrapper, const RawData_M43& raw);
void run_layout_M44(FPGA_Friendly_M44& wrapper, const RawData_M44& raw);
void run_fill_M44(FPGA_Friendly_M44& wrapper, const RawData_M44& raw);
void run_layout_M45(FPGA_Friendly_M45& wrapper, const RawData_M45& raw);
void run_fill_M45(FPGA_Friendly_M45& wrapper, const RawData_M45& raw);
void run_layout_M46(FPGA_Friendly_M46& wrapper, const RawData_M46& raw);
void run_fill_M46(FPGA_Friendly_M46& wrapper, const RawData_M46& raw);
void run_layout_M47(FPGA_Friendly_M47& wrapper, const RawData_M47& raw);
void run_fill_M47(FPGA_Friendly_M47& wrapper, const RawData_M47& raw);
void run_layout_M48(FPGA_Friendly_M48& wrapper, const RawData_M48& raw);
void run_fill_M48(FPGA_Friendly_M48& wrapper, const RawData_M48& raw);
void run_layout_M49(FPGA_Friendly_M49& wrapper, const RawData_M49& raw);
void run_fill_M49(FPGA_Friendly_M49& wrapper, const RawData_M49& raw);
void run_layout_M50(FPGA_Friendly_M50& wrapper, const RawData_M50& raw);
void run_fill_M50(FPGA_Friendly_M50& wrapper, const RawData_M50& raw);
void run_layout_M51(FPGA_Friendly_M51& wrapper, const RawData_M51& raw);
void run_fill_M51(FPGA_Friendly_M51& wrapper, const RawData_M51& raw);
void run_layout_M52(FPGA_Friendly_M52& wrapper, const RawData_M52& raw);
void run_fill_M52(FPGA_Friendly_M52& wrapper, const RawData_M52& raw);
void run_layout_M53(FPGA_Friendly_M53& wrapper, const RawData_M53& raw);
void run_fill_M53(FPGA_Friendly_M53& wrapper, const RawData_M53& raw);
void run_layout_M54(FPGA_Friendly_M54& wrapper, const RawData_M54& raw);
void run_fill_M54(FPGA_Friendly_M54& wrapper, const RawData_M54& raw);
void run_layout_M55(FPGA_Friendly_M55& wrapper, const RawData_M55& raw);
void run_fill_M55(FPGA_Friendly_M55& wrapper, const RawData_M55& raw);
void run_layout_M56(FPGA_Friendly_M56& wrapper, const RawData_M56& raw);
void run_fill_M56(FPGA_Friendly_M56& wrapper, const RawData_M56& raw);
void run_layout_M57(FPGA_Friendly_M57& wrapper, const RawData_M57& raw);
void run_fill_M57(FPGA_Friendly_M57& wrapper, const RawData_M57& raw);
void run_layout_M58(FPGA_Friendly_M58& wrapper, const RawData_M58& raw);
void run_fill_M58(FPGA_Friendly_M58& wrapper, const RawData_M58& raw);
void run_layout_M59(FPGA_Friendly_M59& wrapper, const RawData_M59& raw);
void run_fill_M59(FPGA_Friendly_M59& wrapper, const RawData_M59& raw);
void run_layout_M60(FPGA_Friendly_M60& wrapper, const RawData_M60& raw);
void run_fill_M60(FPGA_Friendly_M60& wrapper, const RawData_M60& raw);
void run_layout_M61(FPGA_Friendly_M61& wrapper, const RawData_M61& raw);
void run_fill_M61(FPGA_Friendly_M61& wrapper, const RawData_M61& raw);
void run_layout_M62(FPGA_Friendly_M62& wrapper, const RawData_M62& raw);
void run_fill_M62(FPGA_Friendly_M62& wrapper, const RawData_M62& raw);
void run_layout_M63(FPGA_Friendly_M63& wrapper, const RawData_M63& raw);
void run_fill_M63(FPGA_Friendly_M63& wrapper, const RawData_M63& raw);
void run_layout_M64(FPGA_Friendly_M64& wrapper, const RawData_M64& raw);
void run_fill_M64(FPGA_Friendly_M64& wrapper, const RawData_M64& raw);
void run_layout_M65(FPGA_Friendly_M65& wrapper, const RawData_M65& raw);
void run_fill_M65(FPGA_Friendly_M65& wrapper, const RawData_M65& raw);
void run_layout_M66(FPGA_Friendly_M66& wrapper, const RawData_M66& raw);
void run_fill_M66(FPGA_Friendly_M66& wrapper, const RawData_M66& raw);
void run_layout_M67(FPGA_Friendly_M67& wrapper, const RawData_M67& raw);
void run_fill_M67(FPGA_Friendly_M67& wrapper, const RawData_M67& raw);
void run_layout_M68(FPGA_Friendly_M68& wrapper, const RawData_M68& raw);
void run_fill_M68(FPGA_Friendly_M68& wrapper, const RawData_M68& raw);
void run_layout_M69(FPGA_Friendly_M69& wrapper, const RawData_M69& raw);
void run_fill_M69(FPGA_Friendly_M69& wrapper, const RawData_M69& raw);
void run_layout_M70(FPGA_Friendly_M70& wrapper, const RawData_M70& raw);
void run_fill_M70(FPGA_Friendly_M70& wrapper, const RawData_M70& raw);
void run_layout_M71(FPGA_Friendly_M71& wrapper, const RawData_M71& raw);
void run_fill_M71(FPGA_Friendly_M71& wrapper, const RawData_M71& raw);
void run_layout_M72(FPGA_Friendly_M72& wrapper, const RawData_M72& raw);
void run_fill_M72(FPGA_Friendly_M72& wrapper, const RawData_M72& raw);
void run_layout_M73(FPGA_Friendly_M73& wrapper, const RawData_M73& raw);
void run_fill_M73(FPGA_Friendly_M73& wrapper, const RawData_M73& raw);
void run_layout_M74(FPGA_Friendly_M74& wrapper, const RawData_M74& raw);
void run_fill_M74(FPGA_Friendly_M74& wrapper, const RawData_M74& raw);
void run_layout_M75(FPGA_Friendly_M75& wrapper, const RawData_M75& raw);
void run_fill_M75(FPGA_Friendly_M75& wrapper, const RawData_M75& raw);
void run_layout_M76(FPGA_Friendly_M76& wrapper, const RawData_M76& raw);
void run_fill_M76(FPGA_Friendly_M76& wrapper, const RawData_M76& raw);
void run_layout_M77(FPGA_Friendly_M77& wrapper, const RawData_M77& raw);
void run_fill_M77(FPGA_Friendly_M77& wrapper, const RawData_M77& raw);
void run_layout_M78(FPGA_Friendly_M78& wrapper, const RawData_M78& raw);
void run_fill_M78(FPGA_Friendly_M78& wrapper, const RawData_M78& raw);
void run_layout_M79(FPGA_Friendly_M79& wrapper, const RawData_M79& raw);
void run_fill_M79(FPGA_Friendly_M79& wrapper, const RawData_M79& raw);
void run_layout_M80(FPGA_Friendly_M80& wrapper, const RawData_M80& raw);
void run_fill_M80(FPGA_Friendly_M80& wrapper, const RawData_M80& raw);
void run_layout_M81(FPGA_Friendly_M81& wrapper, const RawData_M81& raw);
void run_fill_M81(FPGA_Friendly_M81& wrapper, const RawData_M81& raw);
void run_layout_M82(FPGA_Friendly_M82& wrapper, const RawData_M82& raw);
void run_fill_M82(FPGA_Friendly_M82& wrapper, const RawData_M82& raw);
void run_layout_M83(FPGA_Friendly_M83& wrapper, const RawData_M83& raw);
void run_fill_M83(FPGA_Friendly_M83& wrapper, const RawData_M83& raw);
void run_layout_M84(FPGA_Friendly_M84& wrapper, const RawData_M84& raw);
void run_fill_M84(FPGA_Friendly_M84& wrapper, const RawData_M84& raw);
void run_layout_M85(FPGA_Friendly_M85& wrapper, const RawData_M85& raw);
void run_fill_M85(FPGA_Friendly_M85& wrapper, const RawData_M85& raw);
void run_layout_M86(FPGA_Friendly_M86& wrapper, const RawData_M86& raw);
void run_fill_M86(FPGA_Friendly_M86& wrapper, const RawData_M86& raw);
void run_layout_M87(FPGA_Friendly_M87& wrapper, const RawData_M87& raw);
void run_fill_M87(FPGA_Friendly_M87& wrapper, const RawData_M87& raw);
void run_layout_M88(FPGA_Friendly_M88& wrapper, const RawData_M88& raw);
void run_fill_M88(FPGA_Friendly_M88& wrapper, const RawData_M88& raw);
void run_layout_M89(FPGA_Friendly_M89& wrapper, const RawData_M89& raw);
void run_fill_M89(FPGA_Friendly_M89& wrapper, const RawData_M89& raw);
void run_layout_M90(FPGA_Friendly_M90& wrapper, const RawData_M90& raw);
void run_fill_M90(FPGA_Friendly_M90& wrapper, const RawData_M90& raw);
void run_layout_M91(FPGA_Friendly_M91& wrapper, const RawData_M91& raw);
void run_fill_M91(FPGA_Friendly_M91& wrapper, const RawData_M91& raw);
void run_layout_M92(FPGA_Friendly_M92& wrapper, const RawData_M92& raw);
void run_fill_M92(FPGA_Friendly_M92& wrapper, const RawData_M92& raw);
void run_layout_M93(FPGA_Friendly_M93& wrapper, const RawData_M93& raw);
void run_fill_M93(FPGA_Friendly_M93& wrapper, const RawData_M93& raw);
void run_layout_M94(FPGA_Friendly_M94& wrapper, const RawData_M94& raw);
void run_fill_M94(FPGA_Friendly_M94& wrapper, const RawData_M94& raw);
void run_layout_M95(FPGA_Friendly_M95& wrapper, const RawData_M95& raw);
void run_fill_M95(FPGA_Friendly_M95& wrapper, const RawData_M95& raw);
void run_layout_M96(FPGA_Friendly_M96& wrapper, const RawData_M96& raw);
void run_fill_M96(FPGA_Friendly_M96& wrapper, const RawData_M96& raw);
void run_layout_M97(FPGA_Friendly_M97& wrapper, const RawData_M97& raw);
void run_fill_M97(FPGA_Friendly_M97& wrapper, const RawData_M97& raw);
void run_layout_M98(FPGA_Friendly_M98& wrapper, const RawData_M98& raw);
void run_fill_M98(FPGA_Friendly_M98& wrapper, const RawData_M98& raw);
void run_layout_M99(FPGA_Friendly_M99& wrapper, const RawData_M99& raw);
void run_fill_M99(FPGA_Friendly_M99& wrapper, const RawData_M99& raw);
void run_layout_M100(FPGA_Friendly_M100& wrapper, const RawData_M100& raw);
void run_fill_M100(FPGA_Friendly_M100& wrapper, const RawData_M100& raw);
void run_layout_M101(FPGA_Friendly_M101& wrapper, const RawData_M101& raw);
void run_fill_M101(FPGA_Friendly_M101& wrapper, const RawData_M101& raw);
void run_layout_M102(FPGA_Friendly_M102& wrapper, const RawData_M102& raw);
void run_fill_M102(FPGA_Friendly_M102& wrapper, const RawData_M102& raw);
void run_layout_M103(FPGA_Friendly_M103& wrapper, const RawData_M103& raw);
void run_fill_M103(FPGA_Friendly_M103& wrapper, const RawData_M103& raw);
void run_layout_M104(FPGA_Friendly_M104& wrapper, const RawData_M104& raw);
void run_fill_M104(FPGA_Friendly_M104& wrapper, const RawData_M104& raw);
void run_layout_M105(FPGA_Friendly_M105& wrapper, const RawData_M105& raw);
void run_fill_M105(FPGA_Friendly_M105& wrapper, const RawData_M105& raw);
void run_layout_M106(FPGA_Friendly_M106& wrapper, const RawData_M106& raw);
void run_fill_M106(FPGA_Friendly_M106& wrapper, const RawData_M106& raw);
void run_layout_M107(FPGA_Friendly_M107& wrapper, const RawData_M107& raw);
void run_fill_M107(FPGA_Friendly_M107& wrapper, const RawData_M107& raw);
void run_layout_M108(FPGA_Friendly_M108& wrapper, const RawData_M108& raw);
void run_fill_M108(FPGA_Friendly_M108& wrapper, const RawData_M108& raw);
void run_layout_M109(FPGA_Friendly_M109& wrapper, const RawData_M109& raw);
void run_fill_M109(FPGA_Friendly_M109& wrapper, const RawData_M109& raw);
void run_layout_M110(FPGA_Friendly_M110& wrapper, const RawData_M110& raw);
void run_fill_M110(FPGA_Friendly_M110& wrapper, const RawData_M110& raw);
void run_layout_M111(FPGA_Friendly_M111& wrapper, const RawData_M111& raw);
void run_fill_M111(FPGA_Friendly_M111& wrapper, const RawData_M111& raw);
void run_layout_M112(FPGA_Friendly_M112& wrapper, const RawData_M112& raw);
void run_fill_M112(FPGA_Friendly_M112& wrapper, const RawData_M112& raw);
void run_layout_M113(FPGA_Friendly_M113& wrapper, const RawData_M113& raw);
void run_fill_M113(FPGA_Friendly_M113& wrapper, const RawData_M113& raw);
void run_layout_M114(FPGA_Friendly_M114& wrapper, const RawData_M114& raw);
void run_fill_M114(FPGA_Friendly_M114& wrapper, const RawData_M114& raw);
void run_layout_M115(FPGA_Friendly_M115& wrapper, const RawData_M115& raw);
void run_fill_M115(FPGA_Friendly_M115& wrapper, const RawData_M115& raw);
void run_layout_M116(FPGA_Friendly_M116& wrapper, const RawData_M116& raw);
void run_fill_M116(FPGA_Friendly_M116& wrapper, const RawData_M116& raw);
void run_layout_M117(FPGA_Friendly_M117& wrapper, const RawData_M117& raw);
void run_fill_M117(FPGA_Friendly_M117& wrapper, const RawData_M117& raw);
void run_layout_M118(FPGA_Friendly_M118& wrapper, const RawData_M118& raw);
void run_fill_M118(FPGA_Friendly_M118& wrapper, const RawData_M118& raw);
void run_layout_M119(FPGA_Friendly_M119& wrapper, const RawData_M119& raw);
void run_fill_M119(FPGA_Friendly_M119& wrapper, const RawData_M119& raw);
void run_layout_M120(FPGA_Friendly_M120& wrapper, const RawData_M120& raw);
void run_fill_M120(FPGA_Friendly_M120& wrapper, const RawData_M120& raw);
void run_layout_M121(FPGA_Friendly_M121& wrapper, const RawData_M121& raw);
void run_fill_M121(FPGA_Friendly_M121& wrapper, const RawData_M121& raw);
void run_layout_M122(FPGA_Friendly_M122& wrapper, const RawData_M122& raw);
void run_fill_M122(FPGA_Friendly_M122& wrapper, const RawData_M122& raw);
void run_layout_M123(FPGA_Friendly_M123& wrapper, const RawData_M123& raw);
void run_fill_M123(FPGA_Friendly_M123& wrapper, const RawData_M123& raw);
void run_layout_M124(FPGA_Friendly_M124& wrapper, const RawData_M124& raw);
void run_fill_M124(FPGA_Friendly_M124& wrapper, const RawData_M124& raw);
void run_layout_M125(FPGA_Friendly_M125& wrapper, const RawData_M125& raw);
void run_fill_M125(FPGA_Friendly_M125& wrapper, const RawData_M125& raw);
void run_layout_M126(FPGA_Friendly_M126& wrapper, const RawData_M126& raw);
void run_fill_M126(FPGA_Friendly_M126& wrapper, const RawData_M126& raw);
void run_layout_M127(FPGA_Friendly_M127& wrapper, const RawData_M127& raw);
void run_fill_M127(FPGA_Friendly_M127& wrapper, const RawData_M127& raw);
void run_layout_M128(FPGA_Friendly_M128& wrapper, const RawData_M128& raw);
void run_fill_M128(FPGA_Friendly_M128& wrapper, const RawData_M128& raw);
void run_layout_M129(FPGA_Friendly_M129& wrapper, const RawData_M129& raw);
void run_fill_M129(FPGA_Friendly_M129& wrapper, const RawData_M129& raw);
void run_layout_M130(FPGA_Friendly_M130& wrapper, const RawData_M130& raw);
void run_fill_M130(FPGA_Friendly_M130& wrapper, const RawData_M130& raw);
void run_layout_M131(FPGA_Friendly_M131& wrapper, const RawData_M131& raw);
void run_fill_M131(FPGA_Friendly_M131& wrapper, const RawData_M131& raw);
void run_layout_M132(FPGA_Friendly_M132& wrapper, const RawData_M132& raw);
void run_fill_M132(FPGA_Friendly_M132& wrapper, const RawData_M132& raw);
void run_layout_M133(FPGA_Friendly_M133& wrapper, const RawData_M133& raw);
void run_fill_M133(FPGA_Friendly_M133& wrapper, const RawData_M133& raw);
void run_layout_M134(FPGA_Friendly_M134& wrapper, const RawData_M134& raw);
void run_fill_M134(FPGA_Friendly_M134& wrapper, const RawData_M134& raw);
void run_layout_M135(FPGA_Friendly_M135& wrapper, const RawData_M135& raw);
void run_fill_M135(FPGA_Friendly_M135& wrapper, const RawData_M135& raw);
void run_layout_M136(FPGA_Friendly_M136& wrapper, const RawData_M136& raw);
void run_fill_M136(FPGA_Friendly_M136& wrapper, const RawData_M136& raw);
void run_layout_M137(FPGA_Friendly_M137& wrapper, const RawData_M137& raw);
void run_fill_M137(FPGA_Friendly_M137& wrapper, const RawData_M137& raw);
void run_layout_M138(FPGA_Friendly_M138& wrapper, const RawData_M138& raw);
void run_fill_M138(FPGA_Friendly_M138& wrapper, const RawData_M138& raw);
void run_layout_M139(FPGA_Friendly_M139& wrapper, const RawData_M139& raw);
void run_fill_M139(FPGA_Friendly_M139& wrapper, const RawData_M139& raw);
void run_layout_M140(FPGA_Friendly_M140& wrapper, const RawData_M140& raw);
void run_fill_M140(FPGA_Friendly_M140& wrapper, const RawData_M140& raw);
void run_layout_M141(FPGA_Friendly_M141& wrapper, const RawData_M141& raw);
void run_fill_M141(FPGA_Friendly_M141& wrapper, const RawData_M141& raw);
void run_layout_M142(FPGA_Friendly_M142& wrapper, const RawData_M142& raw);
void run_fill_M142(FPGA_Friendly_M142& wrapper, const RawData_M142& raw);
void run_layout_M143(FPGA_Friendly_M143& wrapper, const RawData_M143& raw);
void run_fill_M143(FPGA_Friendly_M143& wrapper, const RawData_M143& raw);
void run_layout_M144(FPGA_Friendly_M144& wrapper, const RawData_M144& raw);
void run_fill_M144(FPGA_Friendly_M144& wrapper, const RawData_M144& raw);
void run_layout_M145(FPGA_Friendly_M145& wrapper, const RawData_M145& raw);
void run_fill_M145(FPGA_Friendly_M145& wrapper, const RawData_M145& raw);
void run_layout_M146(FPGA_Friendly_M146& wrapper, const RawData_M146& raw);
void run_fill_M146(FPGA_Friendly_M146& wrapper, const RawData_M146& raw);
void run_layout_M147(FPGA_Friendly_M147& wrapper, const RawData_M147& raw);
void run_fill_M147(FPGA_Friendly_M147& wrapper, const RawData_M147& raw);
void run_layout_M148(FPGA_Friendly_M148& wrapper, const RawData_M148& raw);
void run_fill_M148(FPGA_Friendly_M148& wrapper, const RawData_M148& raw);
void run_layout_M149(FPGA_Friendly_M149& wrapper, const RawData_M149& raw);
void run_fill_M149(FPGA_Friendly_M149& wrapper, const RawData_M149& raw);
void run_layout_M150(FPGA_Friendly_M150& wrapper, const RawData_M150& raw);
void run_fill_M150(FPGA_Friendly_M150& wrapper, const RawData_M150& raw);
void run_layout_M151(FPGA_Friendly_M151& wrapper, const RawData_M151& raw);
void run_fill_M151(FPGA_Friendly_M151& wrapper, const RawData_M151& raw);
void run_layout_M152(FPGA_Friendly_M152& wrapper, const RawData_M152& raw);
void run_fill_M152(FPGA_Friendly_M152& wrapper, const RawData_M152& raw);
void run_layout_M153(FPGA_Friendly_M153& wrapper, const RawData_M153& raw);
void run_fill_M153(FPGA_Friendly_M153& wrapper, const RawData_M153& raw);
void run_layout_M154(FPGA_Friendly_M154& wrapper, const RawData_M154& raw);
void run_fill_M154(FPGA_Friendly_M154& wrapper, const RawData_M154& raw);
void run_layout_M155(FPGA_Friendly_M155& wrapper, const RawData_M155& raw);
void run_fill_M155(FPGA_Friendly_M155& wrapper, const RawData_M155& raw);
void run_layout_M156(FPGA_Friendly_M156& wrapper, const RawData_M156& raw);
void run_fill_M156(FPGA_Friendly_M156& wrapper, const RawData_M156& raw);
void run_layout_M157(FPGA_Friendly_M157& wrapper, const RawData_M157& raw);
void run_fill_M157(FPGA_Friendly_M157& wrapper, const RawData_M157& raw);
void run_layout_M158(FPGA_Friendly_M158& wrapper, const RawData_M158& raw);
void run_fill_M158(FPGA_Friendly_M158& wrapper, const RawData_M158& raw);
void run_layout_M159(FPGA_Friendly_M159& wrapper, const RawData_M159& raw);
void run_fill_M159(FPGA_Friendly_M159& wrapper, const RawData_M159& raw);
void run_layout_M160(FPGA_Friendly_M160& wrapper, const RawData_M160& raw);
void run_fill_M160(FPGA_Friendly_M160& wrapper, const RawData_M160& raw);
void run_layout_M161(FPGA_Friendly_M161& wrapper, const RawData_M161& raw);
void run_fill_M161(FPGA_Friendly_M161& wrapper, const RawData_M161& raw);
void run_layout_M162(FPGA_Friendly_M162& wrapper, const RawData_M162& raw);
void run_fill_M162(FPGA_Friendly_M162& wrapper, const RawData_M162& raw);
void run_layout_M163(FPGA_Friendly_M163& wrapper, const RawData_M163& raw);
void run_fill_M163(FPGA_Friendly_M163& wrapper, const RawData_M163& raw);
void run_layout_M164(FPGA_Friendly_M164& wrapper, const RawData_M164& raw);
void run_fill_M164(FPGA_Friendly_M164& wrapper, const RawData_M164& raw);
void run_layout_M165(FPGA_Friendly_M165& wrapper, const RawData_M165& raw);
void run_fill_M165(FPGA_Friendly_M165& wrapper, const RawData_M165& raw);
void run_layout_M166(FPGA_Friendly_M166& wrapper, const RawData_M166& raw);
void run_fill_M166(FPGA_Friendly_M166& wrapper, const RawData_M166& raw);
void run_layout_M167(FPGA_Friendly_M167& wrapper, const RawData_M167& raw);
void run_fill_M167(FPGA_Friendly_M167& wrapper, const RawData_M167& raw);
void run_layout_M168(FPGA_Friendly_M168& wrapper, const RawData_M168& raw);
void run_fill_M168(FPGA_Friendly_M168& wrapper, const RawData_M168& raw);
void run_layout_M169(FPGA_Friendly_M169& wrapper, const RawData_M169& raw);
void run_fill_M169(FPGA_Friendly_M169& wrapper, const RawData_M169& raw);
void run_layout_M170(FPGA_Friendly_M170& wrapper, const RawData_M170& raw);
void run_fill_M170(FPGA_Friendly_M170& wrapper, const RawData_M170& raw);
void run_layout_M171(FPGA_Friendly_M171& wrapper, const RawData_M171& raw);
void run_fill_M171(FPGA_Friendly_M171& wrapper, const RawData_M171& raw);
void run_layout_M172(FPGA_Friendly_M172& wrapper, const RawData_M172& raw);
void run_fill_M172(FPGA_Friendly_M172& wrapper, const RawData_M172& raw);
void run_layout_M173(FPGA_Friendly_M173& wrapper, const RawData_M173& raw);
void run_fill_M173(FPGA_Friendly_M173& wrapper, const RawData_M173& raw);
void run_layout_M174(FPGA_Friendly_M174& wrapper, const RawData_M174& raw);
void run_fill_M174(FPGA_Friendly_M174& wrapper, const RawData_M174& raw);
void run_layout_M175(FPGA_Friendly_M175& wrapper, const RawData_M175& raw);
void run_fill_M175(FPGA_Friendly_M175& wrapper, const RawData_M175& raw);
void run_layout_M176(FPGA_Friendly_M176& wrapper, const RawData_M176& raw);
void run_fill_M176(FPGA_Friendly_M176& wrapper, const RawData_M176& raw);
void run_layout_M177(FPGA_Friendly_M177& wrapper, const RawData_M177& raw);
void run_fill_M177(FPGA_Friendly_M177& wrapper, const RawData_M177& raw);
void run_layout_M178(FPGA_Friendly_M178& wrapper, const RawData_M178& raw);
void run_fill_M178(FPGA_Friendly_M178& wrapper, const RawData_M178& raw);
void run_layout_M179(FPGA_Friendly_M179& wrapper, const RawData_M179& raw);
void run_fill_M179(FPGA_Friendly_M179& wrapper, const RawData_M179& raw);
void run_layout_M180(FPGA_Friendly_M180& wrapper, const RawData_M180& raw);
void run_fill_M180(FPGA_Friendly_M180& wrapper, const RawData_M180& raw);
void run_layout_M181(FPGA_Friendly_M181& wrapper, const RawData_M181& raw);
void run_fill_M181(FPGA_Friendly_M181& wrapper, const RawData_M181& raw);
void run_layout_M182(FPGA_Friendly_M182& wrapper, const RawData_M182& raw);
void run_fill_M182(FPGA_Friendly_M182& wrapper, const RawData_M182& raw);
void run_layout_M183(FPGA_Friendly_M183& wrapper, const RawData_M183& raw);
void run_fill_M183(FPGA_Friendly_M183& wrapper, const RawData_M183& raw);
void run_layout_M184(FPGA_Friendly_M184& wrapper, const RawData_M184& raw);
void run_fill_M184(FPGA_Friendly_M184& wrapper, const RawData_M184& raw);
void run_layout_M185(FPGA_Friendly_M185& wrapper, const RawData_M185& raw);
void run_fill_M185(FPGA_Friendly_M185& wrapper, const RawData_M185& raw);
void run_layout_M186(FPGA_Friendly_M186& wrapper, const RawData_M186& raw);
void run_fill_M186(FPGA_Friendly_M186& wrapper, const RawData_M186& raw);
void run_layout_M187(FPGA_Friendly_M187& wrapper, const RawData_M187& raw);
void run_fill_M187(FPGA_Friendly_M187& wrapper, const RawData_M187& raw);
void run_layout_M188(FPGA_Friendly_M188& wrapper, const RawData_M188& raw);
void run_fill_M188(FPGA_Friendly_M188& wrapper, const RawData_M188& raw);
void run_layout_M189(FPGA_Friendly_M189& wrapper, const RawData_M189& raw);
void run_fill_M189(FPGA_Friendly_M189& wrapper, const RawData_M189& raw);
void run_layout_M190(FPGA_Friendly_M190& wrapper, const RawData_M190& raw);
void run_fill_M190(FPGA_Friendly_M190& wrapper, const RawData_M190& raw);
void run_layout_M191(FPGA_Friendly_M191& wrapper, const RawData_M191& raw);
void run_fill_M191(FPGA_Friendly_M191& wrapper, const RawData_M191& raw);
void run_layout_M192(FPGA_Friendly_M192& wrapper, const RawData_M192& raw);
void run_fill_M192(FPGA_Friendly_M192& wrapper, const RawData_M192& raw);
void run_layout_M193(FPGA_Friendly_M193& wrapper, const RawData_M193& raw);
void run_fill_M193(FPGA_Friendly_M193& wrapper, const RawData_M193& raw);
void run_layout_M194(FPGA_Friendly_M194& wrapper, const RawData_M194& raw);
void run_fill_M194(FPGA_Friendly_M194& wrapper, const RawData_M194& raw);
void run_layout_M195(FPGA_Friendly_M195& wrapper, const RawData_M195& raw);
void run_fill_M195(FPGA_Friendly_M195& wrapper, const RawData_M195& raw);
void run_layout_M196(FPGA_Friendly_M196& wrapper, const RawData_M196& raw);
void run_fill_M196(FPGA_Friendly_M196& wrapper, const RawData_M196& raw);
void run_layout_M197(FPGA_Friendly_M197& wrapper, const RawData_M197& raw);
void run_fill_M197(FPGA_Friendly_M197& wrapper, const RawData_M197& raw);
void run_layout_M198(FPGA_Friendly_M198& wrapper, const RawData_M198& raw);
void run_fill_M198(FPGA_Friendly_M198& wrapper, const RawData_M198& raw);
void run_layout_M199(FPGA_Friendly_M199& wrapper, const RawData_M199& raw);
void run_fill_M199(FPGA_Friendly_M199& wrapper, const RawData_M199& raw);
void run_layout_M200(FPGA_Friendly_M200& wrapper, const RawData_M200& raw);
void run_fill_M200(FPGA_Friendly_M200& wrapper, const RawData_M200& raw);
void run_layout_M201(FPGA_Friendly_M201& wrapper, const RawData_M201& raw);
void run_fill_M201(FPGA_Friendly_M201& wrapper, const RawData_M201& raw);
void run_layout_M202(FPGA_Friendly_M202& wrapper, const RawData_M202& raw);
void run_fill_M202(FPGA_Friendly_M202& wrapper, const RawData_M202& raw);
void run_layout_M203(FPGA_Friendly_M203& wrapper, const RawData_M203& raw);
void run_fill_M203(FPGA_Friendly_M203& wrapper, const RawData_M203& raw);
void run_layout_M204(FPGA_Friendly_M204& wrapper, const RawData_M204& raw);
void run_fill_M204(FPGA_Friendly_M204& wrapper, const RawData_M204& raw);
void run_layout_M205(FPGA_Friendly_M205& wrapper, const RawData_M205& raw);
void run_fill_M205(FPGA_Friendly_M205& wrapper, const RawData_M205& raw);
void run_layout_M206(FPGA_Friendly_M206& wrapper, const RawData_M206& raw);
void run_fill_M206(FPGA_Friendly_M206& wrapper, const RawData_M206& raw);
void run_layout_M207(FPGA_Friendly_M207& wrapper, const RawData_M207& raw);
void run_fill_M207(FPGA_Friendly_M207& wrapper, const RawData_M207& raw);
void run_layout_M208(FPGA_Friendly_M208& wrapper, const RawData_M208& raw);
void run_fill_M208(FPGA_Friendly_M208& wrapper, const RawData_M208& raw);
void run_layout_M209(FPGA_Friendly_M209& wrapper, const RawData_M209& raw);
void run_fill_M209(FPGA_Friendly_M209& wrapper, const RawData_M209& raw);
void run_layout_M210(FPGA_Friendly_M210& wrapper, const RawData_M210& raw);
void run_fill_M210(FPGA_Friendly_M210& wrapper, const RawData_M210& raw);
void run_layout_M211(FPGA_Friendly_M211& wrapper, const RawData_M211& raw);
void run_fill_M211(FPGA_Friendly_M211& wrapper, const RawData_M211& raw);
void run_layout_M212(FPGA_Friendly_M212& wrapper, const RawData_M212& raw);
void run_fill_M212(FPGA_Friendly_M212& wrapper, const RawData_M212& raw);
void run_layout_M213(FPGA_Friendly_M213& wrapper, const RawData_M213& raw);
void run_fill_M213(FPGA_Friendly_M213& wrapper, const RawData_M213& raw);
void run_layout_M214(FPGA_Friendly_M214& wrapper, const RawData_M214& raw);
void run_fill_M214(FPGA_Friendly_M214& wrapper, const RawData_M214& raw);
void run_layout_M215(FPGA_Friendly_M215& wrapper, const RawData_M215& raw);
void run_fill_M215(FPGA_Friendly_M215& wrapper, const RawData_M215& raw);
void run_layout_M216(FPGA_Friendly_M216& wrapper, const RawData_M216& raw);
void run_fill_M216(FPGA_Friendly_M216& wrapper, const RawData_M216& raw);
void run_layout_M217(FPGA_Friendly_M217& wrapper, const RawData_M217& raw);
void run_fill_M217(FPGA_Friendly_M217& wrapper, const RawData_M217& raw);
void run_layout_M218(FPGA_Friendly_M218& wrapper, const RawData_M218& raw);
void run_fill_M218(FPGA_Friendly_M218& wrapper, const RawData_M218& raw);
void run_layout_M219(FPGA_Friendly_M219& wrapper, const RawData_M219& raw);
void run_fill_M219(FPGA_Friendly_M219& wrapper, const RawData_M219& raw);
void run_layout_M220(FPGA_Friendly_M220& wrapper, const RawData_M220& raw);
void run_fill_M220(FPGA_Friendly_M220& wrapper, const RawData_M220& raw);
void run_layout_M221(FPGA_Friendly_M221& wrapper, const RawData_M221& raw);
void run_fill_M221(FPGA_Friendly_M221& wrapper, const RawData_M221& raw);
void run_layout_M222(FPGA_Friendly_M222& wrapper, const RawData_M222& raw);
void run_fill_M222(FPGA_Friendly_M222& wrapper, const RawData_M222& raw);
void run_layout_M223(FPGA_Friendly_M223& wrapper, const RawData_M223& raw);
void run_fill_M223(FPGA_Friendly_M223& wrapper, const RawData_M223& raw);
void run_layout_M224(FPGA_Friendly_M224& wrapper, const RawData_M224& raw);
void run_fill_M224(FPGA_Friendly_M224& wrapper, const RawData_M224& raw);
void run_layout_M225(FPGA_Friendly_M225& wrapper, const RawData_M225& raw);
void run_fill_M225(FPGA_Friendly_M225& wrapper, const RawData_M225& raw);
void run_layout_M226(FPGA_Friendly_M226& wrapper, const RawData_M226& raw);
void run_fill_M226(FPGA_Friendly_M226& wrapper, const RawData_M226& raw);
void run_layout_M227(FPGA_Friendly_M227& wrapper, const RawData_M227& raw);
void run_fill_M227(FPGA_Friendly_M227& wrapper, const RawData_M227& raw);
void run_layout_M228(FPGA_Friendly_M228& wrapper, const RawData_M228& raw);
void run_fill_M228(FPGA_Friendly_M228& wrapper, const RawData_M228& raw);
void run_layout_M229(FPGA_Friendly_M229& wrapper, const RawData_M229& raw);
void run_fill_M229(FPGA_Friendly_M229& wrapper, const RawData_M229& raw);
void run_layout_M230(FPGA_Friendly_M230& wrapper, const RawData_M230& raw);
void run_fill_M230(FPGA_Friendly_M230& wrapper, const RawData_M230& raw);
void run_layout_M231(FPGA_Friendly_M231& wrapper, const RawData_M231& raw);
void run_fill_M231(FPGA_Friendly_M231& wrapper, const RawData_M231& raw);
void run_layout_M232(FPGA_Friendly_M232& wrapper, const RawData_M232& raw);
void run_fill_M232(FPGA_Friendly_M232& wrapper, const RawData_M232& raw);
void run_layout_M233(FPGA_Friendly_M233& wrapper, const RawData_M233& raw);
void run_fill_M233(FPGA_Friendly_M233& wrapper, const RawData_M233& raw);
void run_layout_M234(FPGA_Friendly_M234& wrapper, const RawData_M234& raw);
void run_fill_M234(FPGA_Friendly_M234& wrapper, const RawData_M234& raw);
void run_layout_M235(FPGA_Friendly_M235& wrapper, const RawData_M235& raw);
void run_fill_M235(FPGA_Friendly_M235& wrapper, const RawData_M235& raw);
void run_layout_M236(FPGA_Friendly_M236& wrapper, const RawData_M236& raw);
void run_fill_M236(FPGA_Friendly_M236& wrapper, const RawData_M236& raw);
void run_layout_M237(FPGA_Friendly_M237& wrapper, const RawData_M237& raw);
void run_fill_M237(FPGA_Friendly_M237& wrapper, const RawData_M237& raw);
void run_layout_M238(FPGA_Friendly_M238& wrapper, const RawData_M238& raw);
void run_fill_M238(FPGA_Friendly_M238& wrapper, const RawData_M238& raw);
void run_layout_M239(FPGA_Friendly_M239& wrapper, const RawData_M239& raw);
void run_fill_M239(FPGA_Friendly_M239& wrapper, const RawData_M239& raw);
void run_layout_M240(FPGA_Friendly_M240& wrapper, const RawData_M240& raw);
void run_fill_M240(FPGA_Friendly_M240& wrapper, const RawData_M240& raw);
void run_layout_M241(FPGA_Friendly_M241& wrapper, const RawData_M241& raw);
void run_fill_M241(FPGA_Friendly_M241& wrapper, const RawData_M241& raw);
void run_layout_M242(FPGA_Friendly_M242& wrapper, const RawData_M242& raw);
void run_fill_M242(FPGA_Friendly_M242& wrapper, const RawData_M242& raw);
void run_layout_M243(FPGA_Friendly_M243& wrapper, const RawData_M243& raw);
void run_fill_M243(FPGA_Friendly_M243& wrapper, const RawData_M243& raw);
void run_layout_M244(FPGA_Friendly_M244& wrapper, const RawData_M244& raw);
void run_fill_M244(FPGA_Friendly_M244& wrapper, const RawData_M244& raw);
void run_layout_M245(FPGA_Friendly_M245& wrapper, const RawData_M245& raw);
void run_fill_M245(FPGA_Friendly_M245& wrapper, const RawData_M245& raw);
void run_layout_M246(FPGA_Friendly_M246& wrapper, const RawData_M246& raw);
void run_fill_M246(FPGA_Friendly_M246& wrapper, const RawData_M246& raw);
void run_layout_M247(FPGA_Friendly_M247& wrapper, const RawData_M247& raw);
void run_fill_M247(FPGA_Friendly_M247& wrapper, const RawData_M247& raw);
void run_layout_M248(FPGA_Friendly_M248& wrapper, const RawData_M248& raw);
void run_fill_M248(FPGA_Friendly_M248& wrapper, const RawData_M248& raw);
void run_layout_M249(FPGA_Friendly_M249& wrapper, const RawData_M249& raw);
void run_fill_M249(FPGA_Friendly_M249& wrapper, const RawData_M249& raw);
void run_layout_M250(FPGA_Friendly_M250& wrapper, const RawData_M250& raw);
void run_fill_M250(FPGA_Friendly_M250& wrapper, const RawData_M250& raw);
void run_layout_M251(FPGA_Friendly_M251& wrapper, const RawData_M251& raw);
void run_fill_M251(FPGA_Friendly_M251& wrapper, const RawData_M251& raw);
void run_layout_M252(FPGA_Friendly_M252& wrapper, const RawData_M252& raw);
void run_fill_M252(FPGA_Friendly_M252& wrapper, const RawData_M252& raw);
void run_layout_M253(FPGA_Friendly_M253& wrapper, const RawData_M253& raw);
void run_fill_M253(FPGA_Friendly_M253& wrapper, const RawData_M253& raw);
void run_layout_M254(FPGA_Friendly_M254& wrapper, const RawData_M254& raw);
void run_fill_M254(FPGA_Friendly_M254& wrapper, const RawData_M254& raw);
void run_layout_M255(FPGA_Friendly_M255& wrapper, const RawData_M255& raw);
void run_fill_M255(FPGA_Friendly_M255& wrapper, const RawData_M255& raw);
void run_layout_M256(FPGA_Friendly_M256& wrapper, const RawData_M256& raw);
void run_fill_M256(FPGA_Friendly_M256& wrapper, const RawData_M256& raw);
void run_layout_M257(FPGA_Friendly_M257& wrapper, const RawData_M257& raw);
void run_fill_M257(FPGA_Friendly_M257& wrapper, const RawData_M257& raw);
void run_layout_M258(FPGA_Friendly_M258& wrapper, const RawData_M258& raw);
void run_fill_M258(FPGA_Friendly_M258& wrapper, const RawData_M258& raw);
void run_layout_M259(FPGA_Friendly_M259& wrapper, const RawData_M259& raw);
void run_fill_M259(FPGA_Friendly_M259& wrapper, const RawData_M259& raw);
void run_layout_M260(FPGA_Friendly_M260& wrapper, const RawData_M260& raw);
void run_fill_M260(FPGA_Friendly_M260& wrapper, const RawData_M260& raw);
void run_layout_M261(FPGA_Friendly_M261& wrapper, const RawData_M261& raw);
void run_fill_M261(FPGA_Friendly_M261& wrapper, const RawData_M261& raw);
void run_layout_M262(FPGA_Friendly_M262& wrapper, const RawData_M262& raw);
void run_fill_M262(FPGA_Friendly_M262& wrapper, const RawData_M262& raw);
void run_layout_M263(FPGA_Friendly_M263& wrapper, const RawData_M263& raw);
void run_fill_M263(FPGA_Friendly_M263& wrapper, const RawData_M263& raw);
void run_layout_M264(FPGA_Friendly_M264& wrapper, const RawData_M264& raw);
void run_fill_M264(FPGA_Friendly_M264& wrapper, const RawData_M264& raw);
void run_layout_M265(FPGA_Friendly_M265& wrapper, const RawData_M265& raw);
void run_fill_M265(FPGA_Friendly_M265& wrapper, const RawData_M265& raw);
void run_layout_M266(FPGA_Friendly_M266& wrapper, const RawData_M266& raw);
void run_fill_M266(FPGA_Friendly_M266& wrapper, const RawData_M266& raw);
void run_layout_M267(FPGA_Friendly_M267& wrapper, const RawData_M267& raw);
void run_fill_M267(FPGA_Friendly_M267& wrapper, const RawData_M267& raw);
void run_layout_M268(FPGA_Friendly_M268& wrapper, const RawData_M268& raw);
void run_fill_M268(FPGA_Friendly_M268& wrapper, const RawData_M268& raw);
void run_layout_M269(FPGA_Friendly_M269& wrapper, const RawData_M269& raw);
void run_fill_M269(FPGA_Friendly_M269& wrapper, const RawData_M269& raw);
void run_layout_M270(FPGA_Friendly_M270& wrapper, const RawData_M270& raw);
void run_fill_M270(FPGA_Friendly_M270& wrapper, const RawData_M270& raw);
void run_layout_M271(FPGA_Friendly_M271& wrapper, const RawData_M271& raw);
void run_fill_M271(FPGA_Friendly_M271& wrapper, const RawData_M271& raw);
void run_layout_M272(FPGA_Friendly_M272& wrapper, const RawData_M272& raw);
void run_fill_M272(FPGA_Friendly_M272& wrapper, const RawData_M272& raw);
void run_layout_M273(FPGA_Friendly_M273& wrapper, const RawData_M273& raw);
void run_fill_M273(FPGA_Friendly_M273& wrapper, const RawData_M273& raw);
void run_layout_M274(FPGA_Friendly_M274& wrapper, const RawData_M274& raw);
void run_fill_M274(FPGA_Friendly_M274& wrapper, const RawData_M274& raw);
void run_layout_M275(FPGA_Friendly_M275& wrapper, const RawData_M275& raw);
void run_fill_M275(FPGA_Friendly_M275& wrapper, const RawData_M275& raw);
void run_layout_M276(FPGA_Friendly_M276& wrapper, const RawData_M276& raw);
void run_fill_M276(FPGA_Friendly_M276& wrapper, const RawData_M276& raw);
void run_layout_M277(FPGA_Friendly_M277& wrapper, const RawData_M277& raw);
void run_fill_M277(FPGA_Friendly_M277& wrapper, const RawData_M277& raw);
void run_layout_M278(FPGA_Friendly_M278& wrapper, const RawData_M278& raw);
void run_fill_M278(FPGA_Friendly_M278& wrapper, const RawData_M278& raw);
void run_layout_M279(FPGA_Friendly_M279& wrapper, const RawData_M279& raw);
void run_fill_M279(FPGA_Friendly_M279& wrapper, const RawData_M279& raw);
void run_layout_M280(FPGA_Friendly_M280& wrapper, const RawData_M280& raw);
void run_fill_M280(FPGA_Friendly_M280& wrapper, const RawData_M280& raw);
void run_layout_M281(FPGA_Friendly_M281& wrapper, const RawData_M281& raw);
void run_fill_M281(FPGA_Friendly_M281& wrapper, const RawData_M281& raw);
void run_layout_M282(FPGA_Friendly_M282& wrapper, const RawData_M282& raw);
void run_fill_M282(FPGA_Friendly_M282& wrapper, const RawData_M282& raw);
void run_layout_M283(FPGA_Friendly_M283& wrapper, const RawData_M283& raw);
void run_fill_M283(FPGA_Friendly_M283& wrapper, const RawData_M283& raw);
void run_layout_M284(FPGA_Friendly_M284& wrapper, const RawData_M284& raw);
void run_fill_M284(FPGA_Friendly_M284& wrapper, const RawData_M284& raw);
void run_layout_M285(FPGA_Friendly_M285& wrapper, const RawData_M285& raw);
void run_fill_M285(FPGA_Friendly_M285& wrapper, const RawData_M285& raw);
void run_layout_M286(FPGA_Friendly_M286& wrapper, const RawData_M286& raw);
void run_fill_M286(FPGA_Friendly_M286& wrapper, const RawData_M286& raw);
void run_layout_M287(FPGA_Friendly_M287& wrapper, const RawData_M287& raw);
void run_fill_M287(FPGA_Friendly_M287& wrapper, const RawData_M287& raw);
void run_layout_M288(FPGA_Friendly_M288& wrapper, const RawData_M288& raw);
void run_fill_M288(FPGA_Friendly_M288& wrapper, const RawData_M288& raw);
void run_layout_M289(FPGA_Friendly_M289& wrapper, const RawData_M289& raw);
void run_fill_M289(FPGA_Friendly_M289& wrapper, const RawData_M289& raw);
void run_layout_M290(FPGA_Friendly_M290& wrapper, const RawData_M290& raw);
void run_fill_M290(FPGA_Friendly_M290& wrapper, const RawData_M290& raw);
void run_layout_M291(FPGA_Friendly_M291& wrapper, const RawData_M291& raw);
void run_fill_M291(FPGA_Friendly_M291& wrapper, const RawData_M291& raw);
void run_layout_M292(FPGA_Friendly_M292& wrapper, const RawData_M292& raw);
void run_fill_M292(FPGA_Friendly_M292& wrapper, const RawData_M292& raw);
void run_layout_M293(FPGA_Friendly_M293& wrapper, const RawData_M293& raw);
void run_fill_M293(FPGA_Friendly_M293& wrapper, const RawData_M293& raw);
void run_layout_M294(FPGA_Friendly_M294& wrapper, const RawData_M294& raw);
void run_fill_M294(FPGA_Friendly_M294& wrapper, const RawData_M294& raw);
void run_layout_M295(FPGA_Friendly_M295& wrapper, const RawData_M295& raw);
void run_fill_M295(FPGA_Friendly_M295& wrapper, const RawData_M295& raw);
void run_layout_M296(FPGA_Friendly_M296& wrapper, const RawData_M296& raw);
void run_fill_M296(FPGA_Friendly_M296& wrapper, const RawData_M296& raw);
void run_layout_M297(FPGA_Friendly_M297& wrapper, const RawData_M297& raw);
void run_fill_M297(FPGA_Friendly_M297& wrapper, const RawData_M297& raw);
void run_layout_M298(FPGA_Friendly_M298& wrapper, const RawData_M298& raw);
void run_fill_M298(FPGA_Friendly_M298& wrapper, const RawData_M298& raw);
void run_layout_M299(FPGA_Friendly_M299& wrapper, const RawData_M299& raw);
void run_fill_M299(FPGA_Friendly_M299& wrapper, const RawData_M299& raw);
void run_layout_M300(FPGA_Friendly_M300& wrapper, const RawData_M300& raw);
void run_fill_M300(FPGA_Friendly_M300& wrapper, const RawData_M300& raw);
void run_layout_M301(FPGA_Friendly_M301& wrapper, const RawData_M301& raw);
void run_fill_M301(FPGA_Friendly_M301& wrapper, const RawData_M301& raw);
void run_layout_M302(FPGA_Friendly_M302& wrapper, const RawData_M302& raw);
void run_fill_M302(FPGA_Friendly_M302& wrapper, const RawData_M302& raw);
void run_layout_M303(FPGA_Friendly_M303& wrapper, const RawData_M303& raw);
void run_fill_M303(FPGA_Friendly_M303& wrapper, const RawData_M303& raw);
void run_layout_M304(FPGA_Friendly_M304& wrapper, const RawData_M304& raw);
void run_fill_M304(FPGA_Friendly_M304& wrapper, const RawData_M304& raw);
void run_layout_M305(FPGA_Friendly_M305& wrapper, const RawData_M305& raw);
void run_fill_M305(FPGA_Friendly_M305& wrapper, const RawData_M305& raw);
void run_layout_M306(FPGA_Friendly_M306& wrapper, const RawData_M306& raw);
void run_fill_M306(FPGA_Friendly_M306& wrapper, const RawData_M306& raw);
void run_layout_M307(FPGA_Friendly_M307& wrapper, const RawData_M307& raw);
void run_fill_M307(FPGA_Friendly_M307& wrapper, const RawData_M307& raw);
void run_layout_M308(FPGA_Friendly_M308& wrapper, const RawData_M308& raw);
void run_fill_M308(FPGA_Friendly_M308& wrapper, const RawData_M308& raw);
void run_layout_M309(FPGA_Friendly_M309& wrapper, const RawData_M309& raw);
void run_fill_M309(FPGA_Friendly_M309& wrapper, const RawData_M309& raw);
void run_layout_M310(FPGA_Friendly_M310& wrapper, const RawData_M310& raw);
void run_fill_M310(FPGA_Friendly_M310& wrapper, const RawData_M310& raw);

inline void run_layout_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M2 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M2(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M3 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M3(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M10 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M10(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M15 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M15(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
    wrapper.layout_f13();
    wrapper.layout_f14();
}

inline void run_layout_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2.size());
}

inline void run_layout_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M4 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M4(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M8 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M8(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M5 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M5(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M7 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M7(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M6 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M6(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M9 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M9(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M11 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M11(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M12 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M12(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M14 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M14(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
}

inline void run_layout_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M13 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M13(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
}

inline void run_layout_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M16 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M16(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M34 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M34(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M17 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M17(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M18 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M18(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M22 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M22(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
}

inline void run_layout_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M19 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M19(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
}

inline void run_layout_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M20 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M20(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M21 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M21(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11(raw.f11);
    wrapper.layout_f12();
}

inline void run_layout_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
}

inline void run_layout_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M23 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M23(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M24 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M24(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M25 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M25(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4(raw.f4);
}

inline void run_layout_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M26 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M26(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M27 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M27(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M28 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M28(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
}

inline void run_layout_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M29 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M29(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9(raw.f9.size());
    wrapper.layout_f10(raw.f10);
    wrapper.layout_f11();
}

inline void run_layout_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M30 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M30(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M33 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M33(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M31 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M31(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M32 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M32(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M33(FPGA_Friendly_M33& wrapper, const RawData_M33& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M34(FPGA_Friendly_M34& wrapper, const RawData_M34& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M35(FPGA_Friendly_M35& wrapper, const RawData_M35& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M36 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M36(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M63 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M63(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M65 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M65(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
    wrapper.layout_start_f13();
    FPGA_Friendly_M66 nested_f13(wrapper.get_curr_ptr(), 0);
    run_layout_M66(nested_f13, raw.f13);
    wrapper.layout_end_f13();
    wrapper.layout_f14();
}

inline void run_layout_M36(FPGA_Friendly_M36& wrapper, const RawData_M36& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M37 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M37(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M43 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M43(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M45 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M45(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M46 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M46(nested_f7, raw.f7);
    wrapper.layout_end_f7();
}

inline void run_layout_M37(FPGA_Friendly_M37& wrapper, const RawData_M37& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M38 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M38(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M38(FPGA_Friendly_M38& wrapper, const RawData_M38& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M39 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M39(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M40 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M40(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M39(FPGA_Friendly_M39& wrapper, const RawData_M39& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M40(FPGA_Friendly_M40& wrapper, const RawData_M40& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3(raw.f3);
    wrapper.layout_start_f4();
    FPGA_Friendly_M41 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M41(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
}

inline void run_layout_M41(FPGA_Friendly_M41& wrapper, const RawData_M41& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M42 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M42(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10(raw.f10);
}

inline void run_layout_M42(FPGA_Friendly_M42& wrapper, const RawData_M42& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M43(FPGA_Friendly_M43& wrapper, const RawData_M43& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M44 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M44(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M44(FPGA_Friendly_M44& wrapper, const RawData_M44& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M45(FPGA_Friendly_M45& wrapper, const RawData_M45& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M46(FPGA_Friendly_M46& wrapper, const RawData_M46& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M47 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M47(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
}

inline void run_layout_M47(FPGA_Friendly_M47& wrapper, const RawData_M47& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M48 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M48(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M49 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M49(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M62 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M62(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
}

inline void run_layout_M48(FPGA_Friendly_M48& wrapper, const RawData_M48& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M49(FPGA_Friendly_M49& wrapper, const RawData_M49& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M50 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M50(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M51 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M51(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M50(FPGA_Friendly_M50& wrapper, const RawData_M50& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M51(FPGA_Friendly_M51& wrapper, const RawData_M51& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M52 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M52(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M53 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M53(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M52(FPGA_Friendly_M52& wrapper, const RawData_M52& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8();
}

inline void run_layout_M53(FPGA_Friendly_M53& wrapper, const RawData_M53& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M54 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M54(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M54(FPGA_Friendly_M54& wrapper, const RawData_M54& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7(raw.f7.size());
    wrapper.layout_start_f8();
    FPGA_Friendly_M55 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M55(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_start_f10();
    FPGA_Friendly_M56 nested_f10(wrapper.get_curr_ptr(), 0);
    run_layout_M56(nested_f10, raw.f10);
    wrapper.layout_end_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
}

inline void run_layout_M55(FPGA_Friendly_M55& wrapper, const RawData_M55& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M56(FPGA_Friendly_M56& wrapper, const RawData_M56& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M57 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M57(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M57(FPGA_Friendly_M57& wrapper, const RawData_M57& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M58 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M58(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M58(FPGA_Friendly_M58& wrapper, const RawData_M58& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M59 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M59(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M59(FPGA_Friendly_M59& wrapper, const RawData_M59& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M60 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M60(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M60(FPGA_Friendly_M60& wrapper, const RawData_M60& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10(raw.f10);
    wrapper.layout_start_f11();
    FPGA_Friendly_M61 nested_f11(wrapper.get_curr_ptr(), 0);
    run_layout_M61(nested_f11, raw.f11);
    wrapper.layout_end_f11();
}

inline void run_layout_M61(FPGA_Friendly_M61& wrapper, const RawData_M61& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7();
    wrapper.layout_f8();
}

inline void run_layout_M62(FPGA_Friendly_M62& wrapper, const RawData_M62& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M63(FPGA_Friendly_M63& wrapper, const RawData_M63& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M64 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M64(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
}

inline void run_layout_M64(FPGA_Friendly_M64& wrapper, const RawData_M64& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M65(FPGA_Friendly_M65& wrapper, const RawData_M65& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M66(FPGA_Friendly_M66& wrapper, const RawData_M66& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M67 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M67(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M67(FPGA_Friendly_M67& wrapper, const RawData_M67& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M68(FPGA_Friendly_M68& wrapper, const RawData_M68& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M69 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M69(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_start_f9();
    FPGA_Friendly_M70 nested_f9(wrapper.get_curr_ptr(), 0);
    run_layout_M70(nested_f9, raw.f9);
    wrapper.layout_end_f9();
    wrapper.layout_f10(raw.f10);
    wrapper.layout_start_f11();
    FPGA_Friendly_M72 nested_f11(wrapper.get_curr_ptr(), 0);
    run_layout_M72(nested_f11, raw.f11);
    wrapper.layout_end_f11();
    wrapper.layout_start_f12();
    FPGA_Friendly_M100 nested_f12(wrapper.get_curr_ptr(), 0);
    run_layout_M100(nested_f12, raw.f12);
    wrapper.layout_end_f12();
    wrapper.layout_start_f13();
    FPGA_Friendly_M103 nested_f13(wrapper.get_curr_ptr(), 0);
    run_layout_M103(nested_f13, raw.f13);
    wrapper.layout_end_f13();
    wrapper.layout_f14(raw.f14.size());
    wrapper.layout_f15();
}

inline void run_layout_M69(FPGA_Friendly_M69& wrapper, const RawData_M69& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
}

inline void run_layout_M70(FPGA_Friendly_M70& wrapper, const RawData_M70& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M71 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M71(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M71(FPGA_Friendly_M71& wrapper, const RawData_M71& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M72(FPGA_Friendly_M72& wrapper, const RawData_M72& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M73 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M73(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M76 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M76(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M73(FPGA_Friendly_M73& wrapper, const RawData_M73& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M74 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M74(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M74(FPGA_Friendly_M74& wrapper, const RawData_M74& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M75 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M75(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4.size());
}

inline void run_layout_M75(FPGA_Friendly_M75& wrapper, const RawData_M75& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M76(FPGA_Friendly_M76& wrapper, const RawData_M76& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M77 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M77(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M78 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M78(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M99 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M99(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M77(FPGA_Friendly_M77& wrapper, const RawData_M77& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M78(FPGA_Friendly_M78& wrapper, const RawData_M78& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M79 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M79(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M91 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M91(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M92 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M92(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M94 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M94(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M97 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M97(nested_f7, raw.f7);
    wrapper.layout_end_f7();
}

inline void run_layout_M79(FPGA_Friendly_M79& wrapper, const RawData_M79& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M80 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M80(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M80(FPGA_Friendly_M80& wrapper, const RawData_M80& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M81 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M81(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M81(FPGA_Friendly_M81& wrapper, const RawData_M81& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M82 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M82(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M83 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M83(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7(raw.f7);
}

inline void run_layout_M82(FPGA_Friendly_M82& wrapper, const RawData_M82& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
}

inline void run_layout_M83(FPGA_Friendly_M83& wrapper, const RawData_M83& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M84 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M84(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M84(FPGA_Friendly_M84& wrapper, const RawData_M84& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M85 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M85(nested_f7, raw.f7);
    wrapper.layout_end_f7();
}

inline void run_layout_M85(FPGA_Friendly_M85& wrapper, const RawData_M85& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M86 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M86(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M86(FPGA_Friendly_M86& wrapper, const RawData_M86& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M87 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M87(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M87(FPGA_Friendly_M87& wrapper, const RawData_M87& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M88 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M88(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_start_f6();
    FPGA_Friendly_M90 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M90(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
}

inline void run_layout_M88(FPGA_Friendly_M88& wrapper, const RawData_M88& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M89 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M89(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M89(FPGA_Friendly_M89& wrapper, const RawData_M89& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M90(FPGA_Friendly_M90& wrapper, const RawData_M90& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M91(FPGA_Friendly_M91& wrapper, const RawData_M91& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M92(FPGA_Friendly_M92& wrapper, const RawData_M92& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M93 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M93(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M93(FPGA_Friendly_M93& wrapper, const RawData_M93& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M94(FPGA_Friendly_M94& wrapper, const RawData_M94& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M95 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M95(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M95(FPGA_Friendly_M95& wrapper, const RawData_M95& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M96 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M96(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
}

inline void run_layout_M96(FPGA_Friendly_M96& wrapper, const RawData_M96& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M97(FPGA_Friendly_M97& wrapper, const RawData_M97& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M98 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M98(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M98(FPGA_Friendly_M98& wrapper, const RawData_M98& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M99(FPGA_Friendly_M99& wrapper, const RawData_M99& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M100(FPGA_Friendly_M100& wrapper, const RawData_M100& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M101 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M101(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M101(FPGA_Friendly_M101& wrapper, const RawData_M101& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M102 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M102(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
}

inline void run_layout_M102(FPGA_Friendly_M102& wrapper, const RawData_M102& raw) {
    wrapper.layout_f1(raw.f1.size());
    wrapper.layout_f2();
}

inline void run_layout_M103(FPGA_Friendly_M103& wrapper, const RawData_M103& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M104(FPGA_Friendly_M104& wrapper, const RawData_M104& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M105 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M105(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M123 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M123(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6.size());
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M105(FPGA_Friendly_M105& wrapper, const RawData_M105& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M106 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M106(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
}

inline void run_layout_M106(FPGA_Friendly_M106& wrapper, const RawData_M106& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M107 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M107(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M122 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M122(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
}

inline void run_layout_M107(FPGA_Friendly_M107& wrapper, const RawData_M107& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M108 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M108(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M111 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M111(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M108(FPGA_Friendly_M108& wrapper, const RawData_M108& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M109 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M109(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M109(FPGA_Friendly_M109& wrapper, const RawData_M109& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M110 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M110(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
}

inline void run_layout_M110(FPGA_Friendly_M110& wrapper, const RawData_M110& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M111(FPGA_Friendly_M111& wrapper, const RawData_M111& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M112 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M112(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7();
}

inline void run_layout_M112(FPGA_Friendly_M112& wrapper, const RawData_M112& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M113 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M113(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M121 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M121(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M113(FPGA_Friendly_M113& wrapper, const RawData_M113& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M114 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M114(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M114(FPGA_Friendly_M114& wrapper, const RawData_M114& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M115 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M115(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M115(FPGA_Friendly_M115& wrapper, const RawData_M115& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M116 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M116(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M116(FPGA_Friendly_M116& wrapper, const RawData_M116& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M117 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M117(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M117(FPGA_Friendly_M117& wrapper, const RawData_M117& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M118 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M118(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M118(FPGA_Friendly_M118& wrapper, const RawData_M118& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_start_f2();
    FPGA_Friendly_M119 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M119(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M119(FPGA_Friendly_M119& wrapper, const RawData_M119& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M120 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M120(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
}

inline void run_layout_M120(FPGA_Friendly_M120& wrapper, const RawData_M120& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
}

inline void run_layout_M121(FPGA_Friendly_M121& wrapper, const RawData_M121& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M122(FPGA_Friendly_M122& wrapper, const RawData_M122& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
}

inline void run_layout_M123(FPGA_Friendly_M123& wrapper, const RawData_M123& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M124 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M124(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M124(FPGA_Friendly_M124& wrapper, const RawData_M124& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M125 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M125(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M127 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M127(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M125(FPGA_Friendly_M125& wrapper, const RawData_M125& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M126 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M126(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M126(FPGA_Friendly_M126& wrapper, const RawData_M126& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M127(FPGA_Friendly_M127& wrapper, const RawData_M127& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M128 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M128(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M128(FPGA_Friendly_M128& wrapper, const RawData_M128& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M129(FPGA_Friendly_M129& wrapper, const RawData_M129& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M130 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M130(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M131 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M131(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M157 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M157(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_start_f12();
    FPGA_Friendly_M160 nested_f12(wrapper.get_curr_ptr(), 0);
    run_layout_M160(nested_f12, raw.f12);
    wrapper.layout_end_f12();
    wrapper.layout_f13();
    wrapper.layout_f14();
}

inline void run_layout_M130(FPGA_Friendly_M130& wrapper, const RawData_M130& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M131(FPGA_Friendly_M131& wrapper, const RawData_M131& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M132 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M132(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M132(FPGA_Friendly_M132& wrapper, const RawData_M132& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M133 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M133(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M136 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M136(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M133(FPGA_Friendly_M133& wrapper, const RawData_M133& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M134 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M134(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6(raw.f6);
}

inline void run_layout_M134(FPGA_Friendly_M134& wrapper, const RawData_M134& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M135 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M135(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M135(FPGA_Friendly_M135& wrapper, const RawData_M135& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
}

inline void run_layout_M136(FPGA_Friendly_M136& wrapper, const RawData_M136& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M137 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M137(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M154 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M154(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M155 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M155(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_start_f10();
    FPGA_Friendly_M156 nested_f10(wrapper.get_curr_ptr(), 0);
    run_layout_M156(nested_f10, raw.f10);
    wrapper.layout_end_f10();
    wrapper.layout_f11();
}

inline void run_layout_M137(FPGA_Friendly_M137& wrapper, const RawData_M137& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M138 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M138(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M139 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M139(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M138(FPGA_Friendly_M138& wrapper, const RawData_M138& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M139(FPGA_Friendly_M139& wrapper, const RawData_M139& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M140 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M140(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M153 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M153(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M140(FPGA_Friendly_M140& wrapper, const RawData_M140& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M141 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M141(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3(raw.f3.size());
    wrapper.layout_start_f4();
    FPGA_Friendly_M151 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M151(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M152 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M152(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_f8();
}

inline void run_layout_M141(FPGA_Friendly_M141& wrapper, const RawData_M141& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M142 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M142(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M142(FPGA_Friendly_M142& wrapper, const RawData_M142& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M143 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M143(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M143(FPGA_Friendly_M143& wrapper, const RawData_M143& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M144 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M144(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5.size());
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9(raw.f9);
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_start_f12();
    FPGA_Friendly_M147 nested_f12(wrapper.get_curr_ptr(), 0);
    run_layout_M147(nested_f12, raw.f12);
    wrapper.layout_end_f12();
}

inline void run_layout_M144(FPGA_Friendly_M144& wrapper, const RawData_M144& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M145 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M145(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
}

inline void run_layout_M145(FPGA_Friendly_M145& wrapper, const RawData_M145& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M146 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M146(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M146(FPGA_Friendly_M146& wrapper, const RawData_M146& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M147(FPGA_Friendly_M147& wrapper, const RawData_M147& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M148 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M148(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M148(FPGA_Friendly_M148& wrapper, const RawData_M148& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M149 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M149(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M149(FPGA_Friendly_M149& wrapper, const RawData_M149& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M150 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M150(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M150(FPGA_Friendly_M150& wrapper, const RawData_M150& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M151(FPGA_Friendly_M151& wrapper, const RawData_M151& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M152(FPGA_Friendly_M152& wrapper, const RawData_M152& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M153(FPGA_Friendly_M153& wrapper, const RawData_M153& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M154(FPGA_Friendly_M154& wrapper, const RawData_M154& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M155(FPGA_Friendly_M155& wrapper, const RawData_M155& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M156(FPGA_Friendly_M156& wrapper, const RawData_M156& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M157(FPGA_Friendly_M157& wrapper, const RawData_M157& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M158 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M158(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M159 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M159(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M158(FPGA_Friendly_M158& wrapper, const RawData_M158& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M159(FPGA_Friendly_M159& wrapper, const RawData_M159& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M160(FPGA_Friendly_M160& wrapper, const RawData_M160& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M161 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M161(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M162 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M162(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
}

inline void run_layout_M161(FPGA_Friendly_M161& wrapper, const RawData_M161& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M162(FPGA_Friendly_M162& wrapper, const RawData_M162& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M163(FPGA_Friendly_M163& wrapper, const RawData_M163& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M164 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M164(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M187 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M187(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8(raw.f8.size());
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
}

inline void run_layout_M164(FPGA_Friendly_M164& wrapper, const RawData_M164& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M165 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M165(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M183 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M183(nested_f6, raw.f6);
    wrapper.layout_end_f6();
}

inline void run_layout_M165(FPGA_Friendly_M165& wrapper, const RawData_M165& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M166 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M166(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M166(FPGA_Friendly_M166& wrapper, const RawData_M166& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M167 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M167(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3(raw.f3.size());
}

inline void run_layout_M167(FPGA_Friendly_M167& wrapper, const RawData_M167& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M168 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M168(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M182 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M182(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M168(FPGA_Friendly_M168& wrapper, const RawData_M168& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M169 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M169(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M169(FPGA_Friendly_M169& wrapper, const RawData_M169& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M170 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M170(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M171 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M171(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_start_f9();
    FPGA_Friendly_M172 nested_f9(wrapper.get_curr_ptr(), 0);
    run_layout_M172(nested_f9, raw.f9);
    wrapper.layout_end_f9();
    wrapper.layout_f10();
}

inline void run_layout_M170(FPGA_Friendly_M170& wrapper, const RawData_M170& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M171(FPGA_Friendly_M171& wrapper, const RawData_M171& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M172(FPGA_Friendly_M172& wrapper, const RawData_M172& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M173 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M173(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M174 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M174(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
}

inline void run_layout_M173(FPGA_Friendly_M173& wrapper, const RawData_M173& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M174(FPGA_Friendly_M174& wrapper, const RawData_M174& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M175 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M175(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M175(FPGA_Friendly_M175& wrapper, const RawData_M175& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M176 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M176(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M176(FPGA_Friendly_M176& wrapper, const RawData_M176& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_start_f4();
    FPGA_Friendly_M177 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M177(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M178 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M178(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
}

inline void run_layout_M177(FPGA_Friendly_M177& wrapper, const RawData_M177& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M178(FPGA_Friendly_M178& wrapper, const RawData_M178& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M179 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M179(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2(raw.f2);
}

inline void run_layout_M179(FPGA_Friendly_M179& wrapper, const RawData_M179& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M180 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M180(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_start_f12();
    FPGA_Friendly_M181 nested_f12(wrapper.get_curr_ptr(), 0);
    run_layout_M181(nested_f12, raw.f12);
    wrapper.layout_end_f12();
}

inline void run_layout_M180(FPGA_Friendly_M180& wrapper, const RawData_M180& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M181(FPGA_Friendly_M181& wrapper, const RawData_M181& raw) {
    wrapper.layout_f1(raw.f1);
}

inline void run_layout_M182(FPGA_Friendly_M182& wrapper, const RawData_M182& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
}

inline void run_layout_M183(FPGA_Friendly_M183& wrapper, const RawData_M183& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M184 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M184(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M185 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M185(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M186 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M186(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6(raw.f6.size());
}

inline void run_layout_M184(FPGA_Friendly_M184& wrapper, const RawData_M184& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
}

inline void run_layout_M185(FPGA_Friendly_M185& wrapper, const RawData_M185& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M186(FPGA_Friendly_M186& wrapper, const RawData_M186& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M187(FPGA_Friendly_M187& wrapper, const RawData_M187& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M188 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M188(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M189 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M189(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M188(FPGA_Friendly_M188& wrapper, const RawData_M188& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M189(FPGA_Friendly_M189& wrapper, const RawData_M189& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M190 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M190(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M190(FPGA_Friendly_M190& wrapper, const RawData_M190& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M191 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M191(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M191(FPGA_Friendly_M191& wrapper, const RawData_M191& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M192 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M192(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
}

inline void run_layout_M192(FPGA_Friendly_M192& wrapper, const RawData_M192& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M193(FPGA_Friendly_M193& wrapper, const RawData_M193& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M194 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M194(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_start_f11();
    FPGA_Friendly_M196 nested_f11(wrapper.get_curr_ptr(), 0);
    run_layout_M196(nested_f11, raw.f11);
    wrapper.layout_end_f11();
    wrapper.layout_start_f12();
    FPGA_Friendly_M216 nested_f12(wrapper.get_curr_ptr(), 0);
    run_layout_M216(nested_f12, raw.f12);
    wrapper.layout_end_f12();
    wrapper.layout_f13();
    wrapper.layout_start_f14();
    FPGA_Friendly_M222 nested_f14(wrapper.get_curr_ptr(), 0);
    run_layout_M222(nested_f14, raw.f14);
    wrapper.layout_end_f14();
}

inline void run_layout_M194(FPGA_Friendly_M194& wrapper, const RawData_M194& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M195 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M195(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M195(FPGA_Friendly_M195& wrapper, const RawData_M195& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M196(FPGA_Friendly_M196& wrapper, const RawData_M196& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M197 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M197(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M197(FPGA_Friendly_M197& wrapper, const RawData_M197& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_start_f3();
    FPGA_Friendly_M198 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M198(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M200 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M200(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M202 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M202(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M203 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M203(nested_f6, raw.f6);
    wrapper.layout_end_f6();
}

inline void run_layout_M198(FPGA_Friendly_M198& wrapper, const RawData_M198& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_start_f2();
    FPGA_Friendly_M199 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M199(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M199(FPGA_Friendly_M199& wrapper, const RawData_M199& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M200(FPGA_Friendly_M200& wrapper, const RawData_M200& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M201 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M201(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M201(FPGA_Friendly_M201& wrapper, const RawData_M201& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
}

inline void run_layout_M202(FPGA_Friendly_M202& wrapper, const RawData_M202& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M203(FPGA_Friendly_M203& wrapper, const RawData_M203& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M204 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M204(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M204(FPGA_Friendly_M204& wrapper, const RawData_M204& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M205 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M205(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M206 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M206(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
}

inline void run_layout_M205(FPGA_Friendly_M205& wrapper, const RawData_M205& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M206(FPGA_Friendly_M206& wrapper, const RawData_M206& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M207 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M207(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M215 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M215(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
}

inline void run_layout_M207(FPGA_Friendly_M207& wrapper, const RawData_M207& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M208 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M208(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M208(FPGA_Friendly_M208& wrapper, const RawData_M208& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M209 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M209(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M209(FPGA_Friendly_M209& wrapper, const RawData_M209& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M210 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M210(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M210(FPGA_Friendly_M210& wrapper, const RawData_M210& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M211 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M211(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M211(FPGA_Friendly_M211& wrapper, const RawData_M211& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M212 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M212(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M212(FPGA_Friendly_M212& wrapper, const RawData_M212& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_start_f3();
    FPGA_Friendly_M213 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M213(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M213(FPGA_Friendly_M213& wrapper, const RawData_M213& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M214 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M214(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M214(FPGA_Friendly_M214& wrapper, const RawData_M214& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
}

inline void run_layout_M215(FPGA_Friendly_M215& wrapper, const RawData_M215& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
}

inline void run_layout_M216(FPGA_Friendly_M216& wrapper, const RawData_M216& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M217 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M217(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M218 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M218(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M219 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M219(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M220 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M220(nested_f5, raw.f5);
    wrapper.layout_end_f5();
}

inline void run_layout_M217(FPGA_Friendly_M217& wrapper, const RawData_M217& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M218(FPGA_Friendly_M218& wrapper, const RawData_M218& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M219(FPGA_Friendly_M219& wrapper, const RawData_M219& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M220(FPGA_Friendly_M220& wrapper, const RawData_M220& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M221 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M221(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M221(FPGA_Friendly_M221& wrapper, const RawData_M221& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M222(FPGA_Friendly_M222& wrapper, const RawData_M222& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7();
    wrapper.layout_f8();
}

inline void run_layout_M223(FPGA_Friendly_M223& wrapper, const RawData_M223& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M224 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M224(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_start_f10();
    FPGA_Friendly_M230 nested_f10(wrapper.get_curr_ptr(), 0);
    run_layout_M230(nested_f10, raw.f10);
    wrapper.layout_end_f10();
    wrapper.layout_start_f11();
    FPGA_Friendly_M231 nested_f11(wrapper.get_curr_ptr(), 0);
    run_layout_M231(nested_f11, raw.f11);
    wrapper.layout_end_f11();
    wrapper.layout_start_f12();
    FPGA_Friendly_M232 nested_f12(wrapper.get_curr_ptr(), 0);
    run_layout_M232(nested_f12, raw.f12);
    wrapper.layout_end_f12();
    wrapper.layout_start_f13();
    FPGA_Friendly_M251 nested_f13(wrapper.get_curr_ptr(), 0);
    run_layout_M251(nested_f13, raw.f13);
    wrapper.layout_end_f13();
    wrapper.layout_f14();
    wrapper.layout_f15(raw.f15);
}

inline void run_layout_M224(FPGA_Friendly_M224& wrapper, const RawData_M224& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M225 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M225(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M225(FPGA_Friendly_M225& wrapper, const RawData_M225& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M226 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M226(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M226(FPGA_Friendly_M226& wrapper, const RawData_M226& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_start_f2();
    FPGA_Friendly_M227 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M227(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M227(FPGA_Friendly_M227& wrapper, const RawData_M227& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M228 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M228(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M229 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M229(nested_f8, raw.f8);
    wrapper.layout_end_f8();
}

inline void run_layout_M228(FPGA_Friendly_M228& wrapper, const RawData_M228& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M229(FPGA_Friendly_M229& wrapper, const RawData_M229& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M230(FPGA_Friendly_M230& wrapper, const RawData_M230& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M231(FPGA_Friendly_M231& wrapper, const RawData_M231& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M232(FPGA_Friendly_M232& wrapper, const RawData_M232& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M233 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M233(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M234 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M234(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M249 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M249(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
}

inline void run_layout_M233(FPGA_Friendly_M233& wrapper, const RawData_M233& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M234(FPGA_Friendly_M234& wrapper, const RawData_M234& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_start_f4();
    FPGA_Friendly_M235 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M235(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M248 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M248(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
}

inline void run_layout_M235(FPGA_Friendly_M235& wrapper, const RawData_M235& raw) {
    wrapper.layout_f1(raw.f1.size());
    wrapper.layout_start_f2();
    FPGA_Friendly_M236 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M236(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M236(FPGA_Friendly_M236& wrapper, const RawData_M236& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M237 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M237(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
}

inline void run_layout_M237(FPGA_Friendly_M237& wrapper, const RawData_M237& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M238 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M238(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M238(FPGA_Friendly_M238& wrapper, const RawData_M238& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M239 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M239(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M240 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M240(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_f12(raw.f12);
}

inline void run_layout_M239(FPGA_Friendly_M239& wrapper, const RawData_M239& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
}

inline void run_layout_M240(FPGA_Friendly_M240& wrapper, const RawData_M240& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M241 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M241(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M247 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M247(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
}

inline void run_layout_M241(FPGA_Friendly_M241& wrapper, const RawData_M241& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M242 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M242(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M242(FPGA_Friendly_M242& wrapper, const RawData_M242& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M243 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M243(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M243(FPGA_Friendly_M243& wrapper, const RawData_M243& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M244 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M244(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
}

inline void run_layout_M244(FPGA_Friendly_M244& wrapper, const RawData_M244& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M245 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M245(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5(raw.f5);
}

inline void run_layout_M245(FPGA_Friendly_M245& wrapper, const RawData_M245& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M246 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M246(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
}

inline void run_layout_M246(FPGA_Friendly_M246& wrapper, const RawData_M246& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M247(FPGA_Friendly_M247& wrapper, const RawData_M247& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3.size());
}

inline void run_layout_M248(FPGA_Friendly_M248& wrapper, const RawData_M248& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M249(FPGA_Friendly_M249& wrapper, const RawData_M249& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M250 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M250(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M250(FPGA_Friendly_M250& wrapper, const RawData_M250& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M251(FPGA_Friendly_M251& wrapper, const RawData_M251& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M252(FPGA_Friendly_M252& wrapper, const RawData_M252& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M253 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M253(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M256 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M256(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_start_f10();
    FPGA_Friendly_M258 nested_f10(wrapper.get_curr_ptr(), 0);
    run_layout_M258(nested_f10, raw.f10);
    wrapper.layout_end_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
    wrapper.layout_start_f13();
    FPGA_Friendly_M280 nested_f13(wrapper.get_curr_ptr(), 0);
    run_layout_M280(nested_f13, raw.f13);
    wrapper.layout_end_f13();
    wrapper.layout_f14();
}

inline void run_layout_M253(FPGA_Friendly_M253& wrapper, const RawData_M253& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M254 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M254(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M254(FPGA_Friendly_M254& wrapper, const RawData_M254& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M255 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M255(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M255(FPGA_Friendly_M255& wrapper, const RawData_M255& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
}

inline void run_layout_M256(FPGA_Friendly_M256& wrapper, const RawData_M256& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6(raw.f6.size());
    wrapper.layout_start_f7();
    FPGA_Friendly_M257 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M257(nested_f7, raw.f7);
    wrapper.layout_end_f7();
}

inline void run_layout_M257(FPGA_Friendly_M257& wrapper, const RawData_M257& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2.size());
    wrapper.layout_f3();
}

inline void run_layout_M258(FPGA_Friendly_M258& wrapper, const RawData_M258& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M259 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M259(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M279 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M279(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M259(FPGA_Friendly_M259& wrapper, const RawData_M259& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M260 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M260(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M260(FPGA_Friendly_M260& wrapper, const RawData_M260& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M261 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M261(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_start_f9();
    FPGA_Friendly_M263 nested_f9(wrapper.get_curr_ptr(), 0);
    run_layout_M263(nested_f9, raw.f9);
    wrapper.layout_end_f9();
}

inline void run_layout_M261(FPGA_Friendly_M261& wrapper, const RawData_M261& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M262 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M262(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M262(FPGA_Friendly_M262& wrapper, const RawData_M262& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M263(FPGA_Friendly_M263& wrapper, const RawData_M263& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M264 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M264(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M267 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M267(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_start_f10();
    FPGA_Friendly_M278 nested_f10(wrapper.get_curr_ptr(), 0);
    run_layout_M278(nested_f10, raw.f10);
    wrapper.layout_end_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
    wrapper.layout_f13();
}

inline void run_layout_M264(FPGA_Friendly_M264& wrapper, const RawData_M264& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M265 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M265(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M265(FPGA_Friendly_M265& wrapper, const RawData_M265& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M266 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M266(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M266(FPGA_Friendly_M266& wrapper, const RawData_M266& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M267(FPGA_Friendly_M267& wrapper, const RawData_M267& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M268 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M268(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M277 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M277(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M268(FPGA_Friendly_M268& wrapper, const RawData_M268& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M269 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M269(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M269(FPGA_Friendly_M269& wrapper, const RawData_M269& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M270 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M270(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M271 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M271(nested_f5, raw.f5);
    wrapper.layout_end_f5();
}

inline void run_layout_M270(FPGA_Friendly_M270& wrapper, const RawData_M270& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M271(FPGA_Friendly_M271& wrapper, const RawData_M271& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M272 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M272(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M272(FPGA_Friendly_M272& wrapper, const RawData_M272& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M273 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M273(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
}

inline void run_layout_M273(FPGA_Friendly_M273& wrapper, const RawData_M273& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M274 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M274(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
}

inline void run_layout_M274(FPGA_Friendly_M274& wrapper, const RawData_M274& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_start_f2();
    FPGA_Friendly_M275 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M275(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M275(FPGA_Friendly_M275& wrapper, const RawData_M275& raw) {
    wrapper.layout_f1(raw.f1.size());
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M276 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M276(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
}

inline void run_layout_M276(FPGA_Friendly_M276& wrapper, const RawData_M276& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8(raw.f8);
    wrapper.layout_f9();
    wrapper.layout_f10();
}

inline void run_layout_M277(FPGA_Friendly_M277& wrapper, const RawData_M277& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M278(FPGA_Friendly_M278& wrapper, const RawData_M278& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M279(FPGA_Friendly_M279& wrapper, const RawData_M279& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M280(FPGA_Friendly_M280& wrapper, const RawData_M280& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M281(FPGA_Friendly_M281& wrapper, const RawData_M281& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M282 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M282(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M290 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M290(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_start_f10();
    FPGA_Friendly_M292 nested_f10(wrapper.get_curr_ptr(), 0);
    run_layout_M292(nested_f10, raw.f10);
    wrapper.layout_end_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
    wrapper.layout_f13();
}

inline void run_layout_M282(FPGA_Friendly_M282& wrapper, const RawData_M282& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M283 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M283(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M285 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M285(nested_f6, raw.f6);
    wrapper.layout_end_f6();
}

inline void run_layout_M283(FPGA_Friendly_M283& wrapper, const RawData_M283& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M284 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M284(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M284(FPGA_Friendly_M284& wrapper, const RawData_M284& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
}

inline void run_layout_M285(FPGA_Friendly_M285& wrapper, const RawData_M285& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_start_f4();
    FPGA_Friendly_M286 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M286(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M286(FPGA_Friendly_M286& wrapper, const RawData_M286& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M287 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M287(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M289 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M289(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
}

inline void run_layout_M287(FPGA_Friendly_M287& wrapper, const RawData_M287& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M288 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M288(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M288(FPGA_Friendly_M288& wrapper, const RawData_M288& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
}

inline void run_layout_M289(FPGA_Friendly_M289& wrapper, const RawData_M289& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M290(FPGA_Friendly_M290& wrapper, const RawData_M290& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_start_f9();
    FPGA_Friendly_M291 nested_f9(wrapper.get_curr_ptr(), 0);
    run_layout_M291(nested_f9, raw.f9);
    wrapper.layout_end_f9();
}

inline void run_layout_M291(FPGA_Friendly_M291& wrapper, const RawData_M291& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M292(FPGA_Friendly_M292& wrapper, const RawData_M292& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M293 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M293(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M293(FPGA_Friendly_M293& wrapper, const RawData_M293& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M294 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M294(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M295 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M295(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M294(FPGA_Friendly_M294& wrapper, const RawData_M294& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M295(FPGA_Friendly_M295& wrapper, const RawData_M295& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2.size());
    wrapper.layout_start_f3();
    FPGA_Friendly_M296 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M296(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M297 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M297(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
}

inline void run_layout_M296(FPGA_Friendly_M296& wrapper, const RawData_M296& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M297(FPGA_Friendly_M297& wrapper, const RawData_M297& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M298 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M298(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_start_f6();
    FPGA_Friendly_M300 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M300(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_start_f9();
    FPGA_Friendly_M301 nested_f9(wrapper.get_curr_ptr(), 0);
    run_layout_M301(nested_f9, raw.f9);
    wrapper.layout_end_f9();
    wrapper.layout_f10();
}

inline void run_layout_M298(FPGA_Friendly_M298& wrapper, const RawData_M298& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M299 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M299(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2(raw.f2.size());
    wrapper.layout_f3();
}

inline void run_layout_M299(FPGA_Friendly_M299& wrapper, const RawData_M299& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
}

inline void run_layout_M300(FPGA_Friendly_M300& wrapper, const RawData_M300& raw) {
    wrapper.layout_f1(raw.f1.size());
}

inline void run_layout_M301(FPGA_Friendly_M301& wrapper, const RawData_M301& raw) {
    wrapper.layout_f1(raw.f1.size());
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M302 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M302(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4();
}

inline void run_layout_M302(FPGA_Friendly_M302& wrapper, const RawData_M302& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3(raw.f3.size());
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_start_f6();
    FPGA_Friendly_M303 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M303(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7();
}

inline void run_layout_M303(FPGA_Friendly_M303& wrapper, const RawData_M303& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M304 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M304(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M304(FPGA_Friendly_M304& wrapper, const RawData_M304& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M305 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M305(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
}

inline void run_layout_M305(FPGA_Friendly_M305& wrapper, const RawData_M305& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M306 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M306(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
}

inline void run_layout_M306(FPGA_Friendly_M306& wrapper, const RawData_M306& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M307 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M307(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M307(FPGA_Friendly_M307& wrapper, const RawData_M307& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M308 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M308(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M308(FPGA_Friendly_M308& wrapper, const RawData_M308& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M309 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M309(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M310 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M310(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M309(FPGA_Friendly_M309& wrapper, const RawData_M309& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M310(FPGA_Friendly_M310& wrapper, const RawData_M310& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_fill_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M2 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M2(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M3 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M3(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_start_f6();
    FPGA_Friendly_M10 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M10(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M15 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M15(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
    wrapper.fill_f13(raw.f13);
    wrapper.fill_f14(raw.f14);
}

inline void run_fill_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M4 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M4(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M8 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M8(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M5 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M5(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M7 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M7(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M6 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M6(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M9 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M9(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M11 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M11(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M12 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M12(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M14 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M14(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M13 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M13(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M16 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M16(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M34 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M34(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M17 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M17(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M18 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M18(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M22 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M22(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M19 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M19(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M20 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M20(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M21 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M21(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
}

inline void run_fill_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M23 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M23(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M24 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M24(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M25 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M25(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M26 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M26(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M27 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M27(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M28 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M28(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M29 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M29(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M30 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M30(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M33 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M33(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M31 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M31(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M32 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M32(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M33(FPGA_Friendly_M33& wrapper, const RawData_M33& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M34(FPGA_Friendly_M34& wrapper, const RawData_M34& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M35(FPGA_Friendly_M35& wrapper, const RawData_M35& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M36 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M36(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M63 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M63(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_start_f4();
    FPGA_Friendly_M65 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M65(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
    wrapper.fill_start_f13();
    FPGA_Friendly_M66 nested_f13(wrapper.get_curr_ptr(), 0);
    run_fill_M66(nested_f13, raw.f13);
    wrapper.fill_end_f13();
    wrapper.fill_f14(raw.f14);
}

inline void run_fill_M36(FPGA_Friendly_M36& wrapper, const RawData_M36& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M37 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M37(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M43 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M43(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_start_f4();
    FPGA_Friendly_M45 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M45(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M46 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M46(nested_f7, raw.f7);
    wrapper.fill_end_f7();
}

inline void run_fill_M37(FPGA_Friendly_M37& wrapper, const RawData_M37& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M38 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M38(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M38(FPGA_Friendly_M38& wrapper, const RawData_M38& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M39 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M39(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M40 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M40(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M39(FPGA_Friendly_M39& wrapper, const RawData_M39& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M40(FPGA_Friendly_M40& wrapper, const RawData_M40& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M41 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M41(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M41(FPGA_Friendly_M41& wrapper, const RawData_M41& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M42 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M42(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M42(FPGA_Friendly_M42& wrapper, const RawData_M42& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M43(FPGA_Friendly_M43& wrapper, const RawData_M43& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M44 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M44(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M44(FPGA_Friendly_M44& wrapper, const RawData_M44& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M45(FPGA_Friendly_M45& wrapper, const RawData_M45& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M46(FPGA_Friendly_M46& wrapper, const RawData_M46& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M47 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M47(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M47(FPGA_Friendly_M47& wrapper, const RawData_M47& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M48 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M48(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M49 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M49(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M62 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M62(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M48(FPGA_Friendly_M48& wrapper, const RawData_M48& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M49(FPGA_Friendly_M49& wrapper, const RawData_M49& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M50 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M50(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M51 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M51(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M50(FPGA_Friendly_M50& wrapper, const RawData_M50& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M51(FPGA_Friendly_M51& wrapper, const RawData_M51& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M52 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M52(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M53 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M53(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M52(FPGA_Friendly_M52& wrapper, const RawData_M52& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M53(FPGA_Friendly_M53& wrapper, const RawData_M53& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M54 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M54(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M54(FPGA_Friendly_M54& wrapper, const RawData_M54& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M55 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M55(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_start_f10();
    FPGA_Friendly_M56 nested_f10(wrapper.get_curr_ptr(), 0);
    run_fill_M56(nested_f10, raw.f10);
    wrapper.fill_end_f10();
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
}

inline void run_fill_M55(FPGA_Friendly_M55& wrapper, const RawData_M55& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M56(FPGA_Friendly_M56& wrapper, const RawData_M56& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M57 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M57(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M57(FPGA_Friendly_M57& wrapper, const RawData_M57& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M58 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M58(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M58(FPGA_Friendly_M58& wrapper, const RawData_M58& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M59 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M59(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M59(FPGA_Friendly_M59& wrapper, const RawData_M59& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M60 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M60(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M60(FPGA_Friendly_M60& wrapper, const RawData_M60& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_start_f11();
    FPGA_Friendly_M61 nested_f11(wrapper.get_curr_ptr(), 0);
    run_fill_M61(nested_f11, raw.f11);
    wrapper.fill_end_f11();
}

inline void run_fill_M61(FPGA_Friendly_M61& wrapper, const RawData_M61& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M62(FPGA_Friendly_M62& wrapper, const RawData_M62& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M63(FPGA_Friendly_M63& wrapper, const RawData_M63& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M64 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M64(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M64(FPGA_Friendly_M64& wrapper, const RawData_M64& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M65(FPGA_Friendly_M65& wrapper, const RawData_M65& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M66(FPGA_Friendly_M66& wrapper, const RawData_M66& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M67 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M67(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M67(FPGA_Friendly_M67& wrapper, const RawData_M67& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M68(FPGA_Friendly_M68& wrapper, const RawData_M68& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M69 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M69(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_start_f9();
    FPGA_Friendly_M70 nested_f9(wrapper.get_curr_ptr(), 0);
    run_fill_M70(nested_f9, raw.f9);
    wrapper.fill_end_f9();
    wrapper.fill_f10(raw.f10);
    wrapper.fill_start_f11();
    FPGA_Friendly_M72 nested_f11(wrapper.get_curr_ptr(), 0);
    run_fill_M72(nested_f11, raw.f11);
    wrapper.fill_end_f11();
    wrapper.fill_start_f12();
    FPGA_Friendly_M100 nested_f12(wrapper.get_curr_ptr(), 0);
    run_fill_M100(nested_f12, raw.f12);
    wrapper.fill_end_f12();
    wrapper.fill_start_f13();
    FPGA_Friendly_M103 nested_f13(wrapper.get_curr_ptr(), 0);
    run_fill_M103(nested_f13, raw.f13);
    wrapper.fill_end_f13();
    wrapper.fill_f14(raw.f14);
    wrapper.fill_f15(raw.f15);
}

inline void run_fill_M69(FPGA_Friendly_M69& wrapper, const RawData_M69& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M70(FPGA_Friendly_M70& wrapper, const RawData_M70& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M71 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M71(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M71(FPGA_Friendly_M71& wrapper, const RawData_M71& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M72(FPGA_Friendly_M72& wrapper, const RawData_M72& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M73 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M73(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M76 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M76(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M73(FPGA_Friendly_M73& wrapper, const RawData_M73& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M74 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M74(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M74(FPGA_Friendly_M74& wrapper, const RawData_M74& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M75 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M75(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M75(FPGA_Friendly_M75& wrapper, const RawData_M75& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M76(FPGA_Friendly_M76& wrapper, const RawData_M76& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M77 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M77(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M78 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M78(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_start_f4();
    FPGA_Friendly_M99 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M99(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M77(FPGA_Friendly_M77& wrapper, const RawData_M77& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M78(FPGA_Friendly_M78& wrapper, const RawData_M78& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M79 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M79(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M91 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M91(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M92 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M92(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M94 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M94(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_start_f7();
    FPGA_Friendly_M97 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M97(nested_f7, raw.f7);
    wrapper.fill_end_f7();
}

inline void run_fill_M79(FPGA_Friendly_M79& wrapper, const RawData_M79& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M80 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M80(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M80(FPGA_Friendly_M80& wrapper, const RawData_M80& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M81 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M81(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M81(FPGA_Friendly_M81& wrapper, const RawData_M81& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M82 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M82(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M83 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M83(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M82(FPGA_Friendly_M82& wrapper, const RawData_M82& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M83(FPGA_Friendly_M83& wrapper, const RawData_M83& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M84 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M84(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M84(FPGA_Friendly_M84& wrapper, const RawData_M84& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M85 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M85(nested_f7, raw.f7);
    wrapper.fill_end_f7();
}

inline void run_fill_M85(FPGA_Friendly_M85& wrapper, const RawData_M85& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M86 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M86(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M86(FPGA_Friendly_M86& wrapper, const RawData_M86& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M87 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M87(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M87(FPGA_Friendly_M87& wrapper, const RawData_M87& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M88 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M88(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M90 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M90(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M88(FPGA_Friendly_M88& wrapper, const RawData_M88& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M89 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M89(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M89(FPGA_Friendly_M89& wrapper, const RawData_M89& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M90(FPGA_Friendly_M90& wrapper, const RawData_M90& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M91(FPGA_Friendly_M91& wrapper, const RawData_M91& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M92(FPGA_Friendly_M92& wrapper, const RawData_M92& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M93 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M93(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M93(FPGA_Friendly_M93& wrapper, const RawData_M93& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M94(FPGA_Friendly_M94& wrapper, const RawData_M94& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M95 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M95(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M95(FPGA_Friendly_M95& wrapper, const RawData_M95& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M96 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M96(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M96(FPGA_Friendly_M96& wrapper, const RawData_M96& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M97(FPGA_Friendly_M97& wrapper, const RawData_M97& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M98 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M98(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M98(FPGA_Friendly_M98& wrapper, const RawData_M98& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M99(FPGA_Friendly_M99& wrapper, const RawData_M99& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M100(FPGA_Friendly_M100& wrapper, const RawData_M100& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M101 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M101(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M101(FPGA_Friendly_M101& wrapper, const RawData_M101& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M102 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M102(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M102(FPGA_Friendly_M102& wrapper, const RawData_M102& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M103(FPGA_Friendly_M103& wrapper, const RawData_M103& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M104(FPGA_Friendly_M104& wrapper, const RawData_M104& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M105 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M105(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M123 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M123(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M105(FPGA_Friendly_M105& wrapper, const RawData_M105& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M106 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M106(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M106(FPGA_Friendly_M106& wrapper, const RawData_M106& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M107 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M107(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M122 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M122(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M107(FPGA_Friendly_M107& wrapper, const RawData_M107& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M108 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M108(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M111 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M111(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M108(FPGA_Friendly_M108& wrapper, const RawData_M108& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M109 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M109(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M109(FPGA_Friendly_M109& wrapper, const RawData_M109& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M110 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M110(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M110(FPGA_Friendly_M110& wrapper, const RawData_M110& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M111(FPGA_Friendly_M111& wrapper, const RawData_M111& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M112 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M112(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M112(FPGA_Friendly_M112& wrapper, const RawData_M112& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M113 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M113(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M121 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M121(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M113(FPGA_Friendly_M113& wrapper, const RawData_M113& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M114 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M114(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M114(FPGA_Friendly_M114& wrapper, const RawData_M114& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M115 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M115(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M115(FPGA_Friendly_M115& wrapper, const RawData_M115& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M116 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M116(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M116(FPGA_Friendly_M116& wrapper, const RawData_M116& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M117 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M117(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M117(FPGA_Friendly_M117& wrapper, const RawData_M117& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M118 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M118(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M118(FPGA_Friendly_M118& wrapper, const RawData_M118& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M119 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M119(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M119(FPGA_Friendly_M119& wrapper, const RawData_M119& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M120 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M120(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M120(FPGA_Friendly_M120& wrapper, const RawData_M120& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M121(FPGA_Friendly_M121& wrapper, const RawData_M121& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M122(FPGA_Friendly_M122& wrapper, const RawData_M122& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M123(FPGA_Friendly_M123& wrapper, const RawData_M123& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M124 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M124(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M124(FPGA_Friendly_M124& wrapper, const RawData_M124& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M125 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M125(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M127 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M127(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M125(FPGA_Friendly_M125& wrapper, const RawData_M125& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M126 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M126(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M126(FPGA_Friendly_M126& wrapper, const RawData_M126& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M127(FPGA_Friendly_M127& wrapper, const RawData_M127& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M128 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M128(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M128(FPGA_Friendly_M128& wrapper, const RawData_M128& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M129(FPGA_Friendly_M129& wrapper, const RawData_M129& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M130 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M130(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M131 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M131(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_start_f8();
    FPGA_Friendly_M157 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M157(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_start_f12();
    FPGA_Friendly_M160 nested_f12(wrapper.get_curr_ptr(), 0);
    run_fill_M160(nested_f12, raw.f12);
    wrapper.fill_end_f12();
    wrapper.fill_f13(raw.f13);
    wrapper.fill_f14(raw.f14);
}

inline void run_fill_M130(FPGA_Friendly_M130& wrapper, const RawData_M130& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M131(FPGA_Friendly_M131& wrapper, const RawData_M131& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M132 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M132(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M132(FPGA_Friendly_M132& wrapper, const RawData_M132& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M133 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M133(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M136 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M136(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M133(FPGA_Friendly_M133& wrapper, const RawData_M133& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M134 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M134(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M134(FPGA_Friendly_M134& wrapper, const RawData_M134& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M135 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M135(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M135(FPGA_Friendly_M135& wrapper, const RawData_M135& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M136(FPGA_Friendly_M136& wrapper, const RawData_M136& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M137 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M137(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M154 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M154(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_start_f7();
    FPGA_Friendly_M155 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M155(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_start_f10();
    FPGA_Friendly_M156 nested_f10(wrapper.get_curr_ptr(), 0);
    run_fill_M156(nested_f10, raw.f10);
    wrapper.fill_end_f10();
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M137(FPGA_Friendly_M137& wrapper, const RawData_M137& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M138 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M138(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_start_f4();
    FPGA_Friendly_M139 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M139(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M138(FPGA_Friendly_M138& wrapper, const RawData_M138& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M139(FPGA_Friendly_M139& wrapper, const RawData_M139& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M140 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M140(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M153 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M153(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M140(FPGA_Friendly_M140& wrapper, const RawData_M140& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M141 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M141(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M151 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M151(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M152 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M152(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M141(FPGA_Friendly_M141& wrapper, const RawData_M141& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M142 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M142(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M142(FPGA_Friendly_M142& wrapper, const RawData_M142& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M143 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M143(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M143(FPGA_Friendly_M143& wrapper, const RawData_M143& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M144 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M144(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_start_f12();
    FPGA_Friendly_M147 nested_f12(wrapper.get_curr_ptr(), 0);
    run_fill_M147(nested_f12, raw.f12);
    wrapper.fill_end_f12();
}

inline void run_fill_M144(FPGA_Friendly_M144& wrapper, const RawData_M144& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M145 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M145(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M145(FPGA_Friendly_M145& wrapper, const RawData_M145& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M146 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M146(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M146(FPGA_Friendly_M146& wrapper, const RawData_M146& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M147(FPGA_Friendly_M147& wrapper, const RawData_M147& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M148 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M148(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M148(FPGA_Friendly_M148& wrapper, const RawData_M148& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M149 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M149(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M149(FPGA_Friendly_M149& wrapper, const RawData_M149& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M150 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M150(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M150(FPGA_Friendly_M150& wrapper, const RawData_M150& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M151(FPGA_Friendly_M151& wrapper, const RawData_M151& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M152(FPGA_Friendly_M152& wrapper, const RawData_M152& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M153(FPGA_Friendly_M153& wrapper, const RawData_M153& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M154(FPGA_Friendly_M154& wrapper, const RawData_M154& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M155(FPGA_Friendly_M155& wrapper, const RawData_M155& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M156(FPGA_Friendly_M156& wrapper, const RawData_M156& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M157(FPGA_Friendly_M157& wrapper, const RawData_M157& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M158 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M158(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M159 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M159(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M158(FPGA_Friendly_M158& wrapper, const RawData_M158& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M159(FPGA_Friendly_M159& wrapper, const RawData_M159& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M160(FPGA_Friendly_M160& wrapper, const RawData_M160& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M161 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M161(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M162 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M162(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M161(FPGA_Friendly_M161& wrapper, const RawData_M161& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M162(FPGA_Friendly_M162& wrapper, const RawData_M162& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M163(FPGA_Friendly_M163& wrapper, const RawData_M163& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M164 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M164(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M187 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M187(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
}

inline void run_fill_M164(FPGA_Friendly_M164& wrapper, const RawData_M164& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M165 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M165(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M183 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M183(nested_f6, raw.f6);
    wrapper.fill_end_f6();
}

inline void run_fill_M165(FPGA_Friendly_M165& wrapper, const RawData_M165& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M166 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M166(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M166(FPGA_Friendly_M166& wrapper, const RawData_M166& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M167 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M167(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M167(FPGA_Friendly_M167& wrapper, const RawData_M167& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M168 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M168(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M182 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M182(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M168(FPGA_Friendly_M168& wrapper, const RawData_M168& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M169 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M169(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M169(FPGA_Friendly_M169& wrapper, const RawData_M169& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M170 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M170(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M171 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M171(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_start_f9();
    FPGA_Friendly_M172 nested_f9(wrapper.get_curr_ptr(), 0);
    run_fill_M172(nested_f9, raw.f9);
    wrapper.fill_end_f9();
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M170(FPGA_Friendly_M170& wrapper, const RawData_M170& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M171(FPGA_Friendly_M171& wrapper, const RawData_M171& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M172(FPGA_Friendly_M172& wrapper, const RawData_M172& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M173 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M173(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M174 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M174(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M173(FPGA_Friendly_M173& wrapper, const RawData_M173& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M174(FPGA_Friendly_M174& wrapper, const RawData_M174& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M175 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M175(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M175(FPGA_Friendly_M175& wrapper, const RawData_M175& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M176 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M176(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M176(FPGA_Friendly_M176& wrapper, const RawData_M176& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M177 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M177(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M178 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M178(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M177(FPGA_Friendly_M177& wrapper, const RawData_M177& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M178(FPGA_Friendly_M178& wrapper, const RawData_M178& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M179 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M179(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M179(FPGA_Friendly_M179& wrapper, const RawData_M179& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M180 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M180(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_start_f12();
    FPGA_Friendly_M181 nested_f12(wrapper.get_curr_ptr(), 0);
    run_fill_M181(nested_f12, raw.f12);
    wrapper.fill_end_f12();
}

inline void run_fill_M180(FPGA_Friendly_M180& wrapper, const RawData_M180& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M181(FPGA_Friendly_M181& wrapper, const RawData_M181& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M182(FPGA_Friendly_M182& wrapper, const RawData_M182& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M183(FPGA_Friendly_M183& wrapper, const RawData_M183& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M184 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M184(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M185 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M185(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M186 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M186(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M184(FPGA_Friendly_M184& wrapper, const RawData_M184& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M185(FPGA_Friendly_M185& wrapper, const RawData_M185& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M186(FPGA_Friendly_M186& wrapper, const RawData_M186& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M187(FPGA_Friendly_M187& wrapper, const RawData_M187& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M188 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M188(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M189 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M189(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M188(FPGA_Friendly_M188& wrapper, const RawData_M188& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M189(FPGA_Friendly_M189& wrapper, const RawData_M189& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M190 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M190(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M190(FPGA_Friendly_M190& wrapper, const RawData_M190& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M191 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M191(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M191(FPGA_Friendly_M191& wrapper, const RawData_M191& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M192 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M192(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M192(FPGA_Friendly_M192& wrapper, const RawData_M192& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M193(FPGA_Friendly_M193& wrapper, const RawData_M193& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M194 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M194(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_start_f11();
    FPGA_Friendly_M196 nested_f11(wrapper.get_curr_ptr(), 0);
    run_fill_M196(nested_f11, raw.f11);
    wrapper.fill_end_f11();
    wrapper.fill_start_f12();
    FPGA_Friendly_M216 nested_f12(wrapper.get_curr_ptr(), 0);
    run_fill_M216(nested_f12, raw.f12);
    wrapper.fill_end_f12();
    wrapper.fill_f13(raw.f13);
    wrapper.fill_start_f14();
    FPGA_Friendly_M222 nested_f14(wrapper.get_curr_ptr(), 0);
    run_fill_M222(nested_f14, raw.f14);
    wrapper.fill_end_f14();
}

inline void run_fill_M194(FPGA_Friendly_M194& wrapper, const RawData_M194& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M195 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M195(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M195(FPGA_Friendly_M195& wrapper, const RawData_M195& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M196(FPGA_Friendly_M196& wrapper, const RawData_M196& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M197 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M197(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M197(FPGA_Friendly_M197& wrapper, const RawData_M197& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M198 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M198(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_start_f4();
    FPGA_Friendly_M200 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M200(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M202 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M202(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_start_f6();
    FPGA_Friendly_M203 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M203(nested_f6, raw.f6);
    wrapper.fill_end_f6();
}

inline void run_fill_M198(FPGA_Friendly_M198& wrapper, const RawData_M198& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M199 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M199(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M199(FPGA_Friendly_M199& wrapper, const RawData_M199& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M200(FPGA_Friendly_M200& wrapper, const RawData_M200& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M201 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M201(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M201(FPGA_Friendly_M201& wrapper, const RawData_M201& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M202(FPGA_Friendly_M202& wrapper, const RawData_M202& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M203(FPGA_Friendly_M203& wrapper, const RawData_M203& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M204 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M204(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M204(FPGA_Friendly_M204& wrapper, const RawData_M204& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M205 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M205(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M206 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M206(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M205(FPGA_Friendly_M205& wrapper, const RawData_M205& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M206(FPGA_Friendly_M206& wrapper, const RawData_M206& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M207 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M207(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_start_f4();
    FPGA_Friendly_M215 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M215(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M207(FPGA_Friendly_M207& wrapper, const RawData_M207& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M208 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M208(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M208(FPGA_Friendly_M208& wrapper, const RawData_M208& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M209 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M209(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M209(FPGA_Friendly_M209& wrapper, const RawData_M209& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M210 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M210(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M210(FPGA_Friendly_M210& wrapper, const RawData_M210& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M211 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M211(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M211(FPGA_Friendly_M211& wrapper, const RawData_M211& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M212 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M212(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M212(FPGA_Friendly_M212& wrapper, const RawData_M212& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M213 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M213(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M213(FPGA_Friendly_M213& wrapper, const RawData_M213& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M214 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M214(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M214(FPGA_Friendly_M214& wrapper, const RawData_M214& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M215(FPGA_Friendly_M215& wrapper, const RawData_M215& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M216(FPGA_Friendly_M216& wrapper, const RawData_M216& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M217 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M217(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M218 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M218(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M219 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M219(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M220 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M220(nested_f5, raw.f5);
    wrapper.fill_end_f5();
}

inline void run_fill_M217(FPGA_Friendly_M217& wrapper, const RawData_M217& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M218(FPGA_Friendly_M218& wrapper, const RawData_M218& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M219(FPGA_Friendly_M219& wrapper, const RawData_M219& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M220(FPGA_Friendly_M220& wrapper, const RawData_M220& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M221 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M221(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M221(FPGA_Friendly_M221& wrapper, const RawData_M221& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M222(FPGA_Friendly_M222& wrapper, const RawData_M222& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M223(FPGA_Friendly_M223& wrapper, const RawData_M223& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M224 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M224(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_start_f10();
    FPGA_Friendly_M230 nested_f10(wrapper.get_curr_ptr(), 0);
    run_fill_M230(nested_f10, raw.f10);
    wrapper.fill_end_f10();
    wrapper.fill_start_f11();
    FPGA_Friendly_M231 nested_f11(wrapper.get_curr_ptr(), 0);
    run_fill_M231(nested_f11, raw.f11);
    wrapper.fill_end_f11();
    wrapper.fill_start_f12();
    FPGA_Friendly_M232 nested_f12(wrapper.get_curr_ptr(), 0);
    run_fill_M232(nested_f12, raw.f12);
    wrapper.fill_end_f12();
    wrapper.fill_start_f13();
    FPGA_Friendly_M251 nested_f13(wrapper.get_curr_ptr(), 0);
    run_fill_M251(nested_f13, raw.f13);
    wrapper.fill_end_f13();
    wrapper.fill_f14(raw.f14);
    wrapper.fill_f15(raw.f15);
}

inline void run_fill_M224(FPGA_Friendly_M224& wrapper, const RawData_M224& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M225 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M225(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M225(FPGA_Friendly_M225& wrapper, const RawData_M225& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M226 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M226(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M226(FPGA_Friendly_M226& wrapper, const RawData_M226& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M227 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M227(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M227(FPGA_Friendly_M227& wrapper, const RawData_M227& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M228 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M228(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M229 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M229(nested_f8, raw.f8);
    wrapper.fill_end_f8();
}

inline void run_fill_M228(FPGA_Friendly_M228& wrapper, const RawData_M228& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M229(FPGA_Friendly_M229& wrapper, const RawData_M229& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M230(FPGA_Friendly_M230& wrapper, const RawData_M230& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M231(FPGA_Friendly_M231& wrapper, const RawData_M231& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M232(FPGA_Friendly_M232& wrapper, const RawData_M232& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M233 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M233(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M234 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M234(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M249 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M249(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M233(FPGA_Friendly_M233& wrapper, const RawData_M233& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M234(FPGA_Friendly_M234& wrapper, const RawData_M234& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M235 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M235(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M248 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M248(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M235(FPGA_Friendly_M235& wrapper, const RawData_M235& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M236 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M236(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M236(FPGA_Friendly_M236& wrapper, const RawData_M236& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M237 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M237(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M237(FPGA_Friendly_M237& wrapper, const RawData_M237& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M238 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M238(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M238(FPGA_Friendly_M238& wrapper, const RawData_M238& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M239 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M239(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M240 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M240(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
}

inline void run_fill_M239(FPGA_Friendly_M239& wrapper, const RawData_M239& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M240(FPGA_Friendly_M240& wrapper, const RawData_M240& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M241 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M241(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M247 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M247(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M241(FPGA_Friendly_M241& wrapper, const RawData_M241& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M242 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M242(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M242(FPGA_Friendly_M242& wrapper, const RawData_M242& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M243 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M243(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M243(FPGA_Friendly_M243& wrapper, const RawData_M243& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M244 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M244(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M244(FPGA_Friendly_M244& wrapper, const RawData_M244& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M245 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M245(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M245(FPGA_Friendly_M245& wrapper, const RawData_M245& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M246 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M246(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M246(FPGA_Friendly_M246& wrapper, const RawData_M246& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M247(FPGA_Friendly_M247& wrapper, const RawData_M247& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M248(FPGA_Friendly_M248& wrapper, const RawData_M248& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M249(FPGA_Friendly_M249& wrapper, const RawData_M249& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M250 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M250(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M250(FPGA_Friendly_M250& wrapper, const RawData_M250& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M251(FPGA_Friendly_M251& wrapper, const RawData_M251& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M252(FPGA_Friendly_M252& wrapper, const RawData_M252& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M253 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M253(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_start_f8();
    FPGA_Friendly_M256 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M256(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_start_f10();
    FPGA_Friendly_M258 nested_f10(wrapper.get_curr_ptr(), 0);
    run_fill_M258(nested_f10, raw.f10);
    wrapper.fill_end_f10();
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
    wrapper.fill_start_f13();
    FPGA_Friendly_M280 nested_f13(wrapper.get_curr_ptr(), 0);
    run_fill_M280(nested_f13, raw.f13);
    wrapper.fill_end_f13();
    wrapper.fill_f14(raw.f14);
}

inline void run_fill_M253(FPGA_Friendly_M253& wrapper, const RawData_M253& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M254 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M254(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M254(FPGA_Friendly_M254& wrapper, const RawData_M254& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M255 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M255(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M255(FPGA_Friendly_M255& wrapper, const RawData_M255& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M256(FPGA_Friendly_M256& wrapper, const RawData_M256& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M257 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M257(nested_f7, raw.f7);
    wrapper.fill_end_f7();
}

inline void run_fill_M257(FPGA_Friendly_M257& wrapper, const RawData_M257& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M258(FPGA_Friendly_M258& wrapper, const RawData_M258& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M259 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M259(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M279 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M279(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M259(FPGA_Friendly_M259& wrapper, const RawData_M259& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M260 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M260(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M260(FPGA_Friendly_M260& wrapper, const RawData_M260& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M261 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M261(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_start_f9();
    FPGA_Friendly_M263 nested_f9(wrapper.get_curr_ptr(), 0);
    run_fill_M263(nested_f9, raw.f9);
    wrapper.fill_end_f9();
}

inline void run_fill_M261(FPGA_Friendly_M261& wrapper, const RawData_M261& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M262 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M262(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M262(FPGA_Friendly_M262& wrapper, const RawData_M262& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M263(FPGA_Friendly_M263& wrapper, const RawData_M263& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M264 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M264(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M267 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M267(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_start_f10();
    FPGA_Friendly_M278 nested_f10(wrapper.get_curr_ptr(), 0);
    run_fill_M278(nested_f10, raw.f10);
    wrapper.fill_end_f10();
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
    wrapper.fill_f13(raw.f13);
}

inline void run_fill_M264(FPGA_Friendly_M264& wrapper, const RawData_M264& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M265 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M265(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M265(FPGA_Friendly_M265& wrapper, const RawData_M265& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M266 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M266(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M266(FPGA_Friendly_M266& wrapper, const RawData_M266& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M267(FPGA_Friendly_M267& wrapper, const RawData_M267& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M268 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M268(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M277 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M277(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M268(FPGA_Friendly_M268& wrapper, const RawData_M268& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M269 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M269(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M269(FPGA_Friendly_M269& wrapper, const RawData_M269& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M270 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M270(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M271 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M271(nested_f5, raw.f5);
    wrapper.fill_end_f5();
}

inline void run_fill_M270(FPGA_Friendly_M270& wrapper, const RawData_M270& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M271(FPGA_Friendly_M271& wrapper, const RawData_M271& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M272 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M272(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M272(FPGA_Friendly_M272& wrapper, const RawData_M272& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M273 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M273(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M273(FPGA_Friendly_M273& wrapper, const RawData_M273& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M274 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M274(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M274(FPGA_Friendly_M274& wrapper, const RawData_M274& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M275 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M275(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M275(FPGA_Friendly_M275& wrapper, const RawData_M275& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M276 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M276(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M276(FPGA_Friendly_M276& wrapper, const RawData_M276& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M277(FPGA_Friendly_M277& wrapper, const RawData_M277& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M278(FPGA_Friendly_M278& wrapper, const RawData_M278& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M279(FPGA_Friendly_M279& wrapper, const RawData_M279& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M280(FPGA_Friendly_M280& wrapper, const RawData_M280& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M281(FPGA_Friendly_M281& wrapper, const RawData_M281& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M282 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M282(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M290 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M290(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_start_f10();
    FPGA_Friendly_M292 nested_f10(wrapper.get_curr_ptr(), 0);
    run_fill_M292(nested_f10, raw.f10);
    wrapper.fill_end_f10();
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
    wrapper.fill_f13(raw.f13);
}

inline void run_fill_M282(FPGA_Friendly_M282& wrapper, const RawData_M282& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M283 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M283(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M285 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M285(nested_f6, raw.f6);
    wrapper.fill_end_f6();
}

inline void run_fill_M283(FPGA_Friendly_M283& wrapper, const RawData_M283& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M284 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M284(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M284(FPGA_Friendly_M284& wrapper, const RawData_M284& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M285(FPGA_Friendly_M285& wrapper, const RawData_M285& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M286 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M286(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M286(FPGA_Friendly_M286& wrapper, const RawData_M286& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M287 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M287(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M289 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M289(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M287(FPGA_Friendly_M287& wrapper, const RawData_M287& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M288 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M288(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M288(FPGA_Friendly_M288& wrapper, const RawData_M288& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M289(FPGA_Friendly_M289& wrapper, const RawData_M289& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M290(FPGA_Friendly_M290& wrapper, const RawData_M290& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_start_f9();
    FPGA_Friendly_M291 nested_f9(wrapper.get_curr_ptr(), 0);
    run_fill_M291(nested_f9, raw.f9);
    wrapper.fill_end_f9();
}

inline void run_fill_M291(FPGA_Friendly_M291& wrapper, const RawData_M291& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M292(FPGA_Friendly_M292& wrapper, const RawData_M292& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M293 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M293(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M293(FPGA_Friendly_M293& wrapper, const RawData_M293& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M294 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M294(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_start_f3();
    FPGA_Friendly_M295 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M295(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M294(FPGA_Friendly_M294& wrapper, const RawData_M294& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M295(FPGA_Friendly_M295& wrapper, const RawData_M295& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M296 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M296(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_start_f4();
    FPGA_Friendly_M297 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M297(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M296(FPGA_Friendly_M296& wrapper, const RawData_M296& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M297(FPGA_Friendly_M297& wrapper, const RawData_M297& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M298 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M298(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M300 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M300(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_start_f9();
    FPGA_Friendly_M301 nested_f9(wrapper.get_curr_ptr(), 0);
    run_fill_M301(nested_f9, raw.f9);
    wrapper.fill_end_f9();
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M298(FPGA_Friendly_M298& wrapper, const RawData_M298& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M299 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M299(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M299(FPGA_Friendly_M299& wrapper, const RawData_M299& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M300(FPGA_Friendly_M300& wrapper, const RawData_M300& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M301(FPGA_Friendly_M301& wrapper, const RawData_M301& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M302 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M302(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M302(FPGA_Friendly_M302& wrapper, const RawData_M302& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M303 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M303(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M303(FPGA_Friendly_M303& wrapper, const RawData_M303& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M304 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M304(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M304(FPGA_Friendly_M304& wrapper, const RawData_M304& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M305 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M305(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M305(FPGA_Friendly_M305& wrapper, const RawData_M305& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M306 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M306(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M306(FPGA_Friendly_M306& wrapper, const RawData_M306& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M307 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M307(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M307(FPGA_Friendly_M307& wrapper, const RawData_M307& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M308 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M308(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M308(FPGA_Friendly_M308& wrapper, const RawData_M308& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M309 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M309(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_start_f2();
    FPGA_Friendly_M310 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M310(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M309(FPGA_Friendly_M309& wrapper, const RawData_M309& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M310(FPGA_Friendly_M310& wrapper, const RawData_M310& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

