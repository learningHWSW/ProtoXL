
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
    static constexpr size_t INITIAL_ALLOC_SIZE = 601104;
    static constexpr uint32_t header_for_f1 = 773U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1569U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_start_f5 = 16779013U;
    static constexpr uint32_t header_end_f5   = 33556229U;
    static constexpr uint32_t header_for_f6 = 2081U;
    static constexpr uint32_t header_for_f7 = 3105U;
    static constexpr uint32_t header_for_f8 = 3333U;
    static constexpr uint32_t header_for_f9 = 4385U;
    static constexpr uint32_t header_for_f10 = 4613U;
    static constexpr uint32_t header_start_f10 = 16781829U;
    static constexpr uint32_t header_end_f10   = 33559045U;
    static constexpr uint32_t header_for_f11 = 5125U;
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
};
class FPGA_Friendly_M2 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301104;
    static constexpr uint32_t header_for_f1 = 257U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 801U;
    static constexpr uint32_t header_for_f4 = 1283U;
    static constexpr uint32_t header_for_f5 = 1541U;
    static constexpr uint32_t header_for_f6 = 1841U;
    static constexpr uint32_t header_for_f7 = 2053U;
    static constexpr uint32_t header_start_f7 = 16779269U;
    static constexpr uint32_t header_end_f7   = 33556485U;
    static constexpr uint32_t header_for_f8 = 2309U;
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
};
class FPGA_Friendly_M3 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101152;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_start_f1 = 16777733U;
    static constexpr uint32_t header_end_f1   = 33554949U;
    static constexpr uint32_t header_for_f2 = 817U;
    static constexpr uint32_t header_for_f3 = 1377U;
    static constexpr uint32_t header_for_f4 = 1825U;
    static constexpr uint32_t header_for_f5 = 2049U;
    static constexpr uint32_t header_for_f6 = 2401U;
    static constexpr uint32_t header_for_f7 = 2657U;
    static constexpr uint32_t header_for_f8 = 3425U;
    static constexpr uint32_t header_for_f9 = 3681U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M3(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M3(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M3() { if (is_owner && buf) delete buf; }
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
    void fill_f6(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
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
    void fill_f8(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M4 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301056;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_for_f3 = 1297U;
    static constexpr uint32_t header_for_f4 = 1539U;
    static constexpr uint32_t header_for_f5 = 1797U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M4(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M4(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M4() { if (is_owner && buf) delete buf; }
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
    void layout_f4() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f4, 4);
    }
    void fill_f4(uint64_t v) {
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
};
class FPGA_Friendly_M5 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101024;
    static constexpr uint32_t header_for_f1 = 261U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M5(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M5(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M5() { if (is_owner && buf) delete buf; }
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
};
class FPGA_Friendly_M6 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301152;
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 2337U;
    static constexpr uint32_t header_for_f3 = 2913U;
    static constexpr uint32_t header_for_f4 = 3075U;
    static constexpr uint32_t header_for_f5 = 3333U;
    static constexpr uint32_t header_for_f6 = 3601U;
    static constexpr uint32_t header_for_f7 = 3857U;
    static constexpr uint32_t header_for_f8 = 4101U;
    static constexpr uint32_t header_for_f9 = 4357U;
    static constexpr uint32_t header_start_f9 = 16781573U;
    static constexpr uint32_t header_end_f9   = 33558789U;
    static constexpr uint32_t header_for_f10 = 4867U;
    static constexpr uint32_t header_for_f11 = 5153U;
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
    void fill_f4(uint64_t v) {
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
    void fill_f6(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f7() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f7, 4);
    }
    void fill_f7(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void fill_f10(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
class FPGA_Friendly_M7 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201120;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 771U;
    static constexpr uint32_t header_for_f4 = 1073U;
    static constexpr uint32_t header_for_f5 = 1553U;
    static constexpr uint32_t header_for_f6 = 1793U;
    static constexpr uint32_t header_for_f7 = 2401U;
    static constexpr uint32_t header_for_f8 = 2565U;
    static constexpr uint32_t header_start_f8 = 16779781U;
    static constexpr uint32_t header_end_f8   = 33556997U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M7(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M7(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M7() { if (is_owner && buf) delete buf; }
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
    void fill_f3(double v) {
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
};
class FPGA_Friendly_M8 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_f1 = 261U;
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
class FPGA_Friendly_M9 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;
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
class FPGA_Friendly_M10 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 771U;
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
    void fill_f3(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501152;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
    static constexpr uint32_t header_for_f5 = 1313U;
    static constexpr uint32_t header_for_f6 = 1569U;
    static constexpr uint32_t header_for_f7 = 1797U;
    static constexpr uint32_t header_for_f8 = 2051U;
    static constexpr uint32_t header_for_f9 = 2657U;
    static constexpr uint32_t header_for_f10 = 2913U;
    static constexpr uint32_t header_for_f11 = 3105U;
    static constexpr uint32_t header_for_f12 = 3377U;
    static constexpr uint32_t header_for_f13 = 3587U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M11(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M11(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M11() { if (is_owner && buf) delete buf; }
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
    void fill_f8(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void fill_f10(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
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
};
class FPGA_Friendly_M12 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 401040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 1057U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1797U;
    static constexpr uint32_t header_start_f5 = 16779013U;
    static constexpr uint32_t header_end_f5   = 33556229U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M12(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M12(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M12() { if (is_owner && buf) delete buf; }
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
};
class FPGA_Friendly_M13 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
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
};
class FPGA_Friendly_M14 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1104;
    static constexpr uint32_t header_for_f1 = 561U;
    static constexpr uint32_t header_for_f2 = 865U;
    static constexpr uint32_t header_for_f3 = 1027U;
    static constexpr uint32_t header_for_f4 = 1291U;
    static constexpr uint32_t header_for_f5 = 1793U;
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
class FPGA_Friendly_M15 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_for_f3 = 1585U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M15(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M15(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M15() { if (is_owner && buf) delete buf; }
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
class FPGA_Friendly_M16 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 353U;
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
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 1329U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_for_f5 = 1795U;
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
    void fill_f5(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 259U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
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
    void fill_f1(double v) {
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
class FPGA_Friendly_M19 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1057U;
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
};
class FPGA_Friendly_M20 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 2321U;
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
    void fill_f1(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301088;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 785U;
    static constexpr uint32_t header_for_f3 = 1029U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 1889U;
    static constexpr uint32_t header_for_f6 = 2053U;
    static constexpr uint32_t header_for_f7 = 2321U;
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
    void fill_f5(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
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
    void fill_f7(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101072;
    static constexpr uint32_t header_for_f1 = 609U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    static constexpr uint32_t header_for_f3 = 1553U;
    static constexpr uint32_t header_for_f4 = 2051U;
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
    void fill_f3(uint64_t v) {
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
};
class FPGA_Friendly_M23 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201088;
    static constexpr uint32_t header_for_f1 = 801U;
    static constexpr uint32_t header_for_f2 = 1285U;
    static constexpr uint32_t header_start_f2 = 16778501U;
    static constexpr uint32_t header_end_f2   = 33555717U;
    static constexpr uint32_t header_for_f3 = 1569U;
    static constexpr uint32_t header_for_f4 = 2145U;
    static constexpr uint32_t header_for_f5 = 2309U;
    static constexpr uint32_t header_for_f6 = 2571U;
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
    void fill_f6(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1088;
    static constexpr uint32_t header_for_f1 = 267U;
    static constexpr uint32_t header_for_f2 = 1057U;
    static constexpr uint32_t header_for_f3 = 1585U;
    static constexpr uint32_t header_for_f4 = 1825U;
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
};
class FPGA_Friendly_M25 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301120;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
    static constexpr uint32_t header_for_f3 = 1027U;
    static constexpr uint32_t header_for_f4 = 1809U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;
    static constexpr uint32_t header_for_f6 = 2337U;
    static constexpr uint32_t header_for_f7 = 2593U;
    static constexpr uint32_t header_for_f8 = 2833U;
    static constexpr uint32_t header_for_f9 = 3075U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M25(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M25(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M25() { if (is_owner && buf) delete buf; }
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
    void fill_f4(uint64_t v) {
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
    void fill_f8(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(double v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_start_f2 = 16778245U;
    static constexpr uint32_t header_end_f2   = 33555461U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M26(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M26(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M26() { if (is_owner && buf) delete buf; }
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
class FPGA_Friendly_M27 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201072;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1793U;
    static constexpr uint32_t header_for_f5 = 2053U;
    static constexpr uint32_t header_start_f5 = 16779269U;
    static constexpr uint32_t header_end_f5   = 33556485U;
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
};
class FPGA_Friendly_M28 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1377U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M28(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M28(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M28() { if (is_owner && buf) delete buf; }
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
    void fill_f3(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101024;
    static constexpr uint32_t header_for_f1 = 261U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M29(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M29(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M29() { if (is_owner && buf) delete buf; }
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
};
class FPGA_Friendly_M30 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 701104;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 865U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_for_f5 = 1283U;
    static constexpr uint32_t header_for_f6 = 2309U;
    static constexpr uint32_t header_for_f7 = 2565U;
    static constexpr uint32_t header_for_f8 = 2827U;
    static constexpr uint32_t header_for_f9 = 3077U;
    static constexpr uint32_t header_for_f10 = 3589U;
    static constexpr uint32_t header_for_f11 = 3845U;
    static constexpr uint32_t header_start_f11 = 16781061U;
    static constexpr uint32_t header_end_f11   = 33558277U;
    static constexpr uint32_t header_for_f12 = 4099U;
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
    void layout_f5() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f5, 4);
    }
    void fill_f5(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(uint32_t v) {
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
    void layout_f12() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f12, 4);
    }
    void fill_f12(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301120;
    static constexpr uint32_t header_for_f1 = 1541U;
    static constexpr uint32_t header_for_f2 = 1825U;
    static constexpr uint32_t header_for_f3 = 2819U;
    static constexpr uint32_t header_for_f4 = 3077U;
    static constexpr uint32_t header_for_f5 = 3333U;
    static constexpr uint32_t header_start_f5 = 16780549U;
    static constexpr uint32_t header_end_f5   = 33557765U;
    static constexpr uint32_t header_for_f6 = 3681U;
    static constexpr uint32_t header_for_f7 = 3843U;
    static constexpr uint32_t header_for_f8 = 4129U;
    static constexpr uint32_t header_for_f9 = 4363U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M31(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M31(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M31() { if (is_owner && buf) delete buf; }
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
    void fill_f3(double v) {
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
    void fill_f6(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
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
    void fill_f9(uint32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201120;
    static constexpr uint32_t header_for_f1 = 273U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_start_f2 = 16777733U;
    static constexpr uint32_t header_end_f2   = 33554949U;
    static constexpr uint32_t header_for_f3 = 1025U;
    static constexpr uint32_t header_for_f4 = 1283U;
    static constexpr uint32_t header_for_f5 = 1633U;
    static constexpr uint32_t header_for_f6 = 1841U;
    static constexpr uint32_t header_for_f7 = 2053U;
    static constexpr uint32_t header_start_f7 = 16779269U;
    static constexpr uint32_t header_end_f7   = 33556485U;
    static constexpr uint32_t header_for_f8 = 2337U;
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
    void fill_f4(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void fill_f6(int64_t v) {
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
    void layout_f8() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f8, 4);
    }
    void fill_f8(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M33 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301040;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 1541U;
    static constexpr uint32_t header_for_f4 = 1797U;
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
class FPGA_Friendly_M34 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1040;
    static constexpr uint32_t header_for_f1 = 305U;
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
};
class FPGA_Friendly_M35 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201072;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1313U;
    static constexpr uint32_t header_for_f4 = 1541U;
    static constexpr uint32_t header_start_f4 = 16778757U;
    static constexpr uint32_t header_end_f4   = 33555973U;
    static constexpr uint32_t header_for_f5 = 2819U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M35(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M35(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M35() { if (is_owner && buf) delete buf; }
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
    void fill_f5(double v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M36 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201040;
    static constexpr uint32_t header_for_f1 = 1285U;
    static constexpr uint32_t header_for_f2 = 1569U;
    static constexpr uint32_t header_for_f3 = 1797U;
    static constexpr uint32_t header_start_f3 = 16779013U;
    static constexpr uint32_t header_end_f3   = 33556229U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M36(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M36(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M36() { if (is_owner && buf) delete buf; }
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
class FPGA_Friendly_M37 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 1797U;
    static constexpr uint32_t header_start_f3 = 16779013U;
    static constexpr uint32_t header_end_f3   = 33556229U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M37(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M37(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M37() { if (is_owner && buf) delete buf; }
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
class FPGA_Friendly_M38 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 517U;
    static constexpr uint32_t header_for_f2 = 1041U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M38(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M38(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M38() { if (is_owner && buf) delete buf; }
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
    void fill_f2(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M39 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 501104;
    static constexpr uint32_t header_for_f1 = 305U;
    static constexpr uint32_t header_for_f2 = 517U;
    static constexpr uint32_t header_for_f3 = 865U;
    static constexpr uint32_t header_for_f4 = 1025U;
    static constexpr uint32_t header_for_f5 = 1329U;
    static constexpr uint32_t header_for_f6 = 1541U;
    static constexpr uint32_t header_for_f7 = 2053U;
    static constexpr uint32_t header_for_f8 = 2309U;
    static constexpr uint32_t header_for_f9 = 2565U;
    static constexpr uint32_t header_start_f9 = 16779781U;
    static constexpr uint32_t header_end_f9   = 33556997U;
    static constexpr uint32_t header_for_f10 = 2819U;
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
    void fill_f5(int64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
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
    void fill_f10(double v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M40 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_start_f1 = 16777477U;
    static constexpr uint32_t header_end_f1   = 33554693U;
    static constexpr uint32_t header_for_f2 = 801U;
    static constexpr uint32_t header_for_f3 = 1121U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M40(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M40(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M40() { if (is_owner && buf) delete buf; }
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
class FPGA_Friendly_M41 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 301120;
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 1283U;
    static constexpr uint32_t header_for_f3 = 1803U;
    static constexpr uint32_t header_for_f4 = 2145U;
    static constexpr uint32_t header_for_f5 = 2565U;
    static constexpr uint32_t header_for_f6 = 2821U;
    static constexpr uint32_t header_for_f7 = 3333U;
    static constexpr uint32_t header_start_f7 = 16780549U;
    static constexpr uint32_t header_end_f7   = 33557765U;
    static constexpr uint32_t header_for_f8 = 3681U;
    static constexpr uint32_t header_for_f9 = 3873U;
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
    void layout_f9() {
         uint8_t* p = buf->alloc_layout(16);
         memset(p, 0, 16); memcpy(p, &header_for_f9, 4);
    }
    void fill_f9(int32_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 4);
    }
};
class FPGA_Friendly_M42 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 1072;
    static constexpr uint32_t header_for_f1 = 545U;
    static constexpr uint32_t header_for_f2 = 1121U;
    static constexpr uint32_t header_for_f3 = 1313U;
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
class FPGA_Friendly_M43 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201072;
    static constexpr uint32_t header_for_f1 = 261U;
    static constexpr uint32_t header_for_f2 = 515U;
    static constexpr uint32_t header_for_f3 = 1537U;
    static constexpr uint32_t header_for_f4 = 1797U;
    static constexpr uint32_t header_start_f4 = 16779013U;
    static constexpr uint32_t header_end_f4   = 33556229U;
    static constexpr uint32_t header_for_f5 = 2563U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M43(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M43(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M43() { if (is_owner && buf) delete buf; }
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
    void fill_f5(uint64_t v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 8);
    }
};
class FPGA_Friendly_M44 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201056;
    static constexpr uint32_t header_for_f1 = 289U;
    static constexpr uint32_t header_for_f2 = 545U;
    static constexpr uint32_t header_for_f3 = 773U;
    static constexpr uint32_t header_for_f4 = 1029U;
    static constexpr uint32_t header_start_f4 = 16778245U;
    static constexpr uint32_t header_end_f4   = 33555461U;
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
class FPGA_Friendly_M45 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101040;
    static constexpr uint32_t header_for_f1 = 353U;
    static constexpr uint32_t header_for_f2 = 773U;
    static constexpr uint32_t header_start_f2 = 16777989U;
    static constexpr uint32_t header_end_f2   = 33555205U;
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
};
class FPGA_Friendly_M46 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint32_t header_for_f1 = 865U;
    static constexpr uint32_t header_for_f2 = 1029U;
    static constexpr uint32_t header_for_f3 = 3105U;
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
    void fill_f1(bool v) {
        uint8_t* p = buf->get_fill_ptr(16);
        memcpy(p + 8, &v, 1);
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

inline void run_layout_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M2 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M2(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8(raw.f8);
    wrapper.layout_f9();
    wrapper.layout_start_f10();
    FPGA_Friendly_M5 nested_f10(wrapper.get_curr_ptr(), 0);
    run_layout_M5(nested_f10, raw.f10);
    wrapper.layout_end_f10();
    wrapper.layout_f11(raw.f11);
}

inline void run_layout_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M3 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M3(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_f8(raw.f8);
}

inline void run_layout_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M4 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M4(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
}

inline void run_layout_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.layout_f1(raw.f1);
}

inline void run_layout_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8(raw.f8);
    wrapper.layout_start_f9();
    FPGA_Friendly_M7 nested_f9(wrapper.get_curr_ptr(), 0);
    run_layout_M7(nested_f9, raw.f9);
    wrapper.layout_end_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
}

inline void run_layout_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M8 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M8(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_start_f8();
    FPGA_Friendly_M10 nested_f8(wrapper.get_curr_ptr(), 0);
    run_layout_M10(nested_f8, raw.f8);
    wrapper.layout_end_f8();
}

inline void run_layout_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_start_f2();
    FPGA_Friendly_M9 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M9(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2(raw.f2);
}

inline void run_layout_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
}

inline void run_layout_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M12 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M12(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3(raw.f3);
    wrapper.layout_start_f4();
    FPGA_Friendly_M16 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M16(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8();
    wrapper.layout_f9();
    wrapper.layout_f10();
    wrapper.layout_f11();
    wrapper.layout_f12();
    wrapper.layout_f13();
}

inline void run_layout_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M13 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M13(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M15 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M15(nested_f5, raw.f5);
    wrapper.layout_end_f5();
}

inline void run_layout_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M14 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M14(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
}

inline void run_layout_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
}

inline void run_layout_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M18 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M18(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
}

inline void run_layout_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M19 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M19(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3(raw.f3);
}

inline void run_layout_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M20 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M20(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4();
}

inline void run_layout_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_start_f4();
    FPGA_Friendly_M22 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M22(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7();
}

inline void run_layout_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M23 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M23(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M24 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M24(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6();
}

inline void run_layout_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
}

inline void run_layout_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_start_f2();
    FPGA_Friendly_M26 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M26(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M29 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M29(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_start_f2();
    FPGA_Friendly_M27 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M27(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_start_f5();
    FPGA_Friendly_M28 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M28(nested_f5, raw.f5);
    wrapper.layout_end_f5();
}

inline void run_layout_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
}

inline void run_layout_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.layout_f1(raw.f1);
}

inline void run_layout_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8();
    wrapper.layout_f9(raw.f9);
    wrapper.layout_f10(raw.f10);
    wrapper.layout_start_f11();
    FPGA_Friendly_M31 nested_f11(wrapper.get_curr_ptr(), 0);
    run_layout_M31(nested_f11, raw.f11);
    wrapper.layout_end_f11();
    wrapper.layout_f12();
}

inline void run_layout_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4(raw.f4);
    wrapper.layout_start_f5();
    FPGA_Friendly_M32 nested_f5(wrapper.get_curr_ptr(), 0);
    run_layout_M32(nested_f5, raw.f5);
    wrapper.layout_end_f5();
    wrapper.layout_f6();
    wrapper.layout_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M33 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M33(nested_f2, raw.f2);
    wrapper.layout_end_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6();
    wrapper.layout_start_f7();
    FPGA_Friendly_M34 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M34(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_f8();
}

inline void run_layout_M33(FPGA_Friendly_M33& wrapper, const RawData_M33& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3(raw.f3);
    wrapper.layout_f4(raw.f4);
}

inline void run_layout_M34(FPGA_Friendly_M34& wrapper, const RawData_M34& raw) {
    wrapper.layout_f1();
}

inline void run_layout_M35(FPGA_Friendly_M35& wrapper, const RawData_M35& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M36 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M36(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
}

inline void run_layout_M36(FPGA_Friendly_M36& wrapper, const RawData_M36& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M37 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M37(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M37(FPGA_Friendly_M37& wrapper, const RawData_M37& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_start_f3();
    FPGA_Friendly_M38 nested_f3(wrapper.get_curr_ptr(), 0);
    run_layout_M38(nested_f3, raw.f3);
    wrapper.layout_end_f3();
}

inline void run_layout_M38(FPGA_Friendly_M38& wrapper, const RawData_M38& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
}

inline void run_layout_M39(FPGA_Friendly_M39& wrapper, const RawData_M39& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5();
    wrapper.layout_f6(raw.f6);
    wrapper.layout_f7(raw.f7);
    wrapper.layout_f8(raw.f8);
    wrapper.layout_start_f9();
    FPGA_Friendly_M40 nested_f9(wrapper.get_curr_ptr(), 0);
    run_layout_M40(nested_f9, raw.f9);
    wrapper.layout_end_f9();
    wrapper.layout_f10();
}

inline void run_layout_M40(FPGA_Friendly_M40& wrapper, const RawData_M40& raw) {
    wrapper.layout_start_f1();
    FPGA_Friendly_M41 nested_f1(wrapper.get_curr_ptr(), 0);
    run_layout_M41(nested_f1, raw.f1);
    wrapper.layout_end_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M41(FPGA_Friendly_M41& wrapper, const RawData_M41& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_f4();
    wrapper.layout_f5(raw.f5);
    wrapper.layout_f6(raw.f6);
    wrapper.layout_start_f7();
    FPGA_Friendly_M42 nested_f7(wrapper.get_curr_ptr(), 0);
    run_layout_M42(nested_f7, raw.f7);
    wrapper.layout_end_f7();
    wrapper.layout_f8();
    wrapper.layout_f9();
}

inline void run_layout_M42(FPGA_Friendly_M42& wrapper, const RawData_M42& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3();
}

inline void run_layout_M43(FPGA_Friendly_M43& wrapper, const RawData_M43& raw) {
    wrapper.layout_f1(raw.f1);
    wrapper.layout_f2();
    wrapper.layout_f3();
    wrapper.layout_start_f4();
    FPGA_Friendly_M44 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M44(nested_f4, raw.f4);
    wrapper.layout_end_f4();
    wrapper.layout_f5();
}

inline void run_layout_M44(FPGA_Friendly_M44& wrapper, const RawData_M44& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2();
    wrapper.layout_f3(raw.f3);
    wrapper.layout_start_f4();
    FPGA_Friendly_M45 nested_f4(wrapper.get_curr_ptr(), 0);
    run_layout_M45(nested_f4, raw.f4);
    wrapper.layout_end_f4();
}

inline void run_layout_M45(FPGA_Friendly_M45& wrapper, const RawData_M45& raw) {
    wrapper.layout_f1();
    wrapper.layout_start_f2();
    FPGA_Friendly_M46 nested_f2(wrapper.get_curr_ptr(), 0);
    run_layout_M46(nested_f2, raw.f2);
    wrapper.layout_end_f2();
}

inline void run_layout_M46(FPGA_Friendly_M46& wrapper, const RawData_M46& raw) {
    wrapper.layout_f1();
    wrapper.layout_f2(raw.f2);
    wrapper.layout_f3();
}

inline void run_fill_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M2 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M2(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_start_f10();
    FPGA_Friendly_M5 nested_f10(wrapper.get_curr_ptr(), 0);
    run_fill_M5(nested_f10, raw.f10);
    wrapper.fill_end_f10();
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M3 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M3(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M4 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M4(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_start_f9();
    FPGA_Friendly_M7 nested_f9(wrapper.get_curr_ptr(), 0);
    run_fill_M7(nested_f9, raw.f9);
    wrapper.fill_end_f9();
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
}

inline void run_fill_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M8 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M8(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_start_f8();
    FPGA_Friendly_M10 nested_f8(wrapper.get_curr_ptr(), 0);
    run_fill_M10(nested_f8, raw.f8);
    wrapper.fill_end_f8();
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
}

inline void run_fill_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M12 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M12(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M16 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M16(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
    wrapper.fill_f10(raw.f10);
    wrapper.fill_f11(raw.f11);
    wrapper.fill_f12(raw.f12);
    wrapper.fill_f13(raw.f13);
}

inline void run_fill_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M13 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M13(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_start_f5();
    FPGA_Friendly_M15 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M15(nested_f5, raw.f5);
    wrapper.fill_end_f5();
}

inline void run_fill_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M14 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M14(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_f1(raw.f1);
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
}

inline void run_fill_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M19 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M19(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M20 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M20(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M22 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M22(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
}

inline void run_fill_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M23 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M23(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M24 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M24(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
}

inline void run_fill_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M26 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M26(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M29 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M29(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M27 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M27(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M28 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M28(nested_f5, raw.f5);
    wrapper.fill_end_f5();
}

inline void run_fill_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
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
    FPGA_Friendly_M31 nested_f11(wrapper.get_curr_ptr(), 0);
    run_fill_M31(nested_f11, raw.f11);
    wrapper.fill_end_f11();
    wrapper.fill_f12(raw.f12);
}

inline void run_fill_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_start_f5();
    FPGA_Friendly_M32 nested_f5(wrapper.get_curr_ptr(), 0);
    run_fill_M32(nested_f5, raw.f5);
    wrapper.fill_end_f5();
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M33 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M33(nested_f2, raw.f2);
    wrapper.fill_end_f2();
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M34 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M34(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_f8(raw.f8);
}

inline void run_fill_M33(FPGA_Friendly_M33& wrapper, const RawData_M33& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
}

inline void run_fill_M34(FPGA_Friendly_M34& wrapper, const RawData_M34& raw) {
    wrapper.fill_f1(raw.f1);
}

inline void run_fill_M35(FPGA_Friendly_M35& wrapper, const RawData_M35& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M36 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M36(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M36(FPGA_Friendly_M36& wrapper, const RawData_M36& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M37 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M37(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M37(FPGA_Friendly_M37& wrapper, const RawData_M37& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_start_f3();
    FPGA_Friendly_M38 nested_f3(wrapper.get_curr_ptr(), 0);
    run_fill_M38(nested_f3, raw.f3);
    wrapper.fill_end_f3();
}

inline void run_fill_M38(FPGA_Friendly_M38& wrapper, const RawData_M38& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
}

inline void run_fill_M39(FPGA_Friendly_M39& wrapper, const RawData_M39& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_f7(raw.f7);
    wrapper.fill_f8(raw.f8);
    wrapper.fill_start_f9();
    FPGA_Friendly_M40 nested_f9(wrapper.get_curr_ptr(), 0);
    run_fill_M40(nested_f9, raw.f9);
    wrapper.fill_end_f9();
    wrapper.fill_f10(raw.f10);
}

inline void run_fill_M40(FPGA_Friendly_M40& wrapper, const RawData_M40& raw) {
    wrapper.fill_start_f1();
    FPGA_Friendly_M41 nested_f1(wrapper.get_curr_ptr(), 0);
    run_fill_M41(nested_f1, raw.f1);
    wrapper.fill_end_f1();
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M41(FPGA_Friendly_M41& wrapper, const RawData_M41& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_f4(raw.f4);
    wrapper.fill_f5(raw.f5);
    wrapper.fill_f6(raw.f6);
    wrapper.fill_start_f7();
    FPGA_Friendly_M42 nested_f7(wrapper.get_curr_ptr(), 0);
    run_fill_M42(nested_f7, raw.f7);
    wrapper.fill_end_f7();
    wrapper.fill_f8(raw.f8);
    wrapper.fill_f9(raw.f9);
}

inline void run_fill_M42(FPGA_Friendly_M42& wrapper, const RawData_M42& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

inline void run_fill_M43(FPGA_Friendly_M43& wrapper, const RawData_M43& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M44 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M44(nested_f4, raw.f4);
    wrapper.fill_end_f4();
    wrapper.fill_f5(raw.f5);
}

inline void run_fill_M44(FPGA_Friendly_M44& wrapper, const RawData_M44& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
    wrapper.fill_start_f4();
    FPGA_Friendly_M45 nested_f4(wrapper.get_curr_ptr(), 0);
    run_fill_M45(nested_f4, raw.f4);
    wrapper.fill_end_f4();
}

inline void run_fill_M45(FPGA_Friendly_M45& wrapper, const RawData_M45& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_start_f2();
    FPGA_Friendly_M46 nested_f2(wrapper.get_curr_ptr(), 0);
    run_fill_M46(nested_f2, raw.f2);
    wrapper.fill_end_f2();
}

inline void run_fill_M46(FPGA_Friendly_M46& wrapper, const RawData_M46& raw) {
    wrapper.fill_f1(raw.f1);
    wrapper.fill_f2(raw.f2);
    wrapper.fill_f3(raw.f3);
}

