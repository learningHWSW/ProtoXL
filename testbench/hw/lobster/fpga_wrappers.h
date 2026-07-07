
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <cstdlib>
#include <algorithm>
#include "workload.h"

#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x)   __builtin_expect(!!(x), 1)
    #define UNLIKELY(x) __builtin_expect(!!(x), 0)
    #define FORCE_INLINE __attribute__((always_inline)) inline
#else
    #define LIKELY(x)   (x)
    #define UNLIKELY(x) (x)
    #define FORCE_INLINE inline
#endif

class FPGA_Friendly_M27 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M27() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M28 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M28() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M5() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M8() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M11() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M21() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M1 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M1() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M4 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M4() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M7() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M23() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M19() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M13 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M13() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M32() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M9() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M15() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M16() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M17() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M10() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M18() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M29() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M31() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M22() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M2 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M2() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M25() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M20() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M6() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M30 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M30() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M26() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M14() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M24() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M12() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr uint32_t header_for_time_ns = 273U;
    static constexpr uint32_t header_packed_start_time_ns = 83886353U;
    static constexpr uint32_t header_end_time_ns   = 100663569U;
    static constexpr uint32_t header_for_event_type = 513U;
    static constexpr uint32_t header_packed_start_event_type = 83886593U;
    static constexpr uint32_t header_end_event_type   = 100663809U;
    static constexpr uint32_t header_for_order_id = 769U;
    static constexpr uint32_t header_packed_start_order_id = 83886849U;
    static constexpr uint32_t header_end_order_id   = 100664065U;
    static constexpr uint32_t header_for_size = 1025U;
    static constexpr uint32_t header_packed_start_size = 83887105U;
    static constexpr uint32_t header_end_size   = 100664321U;
    static constexpr uint32_t header_for_price = 1281U;
    static constexpr uint32_t header_packed_start_price = 83887361U;
    static constexpr uint32_t header_end_price   = 100664577U;
    static constexpr uint32_t header_for_side = 1537U;
    static constexpr uint32_t header_packed_start_side = 83887617U;
    static constexpr uint32_t header_end_side   = 100664833U;

    std::vector<uint64_t> header_time_ns;
    std::vector<uint64_t> header_event_type;
    std::vector<uint64_t> header_order_id;
    std::vector<uint64_t> header_size;
    std::vector<uint64_t> header_price;
    std::vector<uint64_t> header_side;

    FPGA_Friendly_M3() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_time_ns(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_time_ns(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_time_ns; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            uint64_t tmp_b = static_cast<uint64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint64_t tmp_a = static_cast<uint64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_time_ns; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_event_type(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_event_type(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_event_type; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_event_type; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_order_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_order_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_order_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_order_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_size(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_size(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_size; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_size; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_price(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_price(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_price; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_price; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_side(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_side(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_side; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            uint32_t tmp_b = static_cast<uint32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            uint32_t tmp_a = static_cast<uint32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(uint32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_side; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                c.base_ptr[blk * BLOCK_SIZE + FLAG_OFFSET] = 1;
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};

// --- Auto-generated Data Setters ---
#include "benchmark_data.h"

void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw);
void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw);
void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw);
void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw);
void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw);
void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw);
void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw);
void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw);
void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw);
void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw);
void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw);
void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw);
void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw);
void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw);
void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw);
void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw);
void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw);
void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw);
void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw);
void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw);
void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw);
void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw);
void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw);
void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw);
void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw);
void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw);
void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw);
void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw);
void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw);

inline void run_fill_M1(Cursor& c, FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

inline void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.fill_packed_time_ns(c, raw.time_ns);
    wrapper.fill_packed_event_type(c, raw.event_type);
    wrapper.fill_packed_order_id(c, raw.order_id);
    wrapper.fill_packed_size(c, raw.size);
    wrapper.fill_packed_price(c, raw.price);
    wrapper.fill_packed_side(c, raw.side);
}

