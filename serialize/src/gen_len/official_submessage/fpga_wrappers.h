
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>

enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };

// [Global Shared Buffer]
struct DynBuf {
    uint8_t* data = nullptr;
    size_t capacity = 0;
    size_t offset = 0; // Current write position
    size_t growth_factor = 2;

    DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), growth_factor(gf) {
        data = new uint8_t[capacity];
        offset = 0;
    }
    ~DynBuf() { if(data) delete[] data; }

    void reserve(size_t n) {
        if (n <= capacity) return;
        size_t new_cap = capacity;
        if (new_cap == 0) new_cap = 1024;
        while (new_cap < n) {
            size_t next_cap = new_cap * growth_factor;
            if (next_cap < new_cap) { new_cap = n; break; }
            new_cap = next_cap;
        }
        uint8_t* newbuf = new uint8_t[new_cap];
        if (offset > 0) memcpy(newbuf, data, offset);
        delete[] data;
        data = newbuf;
        capacity = new_cap;
    }

    // Returns pointer to current write head and advances
    uint8_t* alloc(size_t size) {
        if (offset + size > capacity) {
            reserve(offset + size);
        }
        uint8_t* ptr = data + offset;
        offset += size;
        return ptr;
    }

    // Returns pointer without advancing (for direct manual writes)
    uint8_t* current() {
        return data + offset;
    }

    void advance(size_t size) {
        offset += size;
    }
};

class FPGA_Friendly_SubMessage {
public:
    static constexpr size_t BLOCK_SIZE = 32;
    static constexpr size_t HEADER_OFFSET = 8;
    static constexpr size_t INITIAL_ALLOC_SIZE = 1312;
    static constexpr uint64_t header_for_sub_id = 16908289ULL;
    static constexpr uint64_t header_for_sub_name = 33554945ULL;

    DynBuf* buf = nullptr;
    bool is_owner = false;

    explicit FPGA_Friendly_SubMessage(size_t gf = 2) {
        buf = new DynBuf(gf, INITIAL_ALLOC_SIZE);
        is_owner = true;
        // Reserve initial block for safety if needed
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
        size_t needed = HEADER_OFFSET + s_len;
        size_t aligned = ((needed + 31) / 32) * 32;
        uint8_t* ptr = buf->alloc(aligned);
        memcpy(ptr, &header_for_sub_name, 8);
        uint16_t store_len = (uint16_t)s_len;
        memcpy(ptr + 5, &store_len, 2);
        memcpy(ptr + 8, s_ptr, s_len);
    }

    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }
    size_t total_blocks() const { return buf->offset / BLOCK_SIZE; }
};
class FPGA_Friendly_Product {
public:
    static constexpr size_t BLOCK_SIZE = 32;
    static constexpr size_t HEADER_OFFSET = 8;
    static constexpr size_t INITIAL_ALLOC_SIZE = 3072;
    static constexpr uint64_t header_for_f1 = 16777729ULL;

    DynBuf* buf = nullptr;
    bool is_owner = false;

    explicit FPGA_Friendly_Product(size_t gf = 2) {
        buf = new DynBuf(gf, INITIAL_ALLOC_SIZE);
        is_owner = true;
        // Reserve initial block for safety if needed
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