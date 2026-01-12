
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <cstdlib>
#include <algorithm>

// Compiler hints for performance
#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x)   __builtin_expect(!!(x), 1)
    #define UNLIKELY(x) __builtin_expect(!!(x), 0)
    #define FORCE_INLINE __attribute__((always_inline)) inline
#else
    #define LIKELY(x)   (x)
    #define UNLIKELY(x) (x)
    #define FORCE_INLINE inline
#endif

enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };

// [Global Shared Buffer - Extreme Optimization Edition]
struct DynBuf {
    uint8_t* data;
    size_t capacity;
    size_t offset; // Current write position
    size_t growth_factor;

    DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), offset(0), growth_factor(gf) {
        // Use malloc for speed (no initialization overhead)
        data = (uint8_t*)std::malloc(capacity);
        if (!data) {
            std::cerr << "DynBuf: Memory allocation failed" << std::endl;
            exit(1);
        }
    }

    ~DynBuf() { 
        if(data) std::free(data); 
    }

    // Slow path: separated to keep alloc small and inlinable
    void grow(size_t required_size) {
        size_t new_cap = capacity;
        if (new_cap == 0) new_cap = 1024;

        while (new_cap < required_size) {
            size_t next_cap = new_cap * growth_factor;
            if (next_cap < new_cap) { new_cap = required_size; break; } // Overflow check
            new_cap = next_cap;
        }

        // realloc is usually faster than new + memcpy + delete
        uint8_t* new_data = (uint8_t*)std::realloc(data, new_cap);
        if (UNLIKELY(!new_data)) {
            std::cerr << "DynBuf: Reallocation failed" << std::endl;
            exit(1);
        }
        data = new_data;
        capacity = new_cap;
    }

    void reserve(size_t n) {
         if (n > capacity) grow(n);
    }

    // [HOT PATH] Returns pointer to current write head and advances
    // This function will be pasted directly into the caller code (Inlining)
    FORCE_INLINE uint8_t* alloc(size_t size) {
        // Predict that resize is NOT needed
        if (UNLIKELY(offset + size > capacity)) {
            grow(offset + size);
        }
        uint8_t* ptr = data + offset;
        offset += size;
        return ptr;
    }

    // Returns pointer without advancing (for direct manual writes)
    FORCE_INLINE uint8_t* current() const {
        return data + offset;
    }

    FORCE_INLINE void advance(size_t size) {
        offset += size;
    }
};

class FPGA_Friendly_SubMessage {
public:
    static constexpr size_t BLOCK_SIZE = 16;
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
    static constexpr uint64_t header_for_f1 = 16777729ULL;

    DynBuf* buf = nullptr;
    bool is_owner = false;

    explicit FPGA_Friendly_Product(size_t gf = 2) {
        buf = new DynBuf(gf, INITIAL_ALLOC_SIZE);
        is_owner = true;
        // Reserve initial block for safety/alignment
        buf->reserve(BLOCK_SIZE);
    }
    explicit FPGA_Friendly_Product(DynBuf* shared_buf) {
        buf = shared_buf;
        is_owner = false;
    }
    ~FPGA_Friendly_Product() {
        if (is_owner && buf) delete buf;
    }
    DynBuf* get_buffer() { return buf; }

    // [SubMessage Start] Field: f1
    void start_f1() {
        uint8_t* ptr = buf->alloc(BLOCK_SIZE);
        memcpy(ptr, &header_for_f1, 8);
        ptr[7] |= 0x01; // IS_START
    }

    // [SubMessage End] Field: f1
    void end_f1() {
        uint8_t* ptr = buf->alloc(BLOCK_SIZE);
        memcpy(ptr, &header_for_f1, 8);
        ptr[7] |= 0x02; // IS_END
    }


    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
    size_t total_blocks() const { return buf->offset / BLOCK_SIZE; }
};