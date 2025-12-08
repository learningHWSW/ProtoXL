
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>

enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };

#include <cstdio>
#include <cstring>
#include <cstdint>
#include <string>

class DynBuf {
public:
    uint8_t* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;
    size_t growth_factor = 1;
    size_t memcpy_cnt = 0;
    size_t realloc_cnt = 0;
    size_t total_expanded_units = 0;

    DynBuf(size_t initial = 256, size_t gf = 1) : growth_factor(gf) {
        if (growth_factor < 1) growth_factor = 1;
        size_t unit = 1024 * growth_factor;
        capacity = ((initial + unit - 1) / unit) * unit;
        data = new uint8_t[capacity];
    }

    ~DynBuf() { delete[] data; }

    void reserve(size_t n) {
        if (n <= capacity) return;

        realloc_cnt++;

        size_t unit = 1024 * growth_factor;
        size_t new_cap = ((n + unit - 1) / unit) * unit;

        if (new_cap > capacity) {
            size_t diff = new_cap - capacity;
            total_expanded_units += (diff / unit);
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

    void resize(size_t n) {
        reserve(n);
        size = n;
    }
};

class FPGA_Friendly_Product {
public:
    DynBuf flat_buf;
    size_t memcpy_cnt = 0;

    static constexpr size_t HDR = 32;
    static constexpr size_t STR_SLOT = 1024;

    void tracked_memcpy(void* dest, const void* src, size_t n) {
        if (n > 0) {
            memcpy_cnt++;
            memcpy(dest, src, n);
        }
    }

    size_t blk_count_for_f1 = 0;

    FPGA_Friendly_Product(size_t gf = 1) : flat_buf(HDR + 1056, gf) {}

    size_t tmp_off = HDR;

    void set_f1(const std::string &s) {
        size_t ro = tmp_off;
        size_t len = s.size();

        if (len > STR_SLOT) flat_buf.reserve(ro + 32 + len);

        flat_buf.data[ro + 0] = 1;
        flat_buf.data[ro + 1] = 2;

        size_t first_len = (len <= 24) ? len : 24;
        tracked_memcpy(&flat_buf.data[ro + 8], s.data(), first_len);
        ro += 32;

        size_t offset = 24;
        size_t blocks = 1;
        while (offset < len) {
            size_t chunk_len = (len - offset >= 32) ? 32 : (len - offset);
            tracked_memcpy(&flat_buf.data[ro], s.data() + offset, chunk_len);
            offset += chunk_len;
            ro += 32;
            blocks++;
        }
        blk_count_for_f1 = blocks;
        tmp_off = ro;
        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;
    }

    void print_stats() const {
        printf("=== Memory Stats for Product ===\n");
        printf("  [Configuration]\n");
        printf("    - Growth Factor (GF) : %zu\n", flat_buf.growth_factor);
        printf("    - Unit Size (1024*GF): %zu bytes\n", flat_buf.growth_factor * 1024);
        printf("  [Expansion History]\n");
        printf("    - Expansion Events   : %zu times (Function calls)\n", flat_buf.realloc_cnt);
        printf("    - Total Units Added  : %zu units\n", flat_buf.total_expanded_units);
        printf("      (Total Added Bytes : %zu bytes)\n", flat_buf.total_expanded_units * (flat_buf.growth_factor * 1024));
        printf("  [Final Status]\n");
        printf("    - Final Capacity     : %zu bytes\n", flat_buf.capacity);
        printf("    - Memcpy Overhead    : %zu (Internal Realloc) + %zu (Data Copy) = %zu\n", 
               flat_buf.memcpy_cnt, memcpy_cnt, flat_buf.memcpy_cnt + memcpy_cnt);
        printf("========================================\n");
    }

    const uint8_t* data() const { return flat_buf.data; }
    size_t size() const { return flat_buf.size; }
    size_t total_blocks() const {
        size_t sum = 0;
        sum += blk_count_for_f1;
        return sum;
    }
};
