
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
    size_t offset; 
    size_t growth_factor;

    DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), offset(0), growth_factor(gf) {
        data = (uint8_t*)std::malloc(capacity);
        if (!data) exit(1);
    }
    ~DynBuf() { if(data) std::free(data); }

    void reserve(size_t required_size) {
        if (capacity < required_size) {
            grow(required_size);
        }
    }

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

    FORCE_INLINE uint8_t* alloc(size_t size) {
        if (UNLIKELY(offset + size > capacity)) grow(offset + size);
        uint8_t* ptr = data + offset;
        offset += size;
        return ptr;
    }
};

class FPGA_Friendly_M1 {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t INITIAL_ALLOC_SIZE = 300032;
    static constexpr uint64_t header_for_f1 = 16777729ULL;
    static constexpr uint64_t header_for_f2 = 33751041ULL;
    static constexpr uint64_t header_for_f3 = 50462721ULL;
    static constexpr uint64_t header_for_f4 = 67109377ULL;
    static constexpr uint64_t header_start_f4 = 72057594105037313ULL;
    static constexpr uint64_t header_end_f4   = 144115188142965249ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M1(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M1(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M1() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void set_f1(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f1, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    void set_f2(int64_t v) {
        memcpy(buf->data + buf->offset, &header_for_f2, 8);
        memcpy(buf->data + buf->offset + 8, &v, 8);
        buf->offset += 16;
    }
    void set_f3(int32_t v) {
        memcpy(buf->data + buf->offset, &header_for_f3, 8);
        memcpy(buf->data + buf->offset + 8, &v, 4);
        buf->offset += 16;
    }
    void start_f4() {
        memcpy(buf->data + buf->offset, &header_start_f4, 8);
        buf->offset += 16;
    }
    void end_f4()   {
        memcpy(buf->data + buf->offset, &header_end_f4, 8);
        buf->offset += 16;
    }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
class FPGA_Friendly_M2 {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t INITIAL_ALLOC_SIZE = 400000;
    static constexpr uint64_t header_for_f1 = 16777729ULL;
    static constexpr uint64_t header_start_f1 = 72057594054705665ULL;
    static constexpr uint64_t header_end_f1   = 144115188092633601ULL;
    static constexpr uint64_t header_for_f2 = 33554945ULL;
    static constexpr uint64_t header_start_f2 = 72057594071482881ULL;
    static constexpr uint64_t header_end_f2   = 144115188109410817ULL;
    static constexpr uint64_t header_for_f3 = 50332161ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M2(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M2(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M2() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void start_f1() {
        memcpy(buf->data + buf->offset, &header_start_f1, 8);
        buf->offset += 16;
    }
    void end_f1()   {
        memcpy(buf->data + buf->offset, &header_end_f1, 8);
        buf->offset += 16;
    }
    void start_f2() {
        memcpy(buf->data + buf->offset, &header_start_f2, 8);
        buf->offset += 16;
    }
    void end_f2()   {
        memcpy(buf->data + buf->offset, &header_end_f2, 8);
        buf->offset += 16;
    }
    void set_f3(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f3, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
class FPGA_Friendly_M3 {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t INITIAL_ALLOC_SIZE = 100032;
    static constexpr uint64_t header_for_f1 = 16973825ULL;
    static constexpr uint64_t header_for_f2 = 33554433ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M3(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M3(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M3() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void set_f1(int64_t v) {
        memcpy(buf->data + buf->offset, &header_for_f1, 8);
        memcpy(buf->data + buf->offset + 8, &v, 8);
        buf->offset += 16;
    }
    void set_f2(uint32_t v) {
        memcpy(buf->data + buf->offset, &header_for_f2, 8);
        memcpy(buf->data + buf->offset + 8, &v, 4);
        buf->offset += 16;
    }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
class FPGA_Friendly_M4 {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t INITIAL_ALLOC_SIZE = 200000;
    static constexpr uint64_t header_for_f1 = 16777729ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M4(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M4(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M4() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void set_f1(const std::string& s) {
        size_t len = s.size();
        size_t data_aligned = (len == 0) ? 0 : ((len + 15) / 16) * 16;
        uint8_t* p = buf->alloc(16 + data_aligned);
        memcpy(p, &header_for_f1, 8);
        p[7] = 0; uint16_t l = (uint16_t)len; memcpy(p+5, &l, 2);
        memset(p+8, 0, 8);
        if (len > 0) memcpy(p+16, s.data(), len);
    }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
