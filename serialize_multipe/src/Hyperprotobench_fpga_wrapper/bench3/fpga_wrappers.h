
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
    static constexpr size_t INITIAL_ALLOC_SIZE = 601120;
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
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M1(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M1(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M1() { if (is_owner && buf) delete buf; }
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
    void fill_f4(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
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
    void fill_f11(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
class FPGA_Friendly_M2 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501056;
    static constexpr uint32_t header_for_f1 = 801U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1283U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_for_f6 = 2053U;
    static constexpr uint32_t header_for_f7 = 2821U;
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
    void fill_f3(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
};
class FPGA_Friendly_M3 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 601152;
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
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void layout_f10() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f10, 4);
    }
    void fill_f10(int32_t v) {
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
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f13() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f13, 4);
    }
    void fill_f13(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
class FPGA_Friendly_M4 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 529U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M4(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M4(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M4() { if (is_owner && buf) delete buf; }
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
};
class FPGA_Friendly_M5 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 1313U;
    static constexpr uint32_t header_for_f2 = 1569U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M5(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M5(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M5() { if (is_owner && buf) delete buf; }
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
};
class FPGA_Friendly_M6 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1104;
    static constexpr uint32_t header_for_f1 = 609U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 2609U;
    static constexpr uint32_t header_for_f4 = 3105U;
    static constexpr uint32_t header_for_f5 = 3345U;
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
    void fill_f5(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 779U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M7(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M7(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M7() { if (is_owner && buf) delete buf; }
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
class FPGA_Friendly_M8 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 609U;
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
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301072;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 2337U;
    static constexpr uint32_t header_for_f6 = 2609U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M9(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M9(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M9() { if (is_owner && buf) delete buf; }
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
    void fill_f6(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M10(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M10(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M10() { if (is_owner && buf) delete buf; }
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
};
class FPGA_Friendly_M11 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501136;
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
    void fill_f11(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
class FPGA_Friendly_M12 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1377U;
    static constexpr uint32_t header_for_f3 = 2305U;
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
class FPGA_Friendly_M13 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 529U;
    static constexpr uint32_t header_for_f2 = 1553U;
    static constexpr uint32_t header_for_f3 = 2053U;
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
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
class FPGA_Friendly_M14 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_start_f3 = 16778245U;
    static constexpr uint32_t header_end_f3   = 33555461U;
    static constexpr uint32_t header_for_f4 = 1285U;
    static constexpr uint32_t header_for_f5 = 1841U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M14(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M14(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M14() { if (is_owner && buf) delete buf; }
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
    template <typename T>
    void fill_f2(const std::vector<T>& vals) {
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
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101024;
    static constexpr uint32_t header_for_f1 = 529U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M15(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M15(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M15() { if (is_owner && buf) delete buf; }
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
    void fill_f1(const std::vector<uint64_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 8);
        }
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 1569U;
    static constexpr uint32_t header_for_f2 = 1795U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M16(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M16(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M16() { if (is_owner && buf) delete buf; }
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
    void fill_f2(double v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 701104;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 1585U;
    static constexpr uint32_t header_for_f4 = 1795U;
    static constexpr uint32_t header_for_f5 = 2565U;
    static constexpr uint32_t header_for_f6 = 2865U;
    static constexpr uint32_t header_for_f7 = 3077U;
    static constexpr uint32_t header_for_f8 = 3617U;
    static constexpr uint32_t header_for_f9 = 4145U;
    static constexpr uint32_t header_for_f10 = 4357U;
    static constexpr uint32_t header_for_f11 = 4641U;
    static constexpr uint32_t header_for_f12 = 5125U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M17(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M17(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M17() { if (is_owner && buf) delete buf; }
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
    void fill_f3(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(double v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void fill_f6(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void fill_f9(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
class FPGA_Friendly_M18 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201104;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 561U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_for_f5 = 1329U;
    static constexpr uint32_t header_for_f6 = 1569U;
    static constexpr uint32_t header_for_f7 = 1825U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M18(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M18(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M18() { if (is_owner && buf) delete buf; }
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
};
class FPGA_Friendly_M19 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301104;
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
    void fill_f5(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f6() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f6, 4);
    }
    void fill_f6(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
class FPGA_Friendly_M20 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 817U;
    static constexpr uint32_t header_for_f2 = 1283U;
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
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 801U;
    static constexpr uint32_t header_for_f2 = 1121U;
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
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501104;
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
    void fill_f6(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
};
class FPGA_Friendly_M23 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1297U;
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
    void fill_f3(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 259U;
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
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 289U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M25(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M25(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M25() { if (is_owner && buf) delete buf; }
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
class FPGA_Friendly_M26 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 601152;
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
    void layout_f2() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f2, 4);
    }
    void fill_f2(double v) {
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
    void fill_f8(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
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
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(double v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void layout_f14(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_f14, 4);
         }
    }
    template <typename T>
    void fill_f14(const std::vector<T>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 1329U;
    static constexpr uint32_t header_for_f2 = 1569U;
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
class FPGA_Friendly_M28 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 515U;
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
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1056;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 801U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M29(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M29(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M29() { if (is_owner && buf) delete buf; }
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
class FPGA_Friendly_M30 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 1073U;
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
    void fill_f1(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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

inline void run_layout_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M2 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M2(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10(raw.f10);
    wrapper.layout_f11();
    wrapper.layout_f12(raw.f12);
}

inline void run_layout_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7(raw.f7);
}

inline void run_layout_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5(raw.f5);
    wrapper.layout_start_f6();
    FPGA_Friendly_M4 nested_f6(wrapper.get_curr_ptr(), 0);
    run_layout_M4(nested_f6, raw.f6);
    wrapper.layout_end_f6();
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_start_f11();
    FPGA_Friendly_M5 nested_f11(wrapper.get_curr_ptr(), 0);
    run_layout_M5(nested_f11, raw.f11);
    wrapper.layout_end_f11();
    wrapper.layout_f12();
    wrapper.layout_f13();
    wrapper.layout_start_f14();
    FPGA_Friendly_M6 nested_f14(wrapper.get_curr_ptr(), 0);
    run_layout_M6(nested_f14, raw.f14);
    wrapper.layout_end_f14();
}

inline void run_layout_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.layout_f1(raw.f1.size());
    wrapper.layout_f2();
}

inline void run_layout_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M8 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M8(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3(raw.f3.size());
    wrapper.layout_start_f4();
    FPGA_Friendly_M10 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M10(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
}

inline void run_layout_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_start_f10();
    FPGA_Friendly_M12 nested_f10(wrapper.get_curr_ptr(), 0);
    run_layout_M12(nested_f10, raw.f10);
    wrapper.layout_end_f10();
    wrapper.layout_f11();
    wrapper.layout_start_f12();
    FPGA_Friendly_M13 nested_f12(wrapper.get_curr_ptr(), 0);
    run_layout_M13(nested_f12, raw.f12);
    wrapper.layout_end_f12();
}

inline void run_layout_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
}

inline void run_layout_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M15 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M15(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2(raw.f2.size());
    wrapper.layout_start_f3();
    FPGA_Friendly_M16 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M16(nested_f3, raw.f3);
    wrapper.layout_end_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
}

inline void run_layout_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.layout_f1(raw.f1.size());
}

inline void run_layout_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M18 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M18(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2(raw.f2.size());
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8(raw.f8.size());
    wrapper.layout_f9();
    wrapper.layout_f10(raw.f10);
    wrapper.layout_f11();
    wrapper.layout_f12(raw.f12);
}

inline void run_layout_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
}

inline void run_layout_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M20 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M20(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7(raw.f7);
    wrapper.layout_start_f8();
    FPGA_Friendly_M21 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M21(nested_f8, raw.f8);
    wrapper.layout_end_f8();
}

inline void run_layout_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M23 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M23(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M24 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M24(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M25 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M25(nested_f8, raw.f8);
    wrapper.layout_end_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
}

inline void run_layout_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M27 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M27(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_start_f7();
    FPGA_Friendly_M28 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M28(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_f8();
    wrapper.layout_start_f9();
    FPGA_Friendly_M29 nested_f9(wrapper.get_curr_ptr(), 0);
    run_layout_M29(nested_f9, raw.f9);
    wrapper.layout_end_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
    wrapper.layout_start_f13();
    FPGA_Friendly_M30 nested_f13(wrapper.get_curr_ptr(), 0);
    run_layout_M30(nested_f13, raw.f13);
    wrapper.layout_end_f13();
    wrapper.layout_f14(raw.f14.size());
}

inline void run_layout_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
}

inline void run_layout_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.layout_f1();
}

inline void run_fill_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M2 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M2(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
}

inline void run_fill_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_start_f6();
    FPGA_Friendly_M4 nested_f6(wrapper.get_curr_ptr(), 0);
    run_fill_M4(nested_f6, raw.f6);
    wrapper.fill_end_f6();
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_start_f11();
    FPGA_Friendly_M5 nested_f11(wrapper.get_curr_ptr(), 0);
    run_fill_M5(nested_f11, raw.f11);
    wrapper.fill_end_f11();
    wrapper.fill_f12(raw.f12);
    wrapper.fill_f13(raw.f13);
    wrapper.fill_start_f14();
    FPGA_Friendly_M6 nested_f14(wrapper.get_curr_ptr(), 0);
    run_fill_M6(nested_f14, raw.f14);
    wrapper.fill_end_f14();
}

inline void run_fill_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M8 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M8(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M10 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M10(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_start_f10();
    FPGA_Friendly_M12 nested_f10(wrapper.get_curr_ptr(), 0);
    run_fill_M12(nested_f10, raw.f10);
    wrapper.fill_end_f10();
    wrapper.fill_f11(raw.f11);
    wrapper.fill_start_f12();
    FPGA_Friendly_M13 nested_f12(wrapper.get_curr_ptr(), 0);
    run_fill_M13(nested_f12, raw.f12);
    wrapper.fill_end_f12();
}

inline void run_fill_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M15 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M15(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M16 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M16(nested_f3, raw.f3);
    wrapper.fill_end_f3();
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M18 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M18(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
}

inline void run_fill_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M20 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M20(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M21 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M21(nested_f8, raw.f8);
    wrapper.fill_end_f8();
}

inline void run_fill_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M23 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M23(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M24 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M24(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_start_f8();
    FPGA_Friendly_M25 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M25(nested_f8, raw.f8);
    wrapper.fill_end_f8();
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M27 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M27(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M28 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M28(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_f8(raw.f8);
    wrapper.fill_start_f9();
    FPGA_Friendly_M29 nested_f9(wrapper.get_curr_ptr(), 0);
    run_fill_M29(nested_f9, raw.f9);
    wrapper.fill_end_f9();
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
    wrapper.fill_start_f13();
    FPGA_Friendly_M30 nested_f13(wrapper.get_curr_ptr(), 0);
    run_fill_M30(nested_f13, raw.f13);
    wrapper.fill_end_f13();
    wrapper.fill_f14(raw.f14);
}

inline void run_fill_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_f1(raw.f1);
}

