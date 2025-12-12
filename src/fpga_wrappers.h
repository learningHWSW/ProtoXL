
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>

enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };

class FPGA_Friendly_Product {
public:
    // --> Hardware Alignment Settings
    static constexpr size_t BLOCK_SIZE      = 32;   // Data alignment unit
    static constexpr size_t HEADER_OFFSET   = 8;    // Offset for header data

    // --> Memory Management Settings
    static constexpr size_t INITIAL_ALLOC_SIZE = 200032;
    static constexpr size_t DEFAULT_GF      = 10;

    struct DynBuf {
        uint8_t* data = nullptr;
        size_t size = 0;
        size_t capacity = 0;
        size_t growth_factor = DEFAULT_GF;

        // Diagnostics
        size_t memcpy_cnt = 0;
        size_t realloc_cnt = 0;

        DynBuf(size_t gf, size_t init_cap) : growth_factor(gf), capacity(init_cap) {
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
    size_t total_memcpy_cnt = 0;

    size_t blk_count_for_f1 = 0;
    size_t blk_count_for_f2 = 0;

    explicit FPGA_Friendly_Product(size_t gf = DEFAULT_GF) 
        : flat_buf(gf, INITIAL_ALLOC_SIZE) {
        // Buffer is already allocated to INITIAL_ALLOC_SIZE. No reserve calls needed here.
    }

    // Setter for String/Bytes: f1
    void set_f1(const char* s_ptr, size_t s_len) {
        size_t ro = tmp_off;

        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
        }

        flat_buf.data[ro + 0] = 1;
        flat_buf.data[ro + 1] = 2;

        if (s_len > 0) {
            total_memcpy_cnt++;
            memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);
        }

        blk_count_for_f1 = aligned_size / BLOCK_SIZE;
        tmp_off += aligned_size;
        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;
    }

    // Setter for String/Bytes: f2
    void set_f2(const char* s_ptr, size_t s_len) {
        size_t ro = tmp_off;

        size_t needed_size = HEADER_OFFSET + s_len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
        }

        flat_buf.data[ro + 0] = 1;
        flat_buf.data[ro + 1] = 2;

        if (s_len > 0) {
            total_memcpy_cnt++;
            memcpy(&flat_buf.data[ro + HEADER_OFFSET], s_ptr, s_len);
        }

        blk_count_for_f2 = aligned_size / BLOCK_SIZE;
        tmp_off += aligned_size;
        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;
    }

    void print_stats() const {
        printf("=== Stats for Product ===\n");
        printf("    [Memory] Capacity      : %zu bytes\n", flat_buf.capacity);
        printf("    [Memory] Used Size     : %zu bytes\n", flat_buf.size);
        printf("    [Perf]   Reallocations : %zu\n", flat_buf.realloc_cnt);
        printf("    [Perf]   Memcpy Calls  : %zu\n", flat_buf.memcpy_cnt + total_memcpy_cnt);
        printf("========================================\n");
    }

    const uint8_t* data() const { return flat_buf.data; }
    size_t size() const { return flat_buf.size; }
    size_t total_blocks() const {
        size_t sum = 0;
        sum += blk_count_for_f1;
        sum += blk_count_for_f2;
        return sum;
    }
};