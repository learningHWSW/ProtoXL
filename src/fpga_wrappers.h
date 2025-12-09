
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
#include <algorithm>

class FPGA_Friendly_Product {
public:
    // --> Hardware Alignment Settings
    static constexpr size_t BLOCK_SIZE      = 32;   // Data alignment unit (e.g., Flit size)
    static constexpr size_t HEADER_OFFSET   = 8;    // Offset for header data within a block

    // --> Memory Management Settings
    static constexpr size_t INIT_CAPACITY   = 1024; // Initial buffer size in bytes
    static constexpr size_t DEFAULT_GF      = 10;    // Default Geometric Growth Factor
    static constexpr size_t STRING_THRESHOLD= 1024; // Optimization threshold for large strings

    struct DynBuf {
        uint8_t* data = nullptr;
        size_t size = 0;
        size_t capacity = 0;
        size_t growth_factor = 2; // Controlled per instance

        // Diagnostics
        size_t memcpy_cnt = 0;
        size_t realloc_cnt = 0;

        // Constructor: Initialize with specific growth factor
        DynBuf(size_t gf) : growth_factor(gf) {
            if (growth_factor < 2) growth_factor = 2; // Enforce minimum growth rate
            capacity = INIT_CAPACITY;
            data = new uint8_t[capacity];
        }

        ~DynBuf() { delete[] data; }

        // Reserve memory: Implements Geometric Expansion
        void reserve(size_t n) {
            if (n <= capacity) return;

            realloc_cnt++;
            size_t new_cap = capacity;
            if (new_cap == 0) new_cap = INIT_CAPACITY;

            // Expand capacity until it fits "n"
            while (new_cap < n) {
                size_t next_cap = new_cap * growth_factor;
                if (next_cap < new_cap) { new_cap = n; break; } // Handle overflow
                new_cap = next_cap;
            }

            // Reallocate and migrate data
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

    // -------------------------------------------------------------
    // Member Variables
    // -------------------------------------------------------------
    DynBuf flat_buf;
    size_t tmp_off = BLOCK_SIZE; // Current write offset (skips initial block)
    size_t total_memcpy_cnt = 0;

    size_t blk_count_for_f1 = 0;
    size_t blk_count_for_f2 = 0;

    explicit FPGA_Friendly_Product(size_t gf = DEFAULT_GF) : flat_buf(gf) {
        // Pre-reserve memory to minimize early reallocations
        flat_buf.reserve(200032);
    }

    // Helper: Wrapper for memcpy to track statistics
    void tracked_memcpy(void* dest, const void* src, size_t n) {
        if (n > 0) {
            total_memcpy_cnt++;
            memcpy(dest, src, n);
        }
    }

    // Setter for String/Bytes: f1
    void set_f1(const std::string &s) {
        size_t ro = tmp_off;
        size_t len = s.size();

        // Calculate required space with alignment
        size_t needed_size = HEADER_OFFSET + len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        // Optimize: Reserve in advance if string is large
        if (needed_size > STRING_THRESHOLD) flat_buf.reserve(ro + aligned_size);

        // Write Header (Custom Protocol)
        flat_buf.data[ro + 0] = 1;
        flat_buf.data[ro + 1] = 2;

        // Write Payload
        tracked_memcpy(&flat_buf.data[ro + HEADER_OFFSET], s.data(), len);

        // Update State
        blk_count_for_f1 = aligned_size / BLOCK_SIZE;
        tmp_off += aligned_size;
        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;
    }

    // Setter for String/Bytes: f2
    void set_f2(const std::string &s) {
        size_t ro = tmp_off;
        size_t len = s.size();

        // Calculate required space with alignment
        size_t needed_size = HEADER_OFFSET + len;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        // Optimize: Reserve in advance if string is large
        if (needed_size > STRING_THRESHOLD) flat_buf.reserve(ro + aligned_size);

        // Write Header (Custom Protocol)
        flat_buf.data[ro + 0] = 1;
        flat_buf.data[ro + 1] = 2;

        // Write Payload
        tracked_memcpy(&flat_buf.data[ro + HEADER_OFFSET], s.data(), len);

        // Update State
        blk_count_for_f2 = aligned_size / BLOCK_SIZE;
        tmp_off += aligned_size;
        if (tmp_off > flat_buf.size) flat_buf.size = tmp_off;
    }

    void print_stats() const {
        printf("=== Stats for Product ===\n");
        printf("    [Config] Growth Factor : x%zu\n", flat_buf.growth_factor);
        printf("    [Memory] Capacity      : %zu bytes\n", flat_buf.capacity);
        printf("    [Memory] Used Size     : %zu bytes\n", flat_buf.size);
        printf("    [Perf]   Reallocations : %zu\n", flat_buf.realloc_cnt);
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