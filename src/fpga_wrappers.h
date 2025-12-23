
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>

// FPGA Friendly Header Layout Constants

class FPGA_Friendly_Product {
public:
    static constexpr size_t BLOCK_SIZE      = 32;
    static constexpr size_t HEADER_OFFSET   = 8; 
    static constexpr size_t INITIAL_ALLOC_SIZE = 2048;
    static constexpr size_t DEFAULT_GF      = 10;

    static constexpr uint32_t header_for_f1 = 16777521;
    static constexpr uint32_t header_for_f2 = 16777777;


struct DynBuf {
    uint8_t* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;
    size_t growth_factor = DEFAULT_GF;
    size_t memcpy_cnt = 0;
    size_t realloc_cnt = 0;

    DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), growth_factor(gf) {
        data = new uint8_t[capacity];
    }
    ~DynBuf() { delete[] data; }
    void reserve(size_t n) {
        if (n <= capacity) return;
        realloc_cnt++;
        size_t new_cap = capacity;
        if (new_cap == 0) new_cap = 1024;
        while (new_cap < n) {
            size_t next_cap = new_cap * growth_factor;
            if (next_cap < new_cap) { new_cap = n; break; }
            new_cap = next_cap;
        }
        uint8_t* newbuf = new uint8_t[new_cap];
        if (size > 0) {
            memcpy_cnt++;
            memcpy(newbuf, data, size);
        }
        delete[] data;
        data = newbuf;
        capacity = new_cap;
    }
};

    DynBuf flat_buf;
    size_t tmp_off = BLOCK_SIZE;
    uint8_t* cursor = nullptr;
    size_t total_memcpy_cnt = 0;

    explicit FPGA_Friendly_Product(size_t gf = DEFAULT_GF) 
        : flat_buf(gf, INITIAL_ALLOC_SIZE) {
        cursor = flat_buf.data + tmp_off;
    }

    // [Repeated int64] Field: f1
    void set_f1(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        // 1. Write Meta (Word 0)
       memcpy(&flat_buf.data[ro], &header_for_f1, 4);

        // 2. Write Total Length (Word 1)
       uint32_t t_len = (uint32_t)total_payload_size;
        memcpy(&flat_buf.data[ro + 4], &t_len, 4);

        // 3. Write Data Contiguously
        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

            total_memcpy_cnt+=3;

        tmp_off += aligned_size;
        flat_buf.size = tmp_off;
        cursor = flat_buf.data + tmp_off;
    }

    // [Repeated int64] Field: f2
    void set_f2(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;
        if (ro + aligned_size > flat_buf.capacity) flat_buf.reserve(ro + aligned_size);

        // 1. Write Meta (Word 0)
       memcpy(&flat_buf.data[ro], &header_for_f2, 4);

        // 2. Write Total Length (Word 1)
       uint32_t t_len = (uint32_t)total_payload_size;
        memcpy(&flat_buf.data[ro + 4], &t_len, 4);

        // 3. Write Data Contiguously
        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

            total_memcpy_cnt+=3;

        tmp_off += aligned_size;
        flat_buf.size = tmp_off;
        cursor = flat_buf.data + tmp_off;
    }

    void print_stats() const {
        printf("=== Stats for Product ===\n");
        printf("    [Memory] Capacity      : %zu bytes\n", flat_buf.capacity);
        printf("    [Memory] Used Size     : %zu bytes\n", (size_t)(cursor - flat_buf.data));
        printf("    [Perf]   Memcpy Calls  : %zu\n", flat_buf.memcpy_cnt + total_memcpy_cnt);
        printf("========================================\n");
    }

    const uint8_t* data() const { return flat_buf.data; }
    size_t size() const { return cursor - flat_buf.data; }
    size_t total_blocks() const {
        return ((cursor - flat_buf.data) / BLOCK_SIZE) - 1;
    }
};