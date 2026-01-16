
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
<<<<<<< HEAD
    static constexpr size_t HEADER_OFFSET = 8;
    static constexpr size_t INITIAL_ALLOC_SIZE = 101056;
    static constexpr uint64_t header_for_sub_id = 16908289ULL;
    static constexpr uint64_t header_for_sub_name = 33554945ULL;

    DynBuf* buf = nullptr;
    bool is_owner = false;

    explicit FPGA_Friendly_SubMessage(size_t gf = 2) {
        buf = new DynBuf(gf, INITIAL_ALLOC_SIZE);
        is_owner = true;
        // Reserve initial block for safety/alignment
        buf->reserve(BLOCK_SIZE);
    }
    explicit FPGA_Friendly_SubMessage(DynBuf* shared_buf) {
        buf = shared_buf;
        is_owner = false;
    }
    ~FPGA_Friendly_SubMessage() {
        if (is_owner && buf) delete buf;
    }
    DynBuf* get_buffer() { return buf; }

    void set_sub_id(int32_t v) {
        uint8_t* ptr = buf->alloc(BLOCK_SIZE);
        memcpy(ptr, &header_for_sub_id, 8);
        memcpy(ptr + 8, &v, 4);
    }

    void set_sub_name(const char* s_ptr, size_t s_len) {
        // Force Payload to start at next 16-byte boundary
        size_t data_aligned = ((s_len + 15) / 16) * 16;
        size_t total_size = 16 + data_aligned;
        uint8_t* ptr = buf->alloc(total_size);
       memcpy(ptr, &header_for_sub_name, 8);
        ptr[7] = 0;
        uint16_t store_len = (uint16_t)s_len;
        memcpy(ptr + 5, &store_len, 2);
        // Data starts at offset 16 (next line)
        if (s_len > 0) memcpy(ptr + 16, s_ptr, s_len);
    }

    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
    size_t total_blocks() const { return buf->offset / BLOCK_SIZE; }
};
class FPGA_Friendly_Product {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t HEADER_OFFSET = 8;
    static constexpr size_t INITIAL_ALLOC_SIZE = 3072;
=======
    static constexpr size_t INITIAL_ALLOC_SIZE = 208;
>>>>>>> nested_test
    static constexpr uint64_t header_for_f1 = 16777729ULL;
    static constexpr uint64_t header_for_f2 = 33619969ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M1(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M1(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M1() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void start_f1() { uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f1, 8); p[7] |= 0x01; }
    void end_f1()   { uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f1, 8); p[7] |= 0x02; }
    void set_f2(uint64_t v) {
        uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f2, 8); memcpy(p+8, &v, 8);
    }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
class FPGA_Friendly_M2 {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t INITIAL_ALLOC_SIZE = 240;
    static constexpr uint64_t header_for_f1 = 16973825ULL;
    static constexpr uint64_t header_for_f2 = 33554945ULL;
    static constexpr uint64_t header_for_f3 = 50528257ULL;
    static constexpr uint64_t header_for_f4 = 67239937ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M2(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M2(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M2() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void set_f1(int64_t v) {
        uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f1, 8); memcpy(p+8, &v, 8);
    }
    void start_f2() { uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f2, 8); p[7] |= 0x01; }
    void end_f2()   { uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f2, 8); p[7] |= 0x02; }
    void set_f3(int64_t v) {
        uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f3, 8); memcpy(p+8, &v, 8);
    }
    void set_f4(int32_t v) {
        uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f4, 8); memcpy(p+8, &v, 4);
    }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
class FPGA_Friendly_M3 {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t INITIAL_ALLOC_SIZE = 192;
    static constexpr uint64_t header_for_f1 = 16777729ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M3(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M3(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M3() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void start_f1() { uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f1, 8); p[7] |= 0x01; }
    void end_f1()   { uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f1, 8); p[7] |= 0x02; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
class FPGA_Friendly_M4 {
public:
    static constexpr size_t BLOCK_SIZE = 16;
    static constexpr size_t INITIAL_ALLOC_SIZE = 96;
    static constexpr uint64_t header_for_f1 = 16777217ULL;
    static constexpr uint64_t header_for_f2 = 33751041ULL;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M4(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M4(DynBuf* shared_buf) { buf = shared_buf; is_owner = false; }
    ~FPGA_Friendly_M4() { if (is_owner && buf) delete buf; }
    DynBuf* get_buffer() { return buf; }

    void set_f1(uint32_t v) {
        uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f1, 8); memcpy(p+8, &v, 4);
    }
    void set_f2(int64_t v) {
        uint8_t* p = buf->alloc(BLOCK_SIZE); memcpy(p, &header_for_f2, 8); memcpy(p+8, &v, 8);
    }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
};
